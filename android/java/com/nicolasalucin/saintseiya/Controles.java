package com.nicolasalucin.saintseiya;

import android.content.Context;
import android.content.SharedPreferences;
import android.graphics.Canvas;
import android.graphics.DashPathEffect;
import android.graphics.Paint;
import android.graphics.Path;
import android.graphics.RectF;
import android.view.HapticFeedbackConstants;
import android.view.MotionEvent;
import android.view.View;

import java.util.Locale;

/**
 * El mando de la consola dibujado sobre el juego. Se vuelve a pintar solo cuando cambia lo apretado. Cada pieza guarda su lugar, su tamaño y su transparencia;
 * con `edita(true)` los dedos las acomodan en vez de jugar (la barra del editor está en EditorControles).
 */
final class Controles extends View {
    // Los bits del mando de la consola (src/platform/platform.hpp).
    private static final int SELECT = 1, START = 1 << 3, ARRIBA = 1 << 4, DERECHA = 1 << 5, ABAJO = 1 << 6, IZQUIERDA = 1 << 7, L2 = 1 << 8, R2 = 1 << 9, L1 = 1 << 10, R1 = 1 << 11,
            TRIANGULO = 1 << 12, CIRCULO = 1 << 13, EQUIS = 1 << 14, CUADRADO = 1 << 15;
    private static final int CRUZ = 0, PALANCA = 1, REDONDO = 2, CAJA = 3;
    static final String[] MODELOS = {"Normal", "Grande", "Zurdo"};

    /** Una pieza del mando. fx y fy son su centro como parte del ancho y del alto: el mismo modelo sirve en cualquier pantalla. */
    static final class Pieza {
        final String id, nombre, texto;
        final int bit, forma;
        float fx, fy, tamano = 1, visible = 1;  // visible: de 0 a 1, por encima de la transparencia general
        boolean oculta;
        float bw, bh;           // medias medidas del modelo, en unidades de 1/432 del alto
        float x, y, w, h;       // en pixeles

        Pieza(String id, String nombre, String texto, int bit, int forma) {
            this.id = id;
            this.nombre = nombre;
            this.texto = texto;
            this.bit = bit;
            this.forma = forma;
        }

        String guarda() {
            return String.format(Locale.ROOT, "%.4f,%.4f,%.3f,%.3f,%d", fx, fy, tamano, visible, oculta ? 1 : 0);
        }

        void lee(String s) {
            final String[] p = s.split(",");
            if (p.length != 5) return;
            try {
                fx = limita(Float.parseFloat(p[0]), 0, 1);
                fy = limita(Float.parseFloat(p[1]), 0, 1);
                tamano = limita(Float.parseFloat(p[2]), 0.5f, 2.5f);
                visible = limita(Float.parseFloat(p[3]), 0.1f, 1);
                oculta = p[4].equals("1");
            } catch (NumberFormatException e) {
                android.util.Log.w("SaintSeiya", "control guardado que no se entiende: " + s);
            }
        }
    }

    private final Pieza cruz = new Pieza("cruceta", "Cruceta", "", 0, CRUZ), palanca = new Pieza("palanca", "Palanca", "", 0, PALANCA);
    private final Pieza[] frente = {new Pieza("triangulo", "Triángulo", "", TRIANGULO, REDONDO), new Pieza("circulo", "Círculo", "", CIRCULO, REDONDO),
        new Pieza("equis", "Equis", "", EQUIS, REDONDO), new Pieza("cuadrado", "Cuadrado", "", CUADRADO, REDONDO)};
    private final Pieza[] cajas = {new Pieza("l2", "L2", "L2", L2, CAJA), new Pieza("l1", "L1", "L1", L1, CAJA), new Pieza("r2", "R2", "R2", R2, CAJA), new Pieza("r1", "R1", "R1", R1, CAJA),
        new Pieza("select", "Select", "SELECT", SELECT, CAJA), new Pieza("start", "Start", "START", START, CAJA)};
    private final Pieza[] todas = {cruz, palanca, frente[0], frente[1], frente[2], frente[3], cajas[0], cajas[1], cajas[2], cajas[3], cajas[4], cajas[5]};
    private final Pieza menu = new Pieza("menu", "Menú", "", 0, CAJA);

    private final float dp;
    private float u = 1;
    private final Paint relleno = new Paint(Paint.ANTI_ALIAS_FLAG), linea = new Paint(Paint.ANTI_ALIAS_FLAG), letra = new Paint(Paint.ANTI_ALIAS_FLAG), marco = new Paint(Paint.ANTI_ALIAS_FLAG);
    private final Path camino = new Path();
    private final RectF caja = new RectF();
    private final SharedPreferences guardado;
    private int dedoPalanca = -1, dedoMenu = -1;
    private float ejeX, ejeY;
    private int apretado;
    private boolean pedidos, mando, vibra;
    private boolean barra;  // la de la música tapa el lugar de Select y Start, que en esa pantalla no se usan
    private int transparencia, tamano;  // en porcentaje: cuánto se ven y su tamaño, todos juntos

    // el editor
    private boolean editando;
    private Pieza elegida;
    boolean juntos = true;  // los cuatro del frente se mueven y cambian a la vez
    private float antesX, antesY, antesLejos;
    private Runnable alElegir;

    Controles(JuegoActivity a) {
        super(a);
        dp = a.getResources().getDisplayMetrics().density;
        guardado = a.getSharedPreferences("controles", Context.MODE_PRIVATE);
        pedidos = guardado.getBoolean("visibles", true);
        vibra = guardado.getBoolean("vibra", true);
        transparencia = guardado.getInt("se_ven", 45);
        tamano = guardado.getInt("tamano", 100);
        modelo(0);
        for (Pieza p : todas) p.lee(guardado.getString("p_" + p.id, ""));
        linea.setStyle(Paint.Style.STROKE);
        linea.setStrokeWidth(2 * dp);
        marco.setStyle(Paint.Style.STROKE);
        marco.setStrokeWidth(2 * dp);
        marco.setColor(0xFFF0CD6E);
        marco.setPathEffect(new DashPathEffect(new float[] {8 * dp, 5 * dp}, 0));
        letra.setTextAlign(Paint.Align.CENTER);
        letra.setFakeBoldText(true);
    }

    static float limita(float v, float a, float b) {
        return Math.max(a, Math.min(b, v));
    }

    // --- Lo que se elige en el menú ---

    boolean visibles() {
        return editando || (pedidos && !mando);
    }

    void muestra(boolean si) {
        pedidos = si;
        if (si) mando = false;  // lo pidió aunque haya un mando conectado
        guardado.edit().putBoolean("visibles", si).apply();
        suelta();
    }

    void conMando(boolean hay) {
        if (mando == hay) return;
        mando = hay;
        suelta();
    }

    int seVen() {
        return transparencia;
    }

    void seVen(int por100) {
        transparencia = por100;
        guardado.edit().putInt("se_ven", por100).apply();
        invalidate();
    }

    int tamano() {
        return tamano;
    }

    void tamano(int por100) {
        tamano = por100;
        guardado.edit().putInt("tamano", por100).apply();
        mide();
    }

    boolean vibra() {
        return vibra;
    }

    void vibra(boolean si) {
        vibra = si;
        guardado.edit().putBoolean("vibra", si).apply();
    }

    void conBarra(boolean hay) {
        if (barra == hay) return;
        barra = hay;
        invalidate();
    }

    private boolean tapada(Pieza p) {
        return barra && (p == cajas[4] || p == cajas[5]);
    }

    void suelta() {
        dedoPalanca = dedoMenu = -1;
        ejeX = ejeY = 0;
        apretado = 0;
        JuegoActivity.nativeMando(0, 0, 0);
        invalidate();
    }

    // --- Los modelos: dónde va cada pieza, en unidades de 1/432 del alto desde el borde más cercano ---

    private void pon(Pieza p, float x, float y, float w, float h) {  // sobre una pantalla de 960 x 432
        p.fx = x / 960;
        p.fy = y / 432;
        p.bw = w;
        p.bh = h;
        p.tamano = p.visible = 1;
        p.oculta = false;
    }

    void modelo(int cual) {
        pon(cruz, 98, 203, 66, 66);
        pon(palanca, 198, 350, 58, 58);
        pon(frente[0], 842, 244, 33, 33);
        pon(frente[1], 902, 304, 33, 33);
        pon(frente[2], 842, 364, 33, 33);
        pon(frente[3], 782, 304, 33, 33);
        pon(cajas[0], 70, 34, 44, 22);
        pon(cajas[1], 170, 34, 44, 22);
        pon(cajas[2], 890, 34, 44, 22);
        pon(cajas[3], 790, 34, 44, 22);
        pon(cajas[4], 428, 408, 38, 14);
        pon(cajas[5], 532, 408, 38, 14);
        if (cual == 1) {
            for (Pieza p : todas) p.tamano = 1.25f;
            cruz.fx = 112 / 960f;
            palanca.fx = 232 / 960f;
            palanca.fy = 338 / 432f;
            for (int i = 0; i < 4; ++i) {
                frente[i].fx = (825 + 75 * new int[] {0, 1, 0, -1}[i]) / 960f;
                frente[i].fy = (288 + 75 * new int[] {-1, 0, 1, 0}[i]) / 432f;
            }
            cajas[0].fx = 78 / 960f;
            cajas[1].fx = 202 / 960f;
            cajas[2].fx = 882 / 960f;
            cajas[3].fx = 758 / 960f;
            cajas[4].fx = 420 / 960f;
            cajas[5].fx = 540 / 960f;
        }
        if (cual == 2)
            for (Pieza p : todas)
                if (p != cajas[4] && p != cajas[5] && p != cajas[0] && p != cajas[1] && p != cajas[2] && p != cajas[3]) p.fx = 1 - p.fx;
        mide();
    }

    String copia() {
        final StringBuilder s = new StringBuilder();
        for (Pieza p : todas) s.append(p.guarda()).append(';');
        return s.toString();
    }

    void vuelve(String copia) {
        final String[] partes = copia.split(";");
        for (int i = 0; i < todas.length && i < partes.length; ++i) todas[i].lee(partes[i]);
        mide();
    }

    void guarda() {
        final SharedPreferences.Editor e = guardado.edit();
        for (Pieza p : todas) e.putString("p_" + p.id, p.guarda());
        e.apply();
    }

    private void mide() {
        final int w = getWidth(), h = getHeight();
        if (w == 0) return;
        // Todo se mide sobre el alto, para que quede igual al alcance del pulgar en cualquier pantalla apaisada.
        u = Math.min(h / 432f, w / 768f);
        for (Pieza p : todas) {
            p.w = p.bw * u * p.tamano * tamano / 100f;
            p.h = p.bh * u * p.tamano * tamano / 100f;
            p.x = limita(p.fx * w, Math.min(p.w, w / 2f), Math.max(w - p.w, w / 2f));
            p.y = limita(p.fy * h, Math.min(p.h, h / 2f), Math.max(h - p.h, h / 2f));
        }
        menu.x = w / 2f;
        menu.y = 20 * u;
        menu.w = 22 * u;
        menu.h = 14 * u;
        invalidate();
    }

    @Override
    protected void onSizeChanged(int w, int h, int antesW, int antesH) {
        mide();
    }

    // --- El editor ---

    void edita(boolean si, Runnable alElegir) {
        editando = si;
        this.alElegir = alElegir;
        elegida = si ? cruz : null;
        suelta();
    }

    Pieza elegida() {
        return elegida;
    }

    private boolean delFrente(Pieza p) {
        return p != null && p.forma == REDONDO;
    }

    private Pieza[] grupo() {
        return juntos && delFrente(elegida) ? frente : new Pieza[] {elegida};
    }

    String nombreElegida() {
        return juntos && delFrente(elegida) ? "Botones" : elegida == null ? "" : elegida.nombre;
    }

    void agranda(float veces) {
        final Pieza[] g = grupo();
        float cx = 0, cy = 0;
        for (Pieza p : g) {
            cx += p.x / g.length;
            cy += p.y / g.length;
        }
        for (Pieza p : g) {
            final float antes = p.tamano;
            p.tamano = limita(p.tamano * veces, 0.5f, 2.5f);
            if (g.length > 1) {  // el rombo crece entero
                final float k = p.tamano / antes;
                p.fx = limita((cx + (p.x - cx) * k) / getWidth(), 0, 1);
                p.fy = limita((cy + (p.y - cy) * k) / getHeight(), 0, 1);
            }
        }
        mide();
    }

    void aclara(float mas) {
        for (Pieza p : grupo()) p.visible = limita(p.visible + mas, 0.1f, 1);
        invalidate();
    }

    void oculta() {
        final boolean si = !elegida.oculta;
        for (Pieza p : grupo()) p.oculta = si;
        invalidate();
    }

    private void mueve(float dx, float dy) {
        final Pieza[] g = grupo();
        for (Pieza p : g) {  // el grupo se frena entero en el borde
            dx = limita(dx, p.w - p.x, getWidth() - p.w - p.x);
            dy = limita(dy, p.h - p.y, getHeight() - p.h - p.y);
        }
        for (Pieza p : g) {
            p.fx = (p.x + dx) / getWidth();
            p.fy = (p.y + dy) / getHeight();
        }
        mide();
    }

    private boolean tocaEditor(MotionEvent e) {
        final float x = e.getX(), y = e.getY();
        final float lejos = e.getPointerCount() > 1 ? (float) Math.hypot(e.getX(1) - x, e.getY(1) - y) : 0;
        switch (e.getActionMasked()) {
            case MotionEvent.ACTION_DOWN: {
                Pieza cerca = null;
                float corta = Float.MAX_VALUE;
                for (Pieza p : todas) {
                    final float d = Math.max(Math.abs(x - p.x) / (p.w + 10 * dp), Math.abs(y - p.y) / (p.h + 10 * dp));
                    if (d <= 1 && d < corta) {
                        corta = d;
                        cerca = p;
                    }
                }
                if (cerca != null) elegida = cerca;
                if (alElegir != null) alElegir.run();
                invalidate();
                break;
            }
            case MotionEvent.ACTION_MOVE:
                if (lejos > 0 && antesLejos > 0) agranda(lejos / antesLejos);  // dos dedos: el tamaño
                else if (antesLejos == 0) mueve(x - antesX, y - antesY);
                if (alElegir != null) alElegir.run();
                break;
            default: break;
        }
        antesX = x;
        antesY = y;
        antesLejos = e.getActionMasked() == MotionEvent.ACTION_POINTER_UP ? -1 : lejos;  // al levantar un dedo no se corre de golpe
        if (e.getActionMasked() == MotionEvent.ACTION_DOWN) antesLejos = 0;
        return true;
    }

    // --- Jugar ---

    private boolean sobre(Pieza p, float x, float y, float holgura) {
        return Math.abs(x - p.x) <= p.w + holgura && Math.abs(y - p.y) <= p.h + holgura;
    }

    @Override
    public boolean onTouchEvent(MotionEvent e) {
        if (editando) return tocaEditor(e);
        final int accion = e.getActionMasked(), cual = e.getActionIndex(), dedo = e.getPointerId(cual);
        final boolean baja = accion == MotionEvent.ACTION_DOWN || accion == MotionEvent.ACTION_POINTER_DOWN;
        final boolean sube = accion == MotionEvent.ACTION_UP || accion == MotionEvent.ACTION_POINTER_UP;
        if (accion == MotionEvent.ACTION_CANCEL) {
            suelta();
            return true;
        }
        if (baja && sobre(menu, e.getX(cual), e.getY(cual), 14 * dp)) dedoMenu = dedo;
        if (sube && dedo == dedoMenu) {
            suelta();
            ((JuegoActivity) getContext()).menu();
            return true;
        }
        if (!visibles()) return true;
        if (baja && dedoPalanca < 0 && !palanca.oculta && Math.hypot(e.getX(cual) - palanca.x, e.getY(cual) - palanca.y) <= palanca.w * 1.35f
                && (cruz.oculta || Math.hypot(e.getX(cual) - cruz.x, e.getY(cual) - cruz.y) > cruz.w)) dedoPalanca = dedo;
        if (sube && dedo == dedoPalanca) dedoPalanca = -1;
        int bits = 0;
        ejeX = ejeY = 0;
        for (int i = 0; i < e.getPointerCount(); ++i) {
            if (sube && i == cual) continue;
            final int id = e.getPointerId(i);
            final float x = e.getX(i), y = e.getY(i);
            if (id == dedoMenu) continue;
            if (id == dedoPalanca) {
                final float dx = (x - palanca.x) / palanca.w, dy = (y - palanca.y) / palanca.w, largo = Math.max(1f, (float) Math.hypot(dx, dy));
                ejeX = dx / largo;
                ejeY = dy / largo;
                continue;
            }
            final float cx = x - cruz.x, cy = y - cruz.y, lejos = (float) Math.hypot(cx, cy);
            if (!cruz.oculta && lejos <= cruz.w * 1.3f) {
                if (lejos > cruz.w * 0.18f) {  // ocho direcciones: cada eje cuenta si pasa de 22,5 grados
                    if (Math.abs(cx) > lejos * 0.383f) bits |= cx < 0 ? IZQUIERDA : DERECHA;
                    if (Math.abs(cy) > lejos * 0.383f) bits |= cy < 0 ? ARRIBA : ABAJO;
                }
                continue;
            }
            // Los cuatro del frente: el más cercano, y los dos si el dedo está entre medio. Las distancias, en radios de cada uno.
            float corta = Float.MAX_VALUE;
            for (Pieza p : frente)
                if (!p.oculta) corta = Math.min(corta, (float) Math.hypot(x - p.x, y - p.y) / p.w);
            if (corta <= 1.45f)
                for (Pieza p : frente)
                    if (!p.oculta && Math.hypot(x - p.x, y - p.y) / p.w <= Math.max(corta, 1.3f)) bits |= p.bit;
            for (Pieza p : cajas)
                if (!p.oculta && !tapada(p) && sobre(p, x, y, 8 * dp)) bits |= p.bit;
        }
        if (vibra && (bits & ~apretado) != 0) performHapticFeedback(HapticFeedbackConstants.KEYBOARD_TAP);
        final boolean cambia = bits != apretado || dedoPalanca >= 0 || sube;
        apretado = bits;
        JuegoActivity.nativeMando(bits, Math.round(ejeX * 32767), Math.round(ejeY * 32767));
        if (cambia) invalidate();
        return true;
    }

    // --- Dibujo ---

    private int alfa(Pieza p, int de) {
        float v = de * transparencia / 45f * p.visible;
        if (editando) v = p.oculta ? de * 0.3f : Math.max(v, de * 0.5f);
        return Math.round(limita(v, 0, 255)) << 24;
    }

    private void color(Pieza p, boolean abajo) {
        relleno.setColor(abajo ? 0xF0CD6E | alfa(p, 150) : 0xFFFFFF | alfa(p, 28));
        linea.setColor(0xFFFFFF | alfa(p, 120));
        letra.setColor(0xFFFFFF | alfa(p, 190));
    }

    @Override
    protected void onDraw(Canvas c) {
        if (editando) c.drawColor(0x70000000);
        else {
            relleno.setColor(0xFFFFFF | Math.round(limita(90 * transparencia / 45f, 50, 160)) << 24);
            for (int i = -1; i <= 1; ++i) c.drawRoundRect(menu.x - menu.w * 0.5f, menu.y + i * 5 * dp - dp, menu.x + menu.w * 0.5f, menu.y + i * 5 * dp + dp, dp, dp, relleno);
        }
        if (!visibles()) return;
        if (editando || !cruz.oculta) {
            final float r = cruz.w, a = r * 0.36f;
            for (int i = 0; i < 4; ++i) {
                color(cruz, (apretado & (i == 0 ? ARRIBA : i == 1 ? DERECHA : i == 2 ? ABAJO : IZQUIERDA)) != 0);
                c.save();
                c.rotate(90 * i, cruz.x, cruz.y);
                camino.reset();
                camino.moveTo(cruz.x - a, cruz.y - r);
                camino.lineTo(cruz.x + a, cruz.y - r);
                camino.lineTo(cruz.x + a, cruz.y - a);
                camino.lineTo(cruz.x, cruz.y - a * 0.15f);
                camino.lineTo(cruz.x - a, cruz.y - a);
                camino.close();
                c.drawPath(camino, relleno);
                c.drawPath(camino, linea);
                c.restore();
            }
        }
        if (editando || !palanca.oculta) {
            color(palanca, false);
            c.drawCircle(palanca.x, palanca.y, palanca.w, relleno);
            c.drawCircle(palanca.x, palanca.y, palanca.w, linea);
            relleno.setColor(dedoPalanca >= 0 ? 0xF0CD6E | alfa(palanca, 150) : 0xFFFFFF | alfa(palanca, 55));
            c.drawCircle(palanca.x + ejeX * palanca.w * 0.6f, palanca.y + ejeY * palanca.w * 0.6f, palanca.w * 0.46f, relleno);
        }
        for (Pieza p : frente) {
            if (p.oculta && !editando) continue;
            color(p, (apretado & p.bit) != 0);
            c.drawCircle(p.x, p.y, p.w, relleno);
            c.drawCircle(p.x, p.y, p.w, linea);
            figura(c, p);
        }
        for (Pieza p : cajas) {
            if ((p.oculta || tapada(p)) && !editando) continue;
            color(p, (apretado & p.bit) != 0);
            letra.setTextSize(Math.min(p.h * 0.9f, p.w * 0.5f));
            caja.set(p.x - p.w, p.y - p.h, p.x + p.w, p.y + p.h);
            c.drawRoundRect(caja, p.h * 0.6f, p.h * 0.6f, relleno);
            c.drawRoundRect(caja, p.h * 0.6f, p.h * 0.6f, linea);
            c.drawText(p.texto, p.x, p.y + letra.getTextSize() * 0.36f, letra);
        }
        if (editando && elegida != null)
            for (Pieza p : grupo()) c.drawRoundRect(p.x - p.w - 5 * dp, p.y - p.h - 5 * dp, p.x + p.w + 5 * dp, p.y + p.h + 5 * dp, 8 * dp, 8 * dp, marco);
    }

    private void figura(Canvas c, Pieza p) {
        final float r = p.w * 0.42f;
        camino.reset();
        if (p.bit == CIRCULO) camino.addCircle(p.x, p.y, r, Path.Direction.CW);
        else if (p.bit == CUADRADO) camino.addRect(p.x - r * 0.9f, p.y - r * 0.9f, p.x + r * 0.9f, p.y + r * 0.9f, Path.Direction.CW);
        else if (p.bit == EQUIS) {
            camino.moveTo(p.x - r, p.y - r);
            camino.lineTo(p.x + r, p.y + r);
            camino.moveTo(p.x + r, p.y - r);
            camino.lineTo(p.x - r, p.y + r);
        } else {
            camino.moveTo(p.x, p.y - r * 1.1f);
            camino.lineTo(p.x + r * 1.1f, p.y + r * 0.8f);
            camino.lineTo(p.x - r * 1.1f, p.y + r * 0.8f);
            camino.close();
        }
        c.drawPath(camino, linea);
    }
}
