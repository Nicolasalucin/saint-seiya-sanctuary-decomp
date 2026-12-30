package com.nicolasalucin.saintseiya;

import android.app.Service;
import android.content.Intent;
import android.os.Binder;
import android.os.IBinder;
import android.os.Process;

/** Otro proceso del mismo programa, sin ventana: arma el estado con el que empiezan las peleas ONLINE y termina. */
public class PreparaService extends Service {
    private boolean corriendo;

    static native void nativeAuxiliar(String archivos, String apk, String[] argumentos);

    @Override
    public IBinder onBind(Intent intent) {
        if (!corriendo && intent.hasExtra("args")) {
            corriendo = true;
            final String[] argumentos = intent.getStringArrayExtra("args");
            final String archivos = JuegoActivity.carpeta(this).getAbsolutePath(), apk = getPackageCodePath();
            new Thread(null, () -> {
                System.loadLibrary("SDL3");
                System.loadLibrary("main");
                nativeAuxiliar(archivos, apk, argumentos);
                Process.killProcess(Process.myPid());
            }, "auxiliar", 16 << 20).start();
        }
        return new Binder();
    }

    @Override
    public boolean onUnbind(Intent intent) {  // el juego ya no lo espera
        Process.killProcess(Process.myPid());
        return false;
    }
}
