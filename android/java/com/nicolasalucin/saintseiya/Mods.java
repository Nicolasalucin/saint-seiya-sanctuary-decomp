package com.nicolasalucin.saintseiya;

import android.content.ContentResolver;
import android.content.Context;
import android.database.Cursor;
import android.net.Uri;
import android.provider.DocumentsContract;
import android.provider.OpenableColumns;

import java.io.File;
import java.io.FileOutputStream;
import java.io.IOException;
import java.io.InputStream;
import java.io.OutputStream;
import java.util.zip.ZipEntry;
import java.util.zip.ZipInputStream;

/** Trae un mod que eligió el jugador (un .zip o una carpeta) a mods/, adentro de la app. */
final class Mods {
    private static final long TOPE = 2L << 30;  // bytes descomprimidos: más que eso no es un mod
    private static final int MAS_ARCHIVOS = 50_000;

    private Mods() {}

    /** Devuelve el nombre de la carpeta que quedó. Si algo falla no queda nada a medias. */
    static String trae(Context c, Uri de, boolean carpeta, File mods) throws IOException {
        final File nueva = new File(mods, ".copiando");
        borra(nueva);
        if (!nueva.mkdirs()) throw new IOException("no se pudo crear la carpeta");
        try {
            String nombre;
            if (carpeta) {
                final String raiz = DocumentsContract.getTreeDocumentId(de);
                nombre = nombreDe(c.getContentResolver(), DocumentsContract.buildDocumentUriUsingTree(de, raiz));
                copia(c.getContentResolver(), de, raiz, nueva, new long[2]);
            } else {
                nombre = nombreDe(c.getContentResolver(), de).replaceAll("(?i)\\.zip$", "");
                try (InputStream in = c.getContentResolver().openInputStream(de)) {
                    if (in == null) throw new IOException("no se pudo leer el archivo");
                    descomprime(in, nueva);
                }
            }
            // El .zip suele traer una sola carpeta con todo adentro: esa es el mod.
            File raiz = nueva;
            for (int i = 0; i < 3; ++i) {
                final File[] hay = raiz.listFiles();
                if (hay == null || hay.length == 0) throw new IOException("no hay archivos");
                if (hay.length != 1 || !hay[0].isDirectory() || esParteDeMod(hay[0].getName())) break;
                raiz = hay[0];
                nombre = raiz.getName();
            }
            nombre = limpia(nombre);
            final File queda = new File(mods, nombre);
            borra(queda);  // una versión anterior del mismo mod
            if (!raiz.renameTo(queda)) throw new IOException("no se pudo guardar " + nombre);
            return nombre;
        } finally {
            borra(nueva);
        }
    }

    /** Las carpetas que un mod lleva en su raíz (docs/MODS_V091.md): una sola de estas no es un envoltorio. */
    private static boolean esParteDeMod(String n) {
        return n.toLowerCase(java.util.Locale.ROOT).matches("audio|text|textures|video|latino|shaders|config|plugins|data|se|bgm|comic|fixed_textures|assets|characters");
    }

    private static String limpia(String n) {
        final String s = n.replaceAll("[\\\\/:*?\"<>|,\\p{Cntrl}]", "_").replaceAll("^[. ]+|[. ]+$", "");
        return s.isEmpty() ? "mod" : s;
    }

    private static String nombreDe(ContentResolver r, Uri u) {
        try (Cursor q = r.query(u, new String[] {OpenableColumns.DISPLAY_NAME}, null, null, null)) {
            if (q != null && q.moveToFirst() && q.getString(0) != null) return q.getString(0);
        }
        return "mod";
    }

    private static void descomprime(InputStream de, File a) throws IOException {
        final String raiz = a.getCanonicalPath() + File.separator;
        final byte[] b = new byte[1 << 16];
        long total = 0;
        int archivos = 0;
        try (ZipInputStream z = new ZipInputStream(de)) {
            for (ZipEntry e; (e = z.getNextEntry()) != null;) {
                final File f = new File(a, e.getName().replace('\\', '/'));
                if (!f.getCanonicalPath().startsWith(raiz)) {
                    if (f.getCanonicalPath().equals(a.getCanonicalPath())) continue;
                    throw new IOException("el .zip quiere escribir fuera de su carpeta");
                }
                if (e.isDirectory()) {
                    f.mkdirs();
                    continue;
                }
                if (++archivos > MAS_ARCHIVOS) throw new IOException("demasiados archivos");
                f.getParentFile().mkdirs();
                try (OutputStream out = new FileOutputStream(f)) {
                    for (int n; (n = z.read(b)) > 0;) {
                        if ((total += n) > TOPE) throw new IOException("es demasiado grande");
                        out.write(b, 0, n);
                    }
                }
            }
        }
        if (archivos == 0) throw new IOException("no es un .zip o está vacío");
    }

    private static void copia(ContentResolver r, Uri arbol, String carpeta, File a, long[] cuenta) throws IOException {
        final Uri hijos = DocumentsContract.buildChildDocumentsUriUsingTree(arbol, carpeta);
        try (Cursor q = r.query(hijos, new String[] {DocumentsContract.Document.COLUMN_DOCUMENT_ID, DocumentsContract.Document.COLUMN_DISPLAY_NAME, DocumentsContract.Document.COLUMN_MIME_TYPE}, null, null, null)) {
            while (q != null && q.moveToNext()) {
                final String id = q.getString(0), nombre = limpia(q.getString(1));
                final File f = new File(a, nombre);
                if (DocumentsContract.Document.MIME_TYPE_DIR.equals(q.getString(2))) {
                    f.mkdirs();
                    copia(r, arbol, id, f, cuenta);
                    continue;
                }
                if (++cuenta[0] > MAS_ARCHIVOS) throw new IOException("demasiados archivos: elegí la carpeta del mod");
                final byte[] b = new byte[1 << 16];
                try (InputStream in = r.openInputStream(DocumentsContract.buildDocumentUriUsingTree(arbol, id)); OutputStream out = new FileOutputStream(f)) {
                    for (int n; in != null && (n = in.read(b)) > 0;) {
                        if ((cuenta[1] += n) > TOPE) throw new IOException("es demasiado grande: elegí la carpeta del mod");
                        out.write(b, 0, n);
                    }
                }
            }
        }
    }

    static void borra(File f) {
        final File[] hijos = f.listFiles();
        if (hijos != null)
            for (File h : hijos) borra(h);
        f.delete();
    }
}
