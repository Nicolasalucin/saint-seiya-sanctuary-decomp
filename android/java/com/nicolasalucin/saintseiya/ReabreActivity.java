package com.nicolasalucin.saintseiya;

import android.app.Activity;
import android.content.Intent;
import android.os.Bundle;
import android.os.Process;

import java.io.File;

/** En otro proceso: espera a que el juego termine de cerrarse y lo vuelve a abrir, para las opciones que se leen al empezar. */
public class ReabreActivity extends Activity {
    @Override
    protected void onCreate(Bundle estado) {
        super.onCreate(estado);
        final int viejo = getIntent().getIntExtra("proceso", 0);
        final Bundle extras = getIntent().getBundleExtra("extras");
        new Thread(() -> {
            for (int i = 0; i < 100 && viejo != 0 && new File("/proc/" + viejo).exists(); ++i) {
                try {
                    Thread.sleep(50);
                } catch (InterruptedException e) {
                    break;
                }
            }
            final Intent i = new Intent(this, JuegoActivity.class).addFlags(Intent.FLAG_ACTIVITY_NEW_TASK);
            if (extras != null) i.putExtras(extras);
            startActivity(i);
            finishAndRemoveTask();
            try {
                Thread.sleep(500);
            } catch (InterruptedException e) {
                android.util.Log.w("SaintSeiya", "no se esperó al cerrar");
            }
            Process.killProcess(Process.myPid());
        }).start();
    }
}
