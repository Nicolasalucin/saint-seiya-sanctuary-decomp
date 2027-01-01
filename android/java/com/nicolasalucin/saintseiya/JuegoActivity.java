package com.nicolasalucin.saintseiya;

import android.app.AlertDialog;
import android.content.ComponentName;
import android.content.Context;
import android.content.Intent;
import android.content.ServiceConnection;
import android.content.pm.PackageManager;
import android.hardware.display.DisplayManager;
import android.hardware.input.InputManager;
import android.os.Build;
import android.os.Bundle;
import android.os.IBinder;
import android.system.Os;
import android.view.Gravity;
import android.view.InputDevice;
import android.view.KeyEvent;
import android.view.View;
import android.view.ViewGroup;
import android.widget.FrameLayout;
import android.widget.ImageView;
import android.widget.LinearLayout;
import android.widget.ProgressBar;
import android.widget.TextView;

import java.io.File;
import java.net.Inet4Address;
import java.net.InetAddress;
import java.net.NetworkInterface;
import java.net.SocketException;
import java.util.Collections;
import java.util.concurrent.CountDownLatch;
import java.util.concurrent.TimeUnit;

import org.libsdl.app.SDLActivity;

/** La ventana del juego. SDL corre el programa en su hilo; acá van los controles táctiles, el menú y el avance de la instalación. */
public class JuegoActivity extends SDLActivity implements InputManager.InputDeviceListener {
    /** Los argumentos y variables que llegan en un Intent valen solo si existe este archivo, que solo puede crear quien tiene adb. */
    private static final String PRUEBAS = "permitir_pruebas";

    private static JuegoActivity actual;
    private static volatile boolean auxiliarVivo;
    private static ServiceConnection auxiliar;
    private Controles controles;
    private LinearLayout avance;
    private TextView avanceTexto, cartel;
    private ImageView pista;
    private final View[] pistaBotones = new View[2];
    private android.net.wifi.WifiManager.WifiLock red;
    private android.net.wifi.WifiManager.MulticastLock difusion;
    private ProgressBar avanceBarra;
    private Panel panel;
    private EditorControles editor;
    private ModoJuego modo;
    private volatile boolean reabrir;
    private static final int TRAE_ZIP = 7101, TRAE_CARPETA = 7102;

    static native void nativePrepara(String archivos, String apk);

    static native void nativeMando(int botones, int x, int y);

    static native void nativePantalla(int giro);
    /** Los botones de la barra de la musica: cuantas pistas avanza (negativo: hacia atras). */
    static native void nativePista(int pasos);

    static native void nativePide(String renglon);

    static native String nativeOpciones();

    static native void nativeMenu(boolean abierto);

    static native String nativeMods(String pedido);

    static File carpeta(Context c) {
        final File externa = c.getExternalFilesDir(null);
        return externa != null ? externa : c.getFilesDir();
    }

    private boolean pruebas() {
        return new File(carpeta(this), PRUEBAS).exists();
    }

    @Override
    public void loadLibraries() {
        final Intent intent = getIntent();
        // Antes de cargar el motor: hay opciones que se leen al cargarlo.
        if (intent != null && intent.hasExtra("env") && pruebas()) {
            for (String par : intent.getStringExtra("env").split(";")) {
                final int igual = par.indexOf('=');
                if (igual < 1) continue;
                try {
                    Os.setenv(par.substring(0, igual), par.substring(igual + 1), true);
                } catch (Exception e) {
                    android.util.Log.w("SaintSeiya", "variable no puesta: " + par);
                }
            }
        }
        super.loadLibraries();
        nativePrepara(carpeta(this).getAbsolutePath(), getPackageCodePath());
    }

    @Override
    protected String[] getArguments() {
        final Intent intent = getIntent();
        if (intent == null || !intent.hasExtra("args") || !pruebas()) return new String[0];
        final String args = intent.getStringExtra("args").trim();
        return args.isEmpty() ? new String[0] : args.split(" +");
    }

    @Override
    protected void onCreate(Bundle estado) {
        // La pantalla entera, tambien el lado de la camara.
        final android.view.WindowManager.LayoutParams ventana = getWindow().getAttributes();
        if (Build.VERSION.SDK_INT >= 28) ventana.layoutInDisplayCutoutMode = android.view.WindowManager.LayoutParams.LAYOUT_IN_DISPLAY_CUTOUT_MODE_SHORT_EDGES;
        ventana.preferredRefreshRate = 60f;  // con 90 Hz, 60 imagenes por segundo no caen parejas
        getWindow().setAttributes(ventana);
        super.onCreate(estado);
        actual = this;
        if (mLayout == null) return;
        miraGiro();
        ((DisplayManager) getSystemService(DISPLAY_SERVICE)).registerDisplayListener(pantallas, null);
        modo = new ModoJuego(this);
        modo.pregunta();
        if (getIntent() == null || !getIntent().hasExtra("args")) new Ahorro(this).pregunta();  // una prueba con argumentos no se tapa
        controles = new Controles(this);
        mLayout.addView(controles, new ViewGroup.LayoutParams(ViewGroup.LayoutParams.MATCH_PARENT, ViewGroup.LayoutParams.MATCH_PARENT));
        ((InputManager) getSystemService(INPUT_SERVICE)).registerInputDeviceListener(this, null);
        miraMandos();
    }

    /**
     * Como está puesto el teléfono. El programa entrega la imagen ya girada: así el chip que arma la pantalla la toma tal cual y la placa queda para el juego
     * (g_turn en src/gs/gpu/gpu.cpp del motor).
     */
    private void miraGiro() {
        nativePantalla(getWindowManager().getDefaultDisplay().getRotation());
    }

    private final DisplayManager.DisplayListener pantallas = new DisplayManager.DisplayListener() {
        @Override
        public void onDisplayAdded(int id) {}

        @Override
        public void onDisplayRemoved(int id) {}

        @Override
        public void onDisplayChanged(int id) {  // tambien al dar vuelta el teléfono sin que cambie el tamaño
            miraGiro();
        }
    };

    @Override
    protected void onPause() {
        if (controles != null) controles.suelta();
        if (modo != null) modo.para();
        super.onPause();
    }

    @Override
    protected void onResume() {
        super.onResume();
        if (modo != null) modo.sigue();
    }

    @Override
    protected void onDestroy() {
        ((InputManager) getSystemService(INPUT_SERVICE)).unregisterInputDeviceListener(this);
        ((DisplayManager) getSystemService(DISPLAY_SERVICE)).unregisterDisplayListener(pantallas);
        ponRed(false);
        auxiliarCorta();
        actual = null;
        super.onDestroy();
    }

    // --- Mandos: con uno conectado, los controles de la pantalla se esconden solos ---

    private void miraMandos() {
        boolean hay = false;
        for (int id : InputDevice.getDeviceIds()) {
            final InputDevice d = InputDevice.getDevice(id);
            if (d == null || d.isVirtual()) continue;
            final int s = d.getSources();
            hay |= (s & InputDevice.SOURCE_GAMEPAD) == InputDevice.SOURCE_GAMEPAD || (s & InputDevice.SOURCE_JOYSTICK) == InputDevice.SOURCE_JOYSTICK;
        }
        if (controles != null) controles.conMando(hay);
    }

    @Override
    public void onInputDeviceAdded(int id) {
        miraMandos();
    }

    @Override
    public void onInputDeviceRemoved(int id) {
        miraMandos();
    }

    @Override
    public void onInputDeviceChanged(int id) {
        miraMandos();
    }

    // --- Menú ---

    @Override
    public void onBackPressed() {
        menu();
    }

    @Override
    public boolean dispatchKeyEvent(KeyEvent e) {
        if (e.getKeyCode() == KeyEvent.KEYCODE_BACK && (e.getSource() & InputDevice.SOURCE_GAMEPAD) != InputDevice.SOURCE_GAMEPAD) {
            if (e.getAction() == KeyEvent.ACTION_UP) menu();
            return true;
        }
        return super.dispatchKeyEvent(e);
    }

    Controles controles() {
        return controles;
    }

    ModoJuego modo() {
        return modo;
    }

    String version() {
        try {
            return getPackageManager().getPackageInfo(getPackageName(), 0).versionName;
        } catch (android.content.pm.PackageManager.NameNotFoundException e) {
            return "";
        }
    }

    /** La dirección de este teléfono en la red de la casa. */
    String direccion() {
        try {
            for (NetworkInterface r : Collections.list(NetworkInterface.getNetworkInterfaces()))
                if (r.isUp() && !r.isLoopback() && r.getName().startsWith("wlan"))
                    for (InetAddress a : Collections.list(r.getInetAddresses()))
                        if (a instanceof Inet4Address) return a.getHostAddress();
        } catch (SocketException e) {
            android.util.Log.w("SaintSeiya", "sin la dirección de red", e);
        }
        return "sin Wi-Fi";
    }

    void menu() {
        if (avance != null || controles == null) return;  // todavía se está instalando
        if (editor != null) {
            editor.descarta();
            cierraEditor();
        } else if (panel != null) cierraMenu();
        else abreMenu(0);
    }

    private void abreMenu(int seccion) {
        controles.suelta();
        nativeMenu(true);
        panel = new Panel(this, seccion);
        mLayout.addView(panel, new ViewGroup.LayoutParams(ViewGroup.LayoutParams.MATCH_PARENT, ViewGroup.LayoutParams.MATCH_PARENT));
        panel.requestFocus();
    }

    void cierraMenu() {
        Panel.saca(panel);
        panel = null;
        nativeMenu(false);
        if (mSurface != null) mSurface.requestFocus();
    }

    void editaControles() {
        final Panel p = panel;
        Panel.saca(panel);
        panel = null;
        editor = new EditorControles(this, p);
        controles.edita(true, editor::cuenta);
        editor.cuenta();
        final FrameLayout medio = new FrameLayout(this);
        medio.addView(editor, editor.lugar());
        mLayout.addView(medio, new ViewGroup.LayoutParams(ViewGroup.LayoutParams.MATCH_PARENT, ViewGroup.LayoutParams.MATCH_PARENT));
    }

    void cierraEditor() {
        Panel.saca((View) editor.getParent());
        editor = null;
        controles.edita(false, null);
        abreMenu(3);
    }

    void sale() {
        nativeMenu(false);
        SDLActivity.nativeSendQuit();
    }

    void reinicia() {
        reabrir = true;
        sale();
    }

    // --- Mods: se copian a la carpeta de la app; nada se lee fuera de lo que el jugador elige ---

    void traeMod(boolean carpetaEntera) {
        final Intent i = new Intent(carpetaEntera ? Intent.ACTION_OPEN_DOCUMENT_TREE : Intent.ACTION_OPEN_DOCUMENT);
        if (!carpetaEntera) i.addCategory(Intent.CATEGORY_OPENABLE).setType("*/*").putExtra(Intent.EXTRA_MIME_TYPES, new String[] {"application/zip", "application/x-zip-compressed", "application/octet-stream"});
        try {
            startActivityForResult(i, carpetaEntera ? TRAE_CARPETA : TRAE_ZIP);
        } catch (android.content.ActivityNotFoundException e) {
            avisa("Este teléfono no tiene el selector de archivos del sistema.");
        }
    }

    @Override
    protected void onActivityResult(int pedido, int resultado, Intent datos) {
        super.onActivityResult(pedido, resultado, datos);
        if ((pedido != TRAE_ZIP && pedido != TRAE_CARPETA) || resultado != RESULT_OK || datos == null || datos.getData() == null) return;
        muestraAvance("Copiando el mod", 0);
        new Thread(() -> {
            String mal = "", nombre = "";
            try {
                nombre = Mods.trae(this, datos.getData(), pedido == TRAE_CARPETA, new File(carpeta(this), "mods"));
            } catch (java.io.IOException | RuntimeException e) {
                mal = e.getMessage() == null ? e.toString() : e.getMessage();
            }
            final String error = mal, listo = nombre;
            runOnUiThread(() -> {
                muestraAvance("", -1);
                if (!error.isEmpty()) avisa("No se pudo agregar el mod: " + error);
                else {
                    nativeMods("si " + listo);
                    if (panel != null) panel.hayQueReiniciar();
                }
            });
        }, "mods").start();
    }

    void borraMod(String nombre, String titulo) {
        new AlertDialog.Builder(this).setTitle("Borrar " + titulo).setMessage("Se borra la copia que está adentro de la app. El original que elegiste no se toca.").setPositiveButton("Borrar", (d, n) -> {
            nativeMods("no " + nombre);
            Mods.borra(new File(new File(carpeta(this), "mods"), nombre));
            if (panel != null) panel.hayQueReiniciar();
        }).setNegativeButton("Cancelar", null).show();
    }

    private void avisa(String texto) {
        new AlertDialog.Builder(this).setMessage(texto).setPositiveButton("Entendido", null).show();
    }

    // --- Lo que pide el programa (src/platform/android.cpp), desde cualquier hilo ---

    /** Avance de la instalación, en milésimas; negativo lo saca. */
    static void progreso(String texto, int milesimas) {
        final JuegoActivity a = actual;
        if (a != null) a.runOnUiThread(() -> a.muestraAvance(texto, milesimas));
    }

    private void muestraAvance(String texto, int milesimas) {
        if (mLayout == null) return;
        if (milesimas < 0) {
            if (avance != null) mLayout.removeView(avance);
            avance = null;
            return;
        }
        if (avance == null) {
            avance = new LinearLayout(this);
            avance.setOrientation(LinearLayout.VERTICAL);
            avance.setGravity(Gravity.CENTER);
            avance.setBackgroundColor(0xFF0A0D1A);
            avance.setClickable(true);
            avanceTexto = new TextView(this);
            avanceTexto.setTextColor(0xFFF0CD6E);
            avanceTexto.setTextSize(20);
            avanceTexto.setGravity(Gravity.CENTER);
            avanceBarra = new ProgressBar(this, null, android.R.attr.progressBarStyleHorizontal);
            avanceBarra.setMax(1000);
            avance.addView(avanceTexto);
            final int ancho = getResources().getDisplayMetrics().widthPixels * 2 / 3;
            avance.addView(avanceBarra, new LinearLayout.LayoutParams(ancho, ViewGroup.LayoutParams.WRAP_CONTENT));
            mLayout.addView(avance, new ViewGroup.LayoutParams(ViewGroup.LayoutParams.MATCH_PARENT, ViewGroup.LayoutParams.MATCH_PARENT));
        }
        avanceTexto.setText(texto + "  " + milesimas / 10 + " %");
        avanceBarra.setProgress(milesimas);
    }

    /** Wi-Fi sin ahorro de energía mientras haya sala o pelea ONLINE. El sistema lo ignora con la app en segundo plano y se suelta al cerrar. */
    static void redRapida(boolean si) {
        final JuegoActivity a = actual;
        if (a != null) a.runOnUiThread(() -> a.ponRed(si));
    }

    private void ponRed(boolean si) {
        if (red == null) {
            if (!si) return;
            final android.net.wifi.WifiManager w = (android.net.wifi.WifiManager) getApplicationContext().getSystemService(WIFI_SERVICE);
            if (w == null) return;
            red = w.createWifiLock(Build.VERSION.SDK_INT >= 29 ? android.net.wifi.WifiManager.WIFI_MODE_FULL_LOW_LATENCY : android.net.wifi.WifiManager.WIFI_MODE_FULL_HIGH_PERF, "saintseiya:online");
            red.setReferenceCounted(false);
            difusion = w.createMulticastLock("saintseiya:sala");  // sin esto el teléfono puede no oír a quien busca su sala en la red local
            difusion.setReferenceCounted(false);
        }
        if (si) {
            red.acquire();
            difusion.acquire();
        } else {
            if (red.isHeld()) red.release();
            if (difusion.isHeld()) difusion.release();
        }
    }

    /** El código de la sala, para mandarlo por la aplicación que elija el jugador. El mensaje entero sirve en JOIN: el juego busca el código adentro. */
    static void comparte(String codigo) {
        final JuegoActivity a = actual;
        if (a == null) return;
        final Intent i = new Intent(Intent.ACTION_SEND).setType("text/plain").putExtra(Intent.EXTRA_TEXT, "Saint Seiya ONLINE: " + codigo);
        a.runOnUiThread(() -> a.startActivity(Intent.createChooser(i, null)));
    }

    // --- La barra de la musica, abajo en la seleccion de escenario ---

    /** La franja, ya dibujada por el juego (cuatro bytes por punto: rojo, verde, azul y opacidad), o null para sacarla. donde: ancho, alto, x, y, y la pantalla para la que se hizo. */
    static void pista(java.nio.ByteBuffer puntos, int[] donde, boolean fija) {
        final JuegoActivity a = actual;
        if (a == null) return;
        final android.graphics.Bitmap imagen = puntos == null ? null : android.graphics.Bitmap.createBitmap(donde[0], donde[1], android.graphics.Bitmap.Config.ARGB_8888);
        if (imagen != null) imagen.copyPixelsFromBuffer(puntos);
        a.runOnUiThread(() -> a.muestraPista(imagen, donde, fija));
    }

    private void muestraPista(android.graphics.Bitmap imagen, int[] donde, boolean fija) {
        if (mLayout == null) return;
        if (controles != null) controles.conBarra(imagen != null);
        if (imagen == null) {
            if (pista != null) {
                pista.setVisibility(View.GONE);
                pista.setImageBitmap(null);
                for (final View b : pistaBotones) b.setVisibility(View.GONE);
            }
            return;
        }
        final float dp = getResources().getDisplayMetrics().density, escala = mLayout.getHeight() / (float) donde[5];
        if (pista == null) {
            pista = new ImageView(this);
            pista.setScaleType(ImageView.ScaleType.FIT_XY);
            pista.setContentDescription("Música de la pelea");
            mLayout.addView(pista, new android.widget.RelativeLayout.LayoutParams(0, 0));
            // Las flechas estan dibujadas en la franja; lo que se toca es una zona invisible mas alta que ella, en cada punta.
            for (int lado = 0; lado < 2; ++lado) {
                final int pasos = lado == 0 ? -1 : 1;
                final View b = new View(this);
                b.setContentDescription(lado == 0 ? "Pista anterior" : "Pista siguiente");
                b.setOnClickListener(v -> nativePista(pasos));
                b.setOnLongClickListener(v -> {
                    nativePista(pasos * 10);
                    return true;
                });
                pistaBotones[lado] = b;
                mLayout.addView(b, new android.widget.RelativeLayout.LayoutParams(0, 0));
            }
        }
        final int ancho = Math.round(donde[0] * escala), alto = Math.round(donde[1] * escala), izquierda = (mLayout.getWidth() - ancho) / 2, arriba = Math.round(donde[3] * escala);
        coloca(pista, izquierda, arriba, ancho, alto);
        final int toque = Math.max(alto, Math.round(52 * dp)), zona = Math.max(ancho / 5, Math.round(72 * dp));
        for (int lado = 0; lado < 2; ++lado) {
            coloca(pistaBotones[lado], lado == 0 ? izquierda : izquierda + ancho - zona, Math.min(arriba + alto, mLayout.getHeight()) - toque, zona, toque);
            pistaBotones[lado].setVisibility(fija ? View.GONE : View.VISIBLE);
            pistaBotones[lado].bringToFront();
        }
        pista.setImageBitmap(imagen);
        pista.setVisibility(View.VISIBLE);
    }

    private static void coloca(View v, int x, int y, int ancho, int alto) {
        final android.widget.RelativeLayout.LayoutParams l = (android.widget.RelativeLayout.LayoutParams) v.getLayoutParams();
        l.width = ancho;
        l.height = alto;
        l.leftMargin = x;
        l.topMargin = y;
        v.setLayoutParams(l);
    }

    static void cartel(String texto) {
        final JuegoActivity a = actual;
        if (a != null) a.runOnUiThread(() -> a.muestraCartel(texto));
    }

    private void muestraCartel(String texto) {
        if (mLayout == null) return;
        if (cartel == null) {
            cartel = new TextView(this);
            cartel.setTextColor(0xFFF0E66E);
            cartel.setBackgroundColor(0xB0000000);
            cartel.setTextSize(13);
            cartel.setPadding(16, 4, 16, 4);
            cartel.setTypeface(android.graphics.Typeface.MONOSPACE);
            mLayout.addView(cartel, new ViewGroup.LayoutParams(ViewGroup.LayoutParams.WRAP_CONTENT, ViewGroup.LayoutParams.WRAP_CONTENT));
        }
        cartel.setVisibility(texto.isEmpty() ? View.GONE : View.VISIBLE);
        cartel.setText(texto);
    }

    static void cierra() {
        final JuegoActivity a = actual;
        if (a == null) return;
        final CountDownLatch hecho = new CountDownLatch(1);  // después de esto el proceso termina
        a.runOnUiThread(() -> {
            if (a.reabrir) {
                final Bundle extras = a.getIntent().getExtras() == null ? new Bundle() : new Bundle(a.getIntent().getExtras());
                a.startActivity(new Intent(a, ReabreActivity.class).addFlags(Intent.FLAG_ACTIVITY_NEW_TASK).putExtra("proceso", android.os.Process.myPid()).putExtra("extras", extras));
            }
            a.finishAndRemoveTask();
            hecho.countDown();
        });
        try {
            hecho.await(2, TimeUnit.SECONDS);
        } catch (InterruptedException e) {
            android.util.Log.w("SaintSeiya", "no se esperó al cierre");
        }
    }

    static boolean auxiliarEmpieza(String[] argumentos) {
        final JuegoActivity a = actual;
        if (a == null) return false;
        auxiliarCorta();
        final ServiceConnection c = new ServiceConnection() {
            @Override
            public void onServiceConnected(ComponentName n, IBinder b) {}

            @Override
            public void onServiceDisconnected(ComponentName n) {  // terminó: si no se suelta, Android lo vuelve a abrir
                a.runOnUiThread(JuegoActivity::auxiliarCorta);
            }
        };
        auxiliarVivo = a.bindService(new Intent(a, PreparaService.class).putExtra("args", argumentos), c, BIND_AUTO_CREATE | BIND_IMPORTANT);
        auxiliar = c;
        return auxiliarVivo;
    }

    static boolean auxiliarSigue() {
        return auxiliarVivo;
    }

    static synchronized void auxiliarCorta() {
        auxiliarVivo = false;
        final ServiceConnection c = auxiliar;
        auxiliar = null;
        if (c != null && actual != null) {
            try {
                actual.unbindService(c);
            } catch (IllegalArgumentException e) {
                android.util.Log.w("SaintSeiya", "el auxiliar ya no estaba");
            }
        }
    }

    static View vista() {
        return actual == null ? null : actual.controles;
    }
}
