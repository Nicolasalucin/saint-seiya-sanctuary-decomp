# Programas en los mods (`plugins/`): diseño, sin fecha

La v1.0 **no carga ningún programa**: si un mod trae `plugins/`, se avisa en el registro y se ignora. Este documento fija el contrato propuesto para que una
versión futura lo implemente sin cambiar `mod.json`. Nada de lo que sigue existe todavía.

## Por qué no ahora

- El motor lee el combate por direcciones de memoria sueltas (`vu_wounds.inc`). Publicarlas ataría cada mod a una versión exacta.
- Una DLL corre con todos los permisos del usuario. No se puede aislar dentro del proceso: hace falta un aviso claro y una activación aparte.
- Hay dos ejecutables (AVX2 y SSE4.1). Una DLL compilada con AVX2 cerraría el segundo en una PC vieja.
- ONLINE exige que las dos PC calculen lo mismo. Un programa que escriba en la memoria del juego lo rompe.

## Contrato propuesto

Un solo archivo por mod, `plugins/mod.dll`, en C puro:

```c
#define SS_MOD_API 1

typedef struct SsFighter { uint32_t id; float life; uint32_t action; float bones[64][16]; } SsFighter;   /* copia, solo lectura */
typedef struct SsScene   { uint32_t frame, phase; int32_t bba_attacker, bba_attack; float bba_clock; SsFighter fighter[2]; } SsScene;

typedef struct SsHost {
    uint32_t api, size;
    void (*log)(const char *text);
    int  (*add_mark)(int fighter, int bone, const float point[3], int kind);  /* solo dibujo */
    int  (*add_blood)(int fighter, int bone, const float point[3], int drops);
} SsHost;

typedef struct SsMod {
    uint32_t api, size;
    void (*frame)(const SsScene *scene);   /* una vez por cuadro */
    void (*close)(void);
} SsMod;

__declspec(dllexport) int ss_mod_open(const SsHost *host, SsMod *mod);   /* 0: listo */
```

Reglas:

1. `api` distinto de `SS_MOD_API`: no se carga. Los campos nuevos van siempre al final; `size` dice cuántos hay.
2. La DLL recibe copias. No hay ninguna función que escriba en la memoria del juego ni que cambie sus ciclos.
3. Todo se llama desde el hilo de dibujo, nunca desde el del juego.
4. Se compila para x86-64 básico (sin AVX), así sirve en los dos ejecutables.
5. El launcher pide confirmación la primera vez y guarda la suma SHA-256 aprobada. Si el archivo cambia, vuelve a preguntar.
6. Con un programa activo, ONLINE queda apagado (`online_safe: false` implícito) hasta probar entre dos PC que la memoria y los ciclos no cambian.
7. Si el juego se cierra con un programa activo, la próxima vez arranca con ese mod apagado y lo dice.

## Tiempos de Big Bang sin recompilar

El juego ya lee `config/bba_timings.json`, lo valida y deja la tabla en `PS2_BBA_SCRIPTS`:

```
10,1,230:16:22|256:34:43|287:52:64|449:64:64;10,2,214:44:64|373:64:64
```

Es `personaje,ataque,momento:daño:marcas|...`, con los ataques separados por `;`. Son los mismos datos que la tabla `kScripts` del prototipo de daño progresivo
(F-0264, rama aparte). Para que valga sin recompilar, ese prototipo tiene que integrarse y su `script_of()` buscar primero en esta tabla. Después de ese
único cambio, agregar un ataque es editar el JSON.

El daño trasero necesita además saber en qué cara del cuerpo pega cada golpe. Eso no está en la tabla: haría falta un campo nuevo.

## Qué sigue siendo un parche en la v0.9.1

| Cambio | Por qué | Cómo dejaría de serlo |
|---|---|---|
| Daño progresivo en Big Bang | El motor publicado no tiene el mecanismo | Integrar el prototipo y leer `PS2_BBA_SCRIPTS` |
| Daño trasero en Big Bang | Es lógica nueva sobre los huesos | `add_mark` y `SsScene`, o integrarlo al motor |
| `propuesta_hd630.diff` | Cambia código del camino de dibujo | Integrarlo como opción, una vez medido en una HD 630 |
| Sombreador de brillo y heridas (`hwdraw.wgsl`) | Va compilado y se recorta según las opciones | Un `shaders/hwdraw.wgsl` con la misma prueba previa que `gs.wgsl` |
