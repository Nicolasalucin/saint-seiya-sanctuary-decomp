package com.nicolasalucin.saintseiya;

import android.view.Gravity;
import android.view.ViewGroup;
import android.widget.FrameLayout;
import android.widget.LinearLayout;
import android.widget.TextView;

/** La barra del editor de controles, en el medio de la pantalla: lo que toca fuera de ella mueve las piezas (Controles.edita). */
final class EditorControles extends LinearLayout {
    private final Controles c;
    private final Panel p;  // solo para armar los botones con el mismo aspecto
    private final String antes;
    private final TextView nombre, juntos, oculta;
    private int modelo;

    EditorControles(JuegoActivity juego, Panel p) {
        super(juego);
        this.p = p;
        c = juego.controles();
        antes = c.copia();
        setOrientation(VERTICAL);
        setBackground(Panel.forma(0xE6101528, p.px(14)));
        setPadding(p.px(12), p.px(8), p.px(12), p.px(10));
        setClickable(true);
        final TextView ayuda = p.texto("Arrastrá para mover · dos dedos para agrandar", Panel.TENUE, 11.5f, false);
        ayuda.setGravity(Gravity.CENTER);
        addView(ayuda);
        nombre = p.texto("", Panel.ORO, 15, true);
        nombre.setGravity(Gravity.CENTER);
        addView(nombre, new LayoutParams(ViewGroup.LayoutParams.MATCH_PARENT, ViewGroup.LayoutParams.WRAP_CONTENT));
        final LinearLayout uno = renglon();
        pon(uno, "− Tamaño", () -> c.agranda(1 / 1.08f));
        pon(uno, "Tamaño +", () -> c.agranda(1.08f));
        pon(uno, "− Visible", () -> c.aclara(-0.1f));
        pon(uno, "Visible +", () -> c.aclara(0.1f));
        final LinearLayout dos = renglon();
        juntos = pon(dos, "", () -> c.juntos = !c.juntos);
        oculta = pon(dos, "", c::oculta);
        pon(dos, "Modelo", () -> {
            modelo = (modelo + 1) % Controles.MODELOS.length;
            c.modelo(modelo);
        });
        final LinearLayout tres = renglon();
        pon(tres, "Descartar", () -> {
            c.vuelve(antes);
            juego.cierraEditor();
        });
        pon(tres, "De fábrica", () -> c.modelo(modelo = 0));
        final TextView listo = p.boton("Listo", Panel.ORO, 0xFF17130A, () -> {
            c.guarda();
            juego.cierraEditor();
        });
        tres.addView(listo, margen());
        cuenta();
    }

    FrameLayout.LayoutParams lugar() {
        return new FrameLayout.LayoutParams(ViewGroup.LayoutParams.WRAP_CONTENT, ViewGroup.LayoutParams.WRAP_CONTENT, Gravity.CENTER);
    }

    private LinearLayout renglon() {
        final LinearLayout r = new LinearLayout(getContext());
        r.setGravity(Gravity.CENTER);
        final LayoutParams m = new LayoutParams(ViewGroup.LayoutParams.MATCH_PARENT, ViewGroup.LayoutParams.WRAP_CONTENT);
        m.topMargin = p.px(6);
        addView(r, m);
        return r;
    }

    private LayoutParams margen() {
        final LayoutParams m = new LayoutParams(ViewGroup.LayoutParams.WRAP_CONTENT, p.px(36));
        m.leftMargin = m.rightMargin = p.px(3);
        return m;
    }

    private TextView pon(LinearLayout r, String t, Runnable alTocar) {
        final TextView b = p.boton(t, Panel.FICHA, Panel.TEXTO, () -> {
            alTocar.run();
            cuenta();
        });
        r.addView(b, margen());
        return b;
    }

    void descarta() {
        c.vuelve(antes);
    }

    /** La pieza elegida y cómo está. */
    void cuenta() {
        final Controles.Pieza e = c.elegida();
        if (e == null) return;
        nombre.setText(c.nombreElegida() + "  ·  tamaño " + Math.round(e.tamano * 100) + " %  ·  visible " + Math.round(e.visible * 100) + " %" + (e.oculta ? "  ·  oculto" : ""));
        juntos.setText(c.juntos ? "△○×□: juntos" : "△○×□: sueltos");
        oculta.setText(e.oculta ? "Mostrar" : "Ocultar");
    }
}
