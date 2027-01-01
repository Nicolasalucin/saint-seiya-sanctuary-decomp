package com.nicolasalucin.saintseiya;

import android.app.Activity;
import android.app.ActivityManager;
import android.app.AlertDialog;
import android.content.Context;
import android.content.Intent;
import android.content.SharedPreferences;
import android.content.pm.ApplicationInfo;
import android.content.pm.PackageManager;
import android.content.pm.ResolveInfo;
import android.os.Build;
import android.os.Process;
import android.provider.Settings;
import android.system.Os;

import java.io.BufferedReader;
import java.io.File;
import java.io.FileReader;
import java.io.IOException;
import java.util.HashSet;
import java.util.Set;

/**
 * Modo juego, para teléfonos viejos con poca memoria: cierra lo que las demás aplicaciones dejaron andando y hace pasar primero a los hilos del juego. Mientras tanto los mensajes
 * pueden no llegar o llegar tarde: se avisa antes de prenderlo y se cambia en el menú, sección Juego. No desinstala, no borra y no cambia ningún ajuste del teléfono.
 */
final class ModoJuego {
    /** MOD-HOOK: hasta cuánta memoria del teléfono se ofrece, con qué parte libre se vuelve a limpiar jugando y cada cuánto se mira. */
    private static final long POCA = 2300L << 20;
    private static final int PARTE = 6, CADA = 90000;
    /** Desde Android 11 una aplicación no ve a las demás, y desde el 14 no las puede cerrar. */
    private static final int ULTIMO = 29;

    static final String AVISO = "Mientras jugás, los mensajes y los avisos de otras aplicaciones (WhatsApp, correo, redes) pueden no llegarte o llegar tarde, y se corta la música que "
        + "estuviera sonando. Las llamadas entran igual. Al terminar de jugar vuelve todo solo; si alguna aplicación sigue sin avisarte, abrila una vez.";

    private final Activity actividad;
    private final ActivityManager sistema;
    private final SharedPreferences guardado;
    private Thread hilo;

    ModoJuego(Activity a) {
        actividad = a;
        sistema = (ActivityManager) a.getSystemService(Context.ACTIVITY_SERVICE);
        guardado = a.getSharedPreferences("modo_juego", Context.MODE_PRIVATE);
    }

    static boolean sirve() {
        return Build.VERSION.SDK_INT <= ULTIMO;
    }

    boolean prendido() {
        final String prueba = Os.getenv("SS_MODO_JUEGO");  // solo llega con el archivo de pruebas
        return sirve() && (prueba != null ? prueba.equals("si") : guardado.getBoolean("si", false));
    }

    void prende(boolean si) {
        guardado.edit().putBoolean("si", si).putBoolean("preguntado", true).apply();
        if (si) sigue();
        else para();
    }

    /** La primera vez, y solo en un teléfono con poca memoria. */
    void pregunta() {
        if (!sirve() || guardado.getBoolean("preguntado", false) || Os.getenv("SS_MODO_JUEGO") != null || memoria().totalMem > POCA) return;
        new AlertDialog.Builder(actividad).setTitle("¿Usar el modo juego?")
            .setMessage("Este teléfono tiene poca memoria. El modo juego cierra lo que las demás aplicaciones dejaron andando y le deja al juego toda la que puede.\n\n" + AVISO
                + "\n\nSe cambia cuando quieras en el menú, sección Juego.")
            .setPositiveButton("Usarlo", (d, i) -> prende(true)).setNegativeButton("No", (d, i) -> prende(false)).show();
    }

    /** Al volver a la ventana del juego. */
    synchronized void sigue() {
        if (hilo != null || !prendido()) return;
        hilo = new Thread(this::corre, "modo juego");
        hilo.start();
    }

    /** Al salir o al pasar a otra aplicación: ya no cierra nada. */
    synchronized void para() {
        if (hilo != null) hilo.interrupt();
        hilo = null;
    }

    private void corre() {
        Process.setThreadPriority(Process.THREAD_PRIORITY_BACKGROUND);
        try {
            limpia("al empezar");
            for (;;) {
                adelanta();
                Thread.sleep(CADA);
                final ActivityManager.MemoryInfo m = memoria();
                if (m.lowMemory || m.availMem < m.totalMem / PARTE) limpia("faltaba memoria");
            }
        } catch (InterruptedException e) {
            Thread.currentThread().interrupt();  // se salió del juego
        }
    }

    private ActivityManager.MemoryInfo memoria() {
        final ActivityManager.MemoryInfo m = new ActivityManager.MemoryInfo();
        sistema.getMemoryInfo(m);
        return m;
    }

    /** El sistema solo cierra procesos de fondo: ni lo que está en pantalla, ni las llamadas, ni lo suyo. El inicio y el teclado quedan, porque se usan al salir. */
    private void limpia(String cuando) throws InterruptedException {
        final PackageManager p = actividad.getPackageManager();
        final long antes = memoria().availMem;
        final Set<String> quedan = new HashSet<>();
        quedan.add(actividad.getPackageName());
        final ResolveInfo inicio = p.resolveActivity(new Intent(Intent.ACTION_MAIN).addCategory(Intent.CATEGORY_HOME), PackageManager.MATCH_DEFAULT_ONLY);
        if (inicio != null && inicio.activityInfo != null) quedan.add(inicio.activityInfo.packageName);
        final String teclado = Settings.Secure.getString(actividad.getContentResolver(), Settings.Secure.DEFAULT_INPUT_METHOD);
        if (teclado != null) quedan.add(teclado.split("/")[0]);
        int pedidos = 0;
        for (ApplicationInfo a : p.getInstalledApplications(0)) {
            if (a.uid < Process.FIRST_APPLICATION_UID || quedan.contains(a.packageName)) continue;
            sistema.killBackgroundProcesses(a.packageName);
            ++pedidos;
        }
        Thread.sleep(1500);
        android.util.Log.i("SaintSeiya", "modo juego (" + cuando + "): " + (antes >> 20) + " MB libres antes, " + (memoria().availMem >> 20) + " después; " + pedidos + " aplicaciones");
    }

    /** Los hilos del juego pasan antes que los de cualquier aplicación que quede. */
    private static void adelanta() {
        final File[] hilos = new File("/proc/self/task").listFiles();
        for (File h : hilos == null ? new File[0] : hilos)
            try (BufferedReader r = new BufferedReader(new FileReader(new File(h, "comm")))) {
                final String nombre = r.readLine();
                if (nombre != null && nombre.startsWith("ps2 ")) Process.setThreadPriority(Integer.parseInt(h.getName()), Process.THREAD_PRIORITY_URGENT_DISPLAY);
            } catch (IOException | RuntimeException e) {
                android.util.Log.w("SaintSeiya", "prioridad: " + e);  // el hilo terminó mientras tanto
            }
    }
}
