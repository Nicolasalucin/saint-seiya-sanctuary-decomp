package com.nicolasalucin.saintseiya;

import android.content.Context;
import android.content.res.ColorStateList;
import android.graphics.Typeface;
import android.graphics.drawable.GradientDrawable;
import android.graphics.drawable.RippleDrawable;
import android.view.Gravity;
import android.view.View;
import android.view.ViewGroup;
import android.widget.FrameLayout;
import android.widget.HorizontalScrollView;
import android.widget.LinearLayout;
import android.widget.ScrollView;
import android.widget.SeekBar;
import android.widget.TextView;

import java.util.HashMap;
import java.util.Map;

/** El menú del teléfono: las secciones a la izquierda y las opciones a la derecha. Se maneja con el dedo o con la cruceta de un mando. */
final class Panel extends FrameLayout {
    static final int ORO = 0xFFF0CD6E, TEXTO = 0xFFE8E6F0, TENUE = 0xFF9A9AB4, FONDO = 0xF50A0D1A, LADO = 0xFF10152B, FILA = 0xFF161C36, FICHA = 0xFF232B50;
    private static final String[] SECCIONES = {"Juego", "Imagen", "Gráficos mejorados", "Controles", "Sonido", "Mods", "ONLINE"};

    private final JuegoActivity juego;
    private final float dp;
    private final LinearLayout lado, lista;
    private final ScrollView rollo;
    private final TextView pie;
    private int seccion;
    private boolean falta;  // hay un cambio que vale al volver a abrir

    Panel(JuegoActivity juego, int seccion) {
        super(juego);
        this.juego = juego;
        dp = juego.getResources().getDisplayMetrics().density;
        setBackgroundColor(FONDO);
        setClickable(true);  // lo que toca acá no llega al juego

        final LinearLayout fila = new LinearLayout(juego);
        addView(fila, new LayoutParams(LayoutParams.MATCH_PARENT, LayoutParams.MATCH_PARENT));
        lado = columna(juego);
        lado.setBackgroundColor(LADO);
        lado.setPadding(px(12), px(10), px(12), px(10));
        final ScrollView izquierda = new ScrollView(juego);
        izquierda.setFillViewport(true);
        izquierda.addView(lado);
        fila.addView(izquierda, new LinearLayout.LayoutParams(px(190), ViewGroup.LayoutParams.MATCH_PARENT));

        final LinearLayout derecha = columna(juego);
        rollo = new ScrollView(juego);
        lista = columna(juego);
        lista.setPadding(px(18), px(12), px(18), px(12));
        rollo.addView(lista);
        derecha.addView(rollo, new LinearLayout.LayoutParams(ViewGroup.LayoutParams.MATCH_PARENT, 0, 1));
        pie = boton("Reiniciar el juego para aplicar los cambios", ORO, 0xFF17130A, () -> juego.reinicia());
        pie.setVisibility(GONE);
        final LinearLayout.LayoutParams abajo = new LinearLayout.LayoutParams(ViewGroup.LayoutParams.MATCH_PARENT, px(42));
        abajo.setMargins(px(18), 0, px(18), px(10));
        derecha.addView(pie, abajo);
        fila.addView(derecha, new LinearLayout.LayoutParams(0, ViewGroup.LayoutParams.MATCH_PARENT, 1));
        abre(seccion);
    }

    static LinearLayout columna(Context c) {
        final LinearLayout l = new LinearLayout(c);
        l.setOrientation(LinearLayout.VERTICAL);
        return l;
    }

    int px(float v) {
        return Math.round(v * dp);
    }

    static GradientDrawable forma(int color, float radio) {
        final GradientDrawable g = new GradientDrawable();
        g.setColor(color);
        g.setCornerRadius(radio);
        return g;
    }

    TextView texto(String t, int color, float tamano, boolean fuerte) {
        final TextView v = new TextView(getContext());
        v.setText(t);
        v.setTextColor(color);
        v.setTextSize(tamano);
        if (fuerte) v.setTypeface(Typeface.DEFAULT_BOLD);
        return v;
    }

    TextView boton(String t, int fondo, int letra, Runnable alTocar) {
        final TextView v = texto(t, letra, 13.5f, true);
        v.setGravity(Gravity.CENTER);
        v.setPadding(px(14), 0, px(14), 0);
        final GradientDrawable g = forma(fondo, px(9));
        final RippleDrawable r = new RippleDrawable(ColorStateList.valueOf(0x60FFFFFF), g, null);
        v.setBackground(r);
        v.setFocusable(true);
        v.setOnFocusChangeListener((x, tiene) -> g.setStroke(tiene ? px(2) : 0, 0xFFFFFFFF));
        v.setOnClickListener(x -> alTocar.run());
        return v;
    }

    // --- Secciones ---

    private void abre(int cual) {
        seccion = cual;
        final View antes = findFocus();
        lado.removeAllViews();
        final TextView titulo = texto("SAINT SEIYA", ORO, 15, true);
        titulo.setLetterSpacing(0.12f);
        lado.addView(titulo);
        final TextView version = texto("Recomp " + juego.version(), TENUE, 11, false);
        version.setPadding(0, 0, 0, px(8));
        lado.addView(version);
        for (int i = 0; i < SECCIONES.length; ++i) {
            final int n = i;
            final TextView b = boton(SECCIONES[i], i == cual ? ORO : LADO, i == cual ? 0xFF17130A : TEXTO, () -> abre(n));
            b.setGravity(Gravity.CENTER_VERTICAL);
            final LinearLayout.LayoutParams m = new LinearLayout.LayoutParams(ViewGroup.LayoutParams.MATCH_PARENT, px(36));
            m.bottomMargin = px(3);
            lado.addView(b, m);
            if (i == cual && antes != null) b.requestFocus();
        }
        lado.addView(new View(getContext()), new LinearLayout.LayoutParams(1, 0, 1));
        lado.addView(boton("Volver al juego", FICHA, TEXTO, juego::cierraMenu), new LinearLayout.LayoutParams(ViewGroup.LayoutParams.MATCH_PARENT, px(40)));
        rehace();
        rollo.scrollTo(0, 0);
    }

    private static Map<String, String> opciones() {
        final Map<String, String> out = new HashMap<>();
        for (String renglon : JuegoActivity.nativeOpciones().split("\n")) {
            final int igual = renglon.indexOf('=');
            if (igual > 0 && !renglon.startsWith("#")) out.put(renglon.substring(0, igual).trim(), renglon.substring(igual + 1).trim());
        }
        // Con `auto` decide el programa: queda marcado lo que rige.
        if ("auto".equals(out.get("frecuencia"))) out.put("frecuencia", "50");
        return out;
    }

    /** Vuelve a armar la sección abierta con los valores de ahora. */
    void rehace() {
        lista.removeAllViews();
        pie.setVisibility(falta ? VISIBLE : GONE);
        final Map<String, String> o = opciones();
        final Controles c = juego.controles();
        switch (seccion) {
            case 0:
                encabeza("Juego", "Mientras este menú está abierto el juego espera, salvo en una partida ONLINE.");
                accion("Volver al juego", "También con el botón o el gesto de atrás.", "Volver", juego::cierraMenu);
                accion("Reiniciar", "Cierra y vuelve a abrir el juego. Lo que guardaste en la tarjeta de memoria queda.", "Reiniciar", juego::reinicia);
                if (ModoJuego.sirve()) marca("Modo juego", "Para teléfonos con poca memoria: cierra lo que las demás aplicaciones dejaron andando y le da paso primero al juego. " + ModoJuego.AVISO,
                    new String[] {"Sí", "No"}, juego.modo().prendido() ? 0 : 1, i -> juego.modo().prende(i == 0));
                accion("Salir", "Cierra el juego del todo.", "Salir", juego::sale);
                break;
            case 1:
                encabeza("Imagen", "Se ven al momento.");
                elige("Fluidez", "60 FPS suma imágenes entre las del juego, que sigue a su velocidad. Original muestra solo las suyas (30 como mucho) y responde antes. Con 60 pasos y en ONLINE va siempre Original.", o, "interpolacion",
                    new String[] {"60 FPS", "Original"}, new String[] {"si", "no"}, false);
                elige("FPS objetivo", "Automático busca 60 y, si el teléfono no llega, en la pelea baja a 25 parejas, una cada dos pasos del juego; vuelve a subir cuando sobra. 25 es lo que menos gasta. Los menús y las cargas no se frenan. El juego va siempre a la misma velocidad.", o, "fps_objetivo",
                    new String[] {"Automático", "60", "50", "25"}, new String[] {"auto", "60", "50", "25"}, false);
                elige("Pasos por segundo", "50 es lo del disco europeo. Con 60 el juego va a la misma velocidad y contesta antes, sin imágenes agregadas. ONLINE va siempre a 60. Vale al reiniciar el juego.", o,
                    "frecuencia", new String[] {"50", "60"}, new String[] {"50", "60"}, true);
                elige("Si el teléfono no llega", "Saltear imágenes: el juego sigue a su velocidad y muestra menos. Todas: las muestra todas y va en cámara lenta. En ONLINE van siempre todas. Vale al reiniciar el juego.", o,
                    "saltar_imagenes", new String[] {"Saltear imágenes", "Todas"}, new String[] {"auto", "no"}, true);
                elige("Ahorro", "Para un teléfono viejo. Medio achica la imagen a 3/4 (sin Vulkan) y dibuja menos partículas. Máximo la deja en la mitad, con pocas partículas y 25 imágenes por segundo. Automático lo elige según el teléfono. El juego va siempre a la misma velocidad. Vale al reiniciar el juego.", o,
                    "ahorro", new String[] {"Automático", "No", "Medio", "Máximo"}, new String[] {"auto", "no", "medio", "maximo"}, true);
                elige("Proporción", "16:9 abre más el escenario; 4:3 es la de la consola. Automática llena la pantalla del teléfono durante la pelea. En ONLINE manda la de la sala.", o, "aspecto", new String[] {"16:9", "Automática", "4:3"}, new String[] {"16:9", "auto", "4:3"}, false);
                elige("Menús", "Cómo entran los menús del juego en 16:9.", o, "menus", new String[] {"Pantalla completa", "4:3 con bandas"}, new String[] {"completa", "clasico"}, false);
                elige("Al agrandar", "Cómo se lleva la imagen a la pantalla.", o, "imagen", new String[] {"Nítida", "Suave", "Píxeles"}, new String[] {"nitida", "suave", "pixeles"}, false);
                elige("Contador de FPS", "Arriba a la izquierda.", o, "contador_fps", new String[] {"Sí", "No"}, new String[] {"si", "no"}, false);
                break;
            case 2:
                encabeza("Gráficos mejorados", "Con el daño y el brillo apagados el juego se ve como en la consola (PS2 fiel). Encendidos, el teléfono trabaja y se calienta más. Valen al reiniciar el juego.");
                elige("Daño en las armaduras", "Desgaste, grietas, marcas de los golpes y pedazos que se sueltan.", o, "danio_armaduras", new String[] {"Sí", "No"}, new String[] {"si", "no"}, true);
                elige("Cuánto daño", "", o, "danio_intensidad", new String[] {"Poco", "Medio", "Todo"}, new String[] {"35", "70", "100"}, true);
                elige("Sangre", "Heridas y gotas de sangre en los golpes fuertes, el Big Bang Attack y cuando la armadura está rota. Va con el daño o el brillo.", o, "sangre", new String[] {"No", "Sutil", "Intensa"}, new String[] {"0", "1", "2"}, true);
                elige("Brillo de las armaduras", "Reflejo metálico.", o, "brillo_armaduras", new String[] {"Sí", "No"}, new String[] {"si", "no"}, true);
                elige("Cuánto brillo", "", o, "brillo_intensidad", new String[] {"Poco", "Medio", "Todo"}, new String[] {"35", "70", "100"}, true);
                elige("Colores del Big Bang Attack", "La luz de cada ataque con el color de su personaje. Va con el brillo.", o, "bba_colores", new String[] {"Sí", "No"}, new String[] {"si", "no"}, true);
                elige("Partículas", "Polvo, humo, chispas y resplandores. Automático: menos en teléfonos con poca memoria o una placa vieja, todas en el resto. No cambia la pelea ni ONLINE.", o, "particulas", new String[] {"Automático", "Todas", "Menos", "Pocas"}, new String[] {"auto", "todas", "menos", "pocas"}, true);
                break;
            case 3:
                encabeza("Controles", "Con un mando Bluetooth o USB conectado, los de la pantalla se esconden solos.");
                accion("Acomodar los controles", "Arrastrá cada botón, cambiale el tamaño y la transparencia, o elegí un modelo.", "Editar", juego::editaControles);
                marca("Controles en la pantalla", "", new String[] {"Mostrar", "Ocultar"}, c.visibles() ? 0 : 1, i -> c.muestra(i == 0));
                barra("Cuánto se ven", 10, 100, c.seVen(), c::seVen);
                barra("Tamaño de todos", 60, 160, c.tamano(), c::tamano);
                marca("Vibrar al tocar", "", new String[] {"Sí", "No"}, c.vibra() ? 0 : 1, i -> c.vibra(i == 0));
                break;
            case 4:
                encabeza("Sonido", "");
                elige("Mezcla de más calidad", "Mezcla en coma flotante con limitador suave. Vale al reiniciar el juego.", o, "audio_hd", new String[] {"Sí", "No"}, new String[] {"si", "no"}, true);
                break;
            case 5: mods(); break;
            default:
                encabeza("ONLINE", "Se juega desde el menú del juego, contra otro teléfono o una PC con la misma versión, la misma edición del disco y los mismos mods.");
                nota("Este teléfono en la red de tu casa: " + juego.direccion() + ":" + (o.containsKey("online_puerto") ? o.get("online_puerto") : "47201"));
                elige("Retraso", "Cuadros entre el botón y el golpe. Automático lo elige según la conexión.", o, "online_retraso", new String[] {"Automático", "2", "3", "4", "6"}, new String[] {"auto", "2", "3", "4", "6"}, true);
                nota("La velocidad de la pelea es la misma en los dos lados. Los FPS de la pantalla los elige cada uno.");
                break;
        }
    }

    private void mods() {
        encabeza("Mods", "Carpetas o archivos .zip hechos para la versión de PC. Valen al reiniciar el juego. En ONLINE los dos tienen que tener los mismos.");
        ficha(accion("Agregar un mod", "Elegí un .zip o la carpeta ya descomprimida; se copia adentro de la app.", "Un .zip", () -> juego.traeMod(false)), "Una carpeta", false, () -> juego.traeMod(true));
        int n = 0;
        for (String renglon : JuegoActivity.nativeMods("").split("\n")) {
            final String[] m = renglon.split("\t", -1);
            if (m.length < 5) continue;
            final String carpeta = m[0];
            final boolean encendido = m[1].equals("si"), primero = n++ == 0;
            final LinearLayout f = fila(m[2], m[4].isEmpty() ? m[3] : m[3] + (m[3].isEmpty() ? "" : "\n") + "No carga: " + m[4]);
            if (!primero) ficha(f, "▲", false, () -> pideMod("sube " + carpeta));
            ficha(f, "Encendido", encendido, () -> pideMod("si " + carpeta));
            ficha(f, "Apagado", !encendido, () -> pideMod("no " + carpeta));
            ficha(f, "Borrar", false, () -> juego.borraMod(carpeta, m[2]));
        }
        if (n == 0) nota("Todavía no hay ninguno.");
    }

    private void pideMod(String que) {
        JuegoActivity.nativeMods(que);
        falta = true;
        rehace();
    }

    void hayQueReiniciar() {
        falta = true;
        rehace();
    }

    // --- Piezas de la lista ---

    private void encabeza(String titulo, String ayuda) {
        lista.addView(texto(titulo, ORO, 20, true));
        if (!ayuda.isEmpty()) lista.addView(texto(ayuda, TENUE, 12.5f, false));
        final View aire = new View(getContext());
        lista.addView(aire, new LinearLayout.LayoutParams(1, px(8)));
    }

    private void nota(String t) {
        final TextView v = texto(t, TEXTO, 13, false);
        v.setPadding(px(4), px(8), px(4), px(8));
        lista.addView(v);
    }

    /** Un renglón con su explicación; devuelve dónde van las fichas, a la derecha. */
    private LinearLayout fila(String titulo, String ayuda) {
        final LinearLayout f = new LinearLayout(getContext());
        f.setGravity(Gravity.CENTER_VERTICAL);
        f.setBackground(forma(FILA, px(10)));
        f.setPadding(px(14), px(8), px(10), px(8));
        final LinearLayout t = columna(getContext());
        t.addView(texto(titulo, TEXTO, 14.5f, true));
        if (!ayuda.isEmpty()) t.addView(texto(ayuda, TENUE, 11.5f, false));
        f.addView(t, new LinearLayout.LayoutParams(0, ViewGroup.LayoutParams.WRAP_CONTENT, 1));
        final LinearLayout fichas = new LinearLayout(getContext());
        final HorizontalScrollView h = new HorizontalScrollView(getContext());
        h.setHorizontalScrollBarEnabled(false);
        h.addView(fichas);
        final LinearLayout.LayoutParams a = new LinearLayout.LayoutParams(ViewGroup.LayoutParams.WRAP_CONTENT, ViewGroup.LayoutParams.WRAP_CONTENT);
        a.leftMargin = px(10);
        f.addView(h, a);
        final LinearLayout.LayoutParams m = new LinearLayout.LayoutParams(ViewGroup.LayoutParams.MATCH_PARENT, ViewGroup.LayoutParams.WRAP_CONTENT);
        m.bottomMargin = px(6);
        lista.addView(f, m);
        return fichas;
    }

    private void ficha(LinearLayout donde, String t, boolean puesta, Runnable alTocar) {
        final LinearLayout.LayoutParams m = new LinearLayout.LayoutParams(ViewGroup.LayoutParams.WRAP_CONTENT, px(38));
        m.leftMargin = px(5);
        final TextView b = boton(t, puesta ? ORO : FICHA, puesta ? 0xFF17130A : TEXTO, alTocar);
        b.setSelected(puesta);
        donde.addView(b, m);
    }

    /** java.util.function es de Android 7. */
    private interface Numero {
        void accept(int n);
    }

    private void marca(String titulo, String ayuda, String[] nombres, int cual, Numero alElegir) {
        final LinearLayout f = fila(titulo, ayuda);
        for (int i = 0; i < nombres.length; ++i) {
            final int n = i;
            ficha(f, nombres[i], i == cual, () -> {
                alElegir.accept(n);
                rehace();
            });
        }
    }

    /** Una clave de saintseiya.ini. `despues`: vale al volver a abrir el juego. */
    private void elige(String titulo, String ayuda, Map<String, String> o, String clave, String[] nombres, String[] valores, boolean despues) {
        final String ahora = o.containsKey(clave) ? o.get(clave) : "";
        final LinearLayout f = fila(titulo, ayuda);
        for (int i = 0; i < nombres.length; ++i) {
            final String valor = valores[i];
            ficha(f, nombres[i], valor.equals(ahora), () -> {
                if (valor.equals(ahora)) return;
                JuegoActivity.nativePide(clave + " = " + valor);
                falta |= despues;
                espera(clave, valor, 20);
            });
        }
    }

    /** El programa lee el pedido en su próxima vuelta: se vuelve a dibujar cuando ya rige. */
    private void espera(String clave, String valor, int veces) {
        postDelayed(() -> {
            if (veces > 0 && !valor.equals(opciones().get(clave))) espera(clave, valor, veces - 1);
            else rehace();
        }, 25);
    }

    private LinearLayout accion(String titulo, String ayuda, String boton, Runnable alTocar) {
        final LinearLayout f = fila(titulo, ayuda);
        ficha(f, boton, false, alTocar);
        return f;
    }

    private void barra(String titulo, int desde, int hasta, int ahora, Numero alMover) {
        final LinearLayout f = fila(titulo, "");
        final TextView cuanto = texto(ahora + " %", ORO, 14, true);
        cuanto.setGravity(Gravity.CENTER);
        final SeekBar s = new SeekBar(getContext());
        s.setMax((hasta - desde) / 5);
        s.setProgress((ahora - desde) / 5);
        s.setProgressTintList(ColorStateList.valueOf(ORO));
        s.setThumbTintList(ColorStateList.valueOf(ORO));
        s.setOnSeekBarChangeListener(new SeekBar.OnSeekBarChangeListener() {
            @Override
            public void onProgressChanged(SeekBar b, int v, boolean delJugador) {
                if (!delJugador) return;
                cuanto.setText((desde + v * 5) + " %");
                alMover.accept(desde + v * 5);
            }

            @Override
            public void onStartTrackingTouch(SeekBar b) {}

            @Override
            public void onStopTrackingTouch(SeekBar b) {}
        });
        f.addView(s, new LinearLayout.LayoutParams(px(220), px(38)));
        f.addView(cuanto, new LinearLayout.LayoutParams(px(56), px(38)));
    }

    static void saca(View v) {
        if (v != null && v.getParent() instanceof ViewGroup) ((ViewGroup) v.getParent()).removeView(v);
    }
}
