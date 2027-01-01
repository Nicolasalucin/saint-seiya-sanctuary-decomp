// Telefonos de 32 bits: copiar y borrar memoria con lo que trae el sistema (F-0290).
// En ARM de 32 bits el compilador llama a __aeabi_memcpy y compania. La biblioteca estatica de wgpu trae las suyas (de compiler_builtins, de a una
// palabra) y el enlazador las tomaba para TODO el programa: 6,5 % del hilo de emulacion en un Galaxy J2 Prime. Estas son las del sistema, con NEON.
#if defined(__ANDROID__) && defined(__arm__)
extern "C" {
#define SS_SAME(name, target) [[gnu::naked, gnu::used]] void name() { __asm__("b " #target); }
#define SS_FILL(name) [[gnu::naked, gnu::used]] void name() { __asm__("mov r3, r1\n mov r1, r2\n mov r2, r3\n b memset"); }   // (lugar, bytes, valor)
#define SS_CLEAR(name) [[gnu::naked, gnu::used]] void name() { __asm__("mov r2, r1\n mov r1, #0\n b memset"); }              // (lugar, bytes)
SS_SAME(__aeabi_memcpy, memcpy) SS_SAME(__aeabi_memcpy4, memcpy) SS_SAME(__aeabi_memcpy8, memcpy)
SS_SAME(__aeabi_memmove, memmove) SS_SAME(__aeabi_memmove4, memmove) SS_SAME(__aeabi_memmove8, memmove)
SS_FILL(__aeabi_memset) SS_FILL(__aeabi_memset4) SS_FILL(__aeabi_memset8)
SS_CLEAR(__aeabi_memclr) SS_CLEAR(__aeabi_memclr4) SS_CLEAR(__aeabi_memclr8)
}
#endif
