package com.nicolasalucin.saintseiya;

import android.app.AlertDialog;
import android.content.Context;
import android.content.SharedPreferences;

import java.io.BufferedReader;
import java.io.File;
import java.io.FileReader;
import java.io.IOException;
import java.util.HashMap;
import java.util.Map;

/**
 * La recomendación de ahorro. El programa anota en saves/ahorro.txt si la última pelea no anduvo fluida (src/app/saving_advice.hpp); al abrir el juego se propone el nivel que
 * sigue. Nada cambia sin que el jugador lo acepte, y lo que no quiso no se vuelve a preguntar.
 */
final class Ahorro {
    private static final int VECES = 100, CADA = 250;  // el programa atiende el pedido cuando abrió su ventana: hasta 25 segundos

    private final JuegoActivity juego;
    private final SharedPreferences guardado;
    private final File nota;

    Ahorro(JuegoActivity j) {
        juego = j;
        guardado = j.getSharedPreferences("ahorro", Context.MODE_PRIVATE);
        nota = new File(JuegoActivity.carpeta(j), "saves/ahorro.txt");
    }

    void pregunta() {
        final Map<String, String> n = lee();
        final String nivel = n.get("sugerido");
        if (!"medio".equals(nivel) && !"maximo".equals(nivel) || guardado.getBoolean("no_" + nivel, false)) return;
        final boolean medio = nivel.equals("medio");
        new AlertDialog.Builder(juego).setTitle("¿Usar el ahorro " + (medio ? "medio" : "máximo") + "?")
            .setMessage("En la última pelea se vieron unas " + n.get("imagenes") + " imágenes por segundo. " + (medio
                ? "El ahorro medio achica la imagen a 3/4 (sin Vulkan) y dibuja menos partículas."
                : "El ahorro máximo achica la imagen a la mitad (sin Vulkan), dibuja pocas partículas y busca 25 imágenes parejas por segundo en la pelea.")
                + "\n\nEl juego se reinicia. Se cambia cuando quieras en el menú, sección Imagen.")
            .setPositiveButton("Usarlo", (d, i) -> {
                olvida();
                JuegoActivity.nativePide("ahorro = " + nivel);
                reinicia(nivel, VECES);
            })
            .setNegativeButton("No", (d, i) -> {
                olvida();
                guardado.edit().putBoolean("no_" + nivel, true).apply();
            }).show();
    }

    private void reinicia(String nivel, int veces) {
        juego.getWindow().getDecorView().postDelayed(() -> {
            if (("\n" + JuegoActivity.nativeOpciones()).contains("\nahorro = " + nivel + "\n")) juego.getWindow().getDecorView().postDelayed(juego::reinicia, CADA);  // ya rige y se está guardando
            else if (veces > 0) reinicia(nivel, veces - 1);
        }, CADA);
    }

    private void olvida() {
        if (!nota.delete()) android.util.Log.w("SaintSeiya", "no se pudo borrar " + nota);
    }

    private Map<String, String> lee() {
        final Map<String, String> n = new HashMap<>();
        if (!nota.exists()) return n;
        try (BufferedReader r = new BufferedReader(new FileReader(nota))) {
            for (String renglon; (renglon = r.readLine()) != null;) {
                final int igual = renglon.indexOf('=');
                if (igual > 0) n.put(renglon.substring(0, igual).trim(), renglon.substring(igual + 1).trim());
            }
        } catch (IOException e) {
            android.util.Log.w("SaintSeiya", "ahorro: " + e);
        }
        return n;
    }
}
