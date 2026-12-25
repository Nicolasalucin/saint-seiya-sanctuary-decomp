// audio: funciones limpias que llaman a otras del juego (corrutinas con Guest, como las de
// core_engine_tasks.cpp). Lo incluye overrides.cpp; el despacho (start con el marco del original), is_clean y los
// retornos en kCleanReturns estan alla. Registros: v0, v1 y f0 quedan como en el original. Los argumentos que el
// original pone antes de llamar se ponen igual; los que no toca quedan como los dejo la llamada anterior (o quien
// llamo). Los destinos sin nombre van por su direccion.
// l59-l77 (2026-12-15, pc2).

namespace {

// FUN_001CCD50: llama a FUN_00100380 con los registros como llegaron; devuelve lo que devuelve esa llamada.
Task forward_001CCD50(Guest &g) {
    Cpu &c = *g.c;
    g.cycles(4);
    co_await g.invoke(0x00100380u, 0x001CCD60u);
    g.cycles(3);
    co_return c.r[v0].d[0];
}

// FUN_001CCD70: llama a FUN_00100480 con los registros como llegaron; devuelve lo que devuelve esa llamada.
Task forward_001CCD70(Guest &g) {
    Cpu &c = *g.c;
    g.cycles(4);
    co_await g.invoke(0x00100480u, 0x001CCD80u);
    g.cycles(3);
    co_return c.r[v0].d[0];
}

// FUN_001CEA60: busca el archivo de nombre a1 (file_id_by_name_00154A70 con a1 = 0) y lo reproduce con
// stream_player_play_file_001CEAA0(a0, id).
Task play_file_by_name_1cea60(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    g.cycles(7);
    co_await g.invoke(0x00154A70u, 0x001CEA7Cu, g.arg(1), std::uint64_t{0});
    g.cycles(3);
    co_await g.invoke(0x001CEAA0u, 0x001CEA88u, self, c.r[v0].d[0]);
    g.cycles(4);
    co_return c.r[v0].d[0];
}

// FUN_001CE870: lee el estado (+8) de lo que devuelve FUN_00359190 y llama a FUN_00314BB0 con a0 = *a0 y
// a1 = 1 si el estado es 1 (v0 queda con lo contrario).
Task set_flag_from_state_1ce870(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t object = static_cast<std::uint32_t>(g.arg(0));
    g.cycles(5);
    co_await g.invoke(0x00359190u, 0x001CE884u);
    li(c, v0, g.read32(c.r[v0].w[0] + 8u));
    c.r[v0].d[0] = (c.r[v0].d[0] ^ 1ull) != 0ull ? 1ull : 0ull;
    g.cycles(6);
    co_await g.invoke(0x00314BB0u, 0x001CE89Cu, g.read32(object), c.r[v0].d[0] ^ 1ull);
    g.cycles(4);
    co_return c.r[v0].d[0];
}

// FUN_0021F600: busca con FUN_0021F650 (a1 = a2, a2 = &salida+60, a3 = &salida+56, en el marco) y despues
// llama a sound_bank_play_001CC8C0(a0, a1, *(salida+60), *(salida+56)) con a0 y a1 como llegaron.
Task sound_bank_play_lookup_21f600(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint64_t second = g.arg(1);
    const std::uint32_t frame = c.r[sp].w[0];
    li(c, a3, frame + 56u);
    c.r[a1].d[0] = c.r[a2].d[0];
    li(c, a2, frame + 60u);
    g.cycles(10);
    co_await g.invoke(0x0021F650u, 0x0021F628u);
    li(c, a2, g.read32(frame + 60u));
    li(c, a3, g.read32(frame + 56u));
    g.cycles(5);
    co_await g.invoke(0x001CC8C0u, 0x0021F63Cu, self, second);
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_00314F90: llama a FUN_002F2E08 con a0 = el miembro +48 de a1; despues llama al metodo +40 del miembro
// con a1 = 1 si esa llamada devolvio cero (si no 0). Devuelve 1.
Task call_method40_by_result_314f90(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t holder = static_cast<std::uint32_t>(g.arg(1));
    g.cycles(6);
    co_await g.invoke(0x002F2E08u, 0x00314FA8u, g.read32(holder + 48u));
    const std::uint32_t member = g.read32(holder + 48u);
    const std::uint64_t empty = c.r[v0].d[0] == 0ull ? 1ull : 0ull;
    const std::uint32_t method = g.read32(g.read32(member) + 40u);
    li(c, v0, method);
    g.cycles(8);
    co_await g.invoke(method, 0x00314FC8u, member, empty);
    li(c, v0, 1u);
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_0021FA50: si hay bufer en +136 lo libera con operator_delete_array_00100380 (bufer - 16); despues borra
// +136, las medias palabras +132 y +134, y llama a FUN_00136940 con a0 = a0 + 72.
Task free_buffer136_then_136940_21fa50(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t object = static_cast<std::uint32_t>(g.arg(0));
    const std::uint32_t buffer = g.read32(object + 136u);
    li(c, v0, buffer);
    g.cycles(6);
    if (c.r[v0].d[0] != 0ull) {
        g.cycles(2);
        co_await g.invoke(0x00100380u, 0x0021FA70u, buffer - 16u);
    }
    g.write32(object + 136u, 0u);
    g.write16(object + 132u, 0u);
    g.write16(object + 134u, 0u);
    g.cycles(5);
    co_await g.invoke(0x00136940u, 0x0021FA84u, object + 72u);
    g.cycles(4);
    co_return c.r[v0].d[0];
}

// FUN_001CCD90: llama a FUN_001175B8 con a0 = 0x00468670, a1 = 0 y a2 = 0; devuelve 1, o 0 si devolvio negativo.
Task call_1175b8_ok_1ccd90(Guest &g) {
    Cpu &c = *g.c;
    std::uint64_t result = 1ull;
    g.cycles(9);
    co_await g.invoke(0x001175B8u, 0x001CCDB4u, 0x00468670u, std::uint64_t{0}, std::uint64_t{0});
    g.cycles(2);
    if (c.r[v0].sd[0] < 0) {
        g.cycles(2);
        result = 0ull;
        co_await g.loop(0x001CCDBCu);
    }
    g.cycles(2);
    c.r[v0].d[0] = result;
    g.cycles(4);
    co_return c.r[v0].d[0];
}

// FUN_00314FE0: con el miembro +48 de a1 llama a su metodo +28 (a1 como llego) y a su metodo +40 con a1 = 0;
// despues borra +56, el byte +60 y las medias palabras +64 y +66 de a1. Devuelve 1.
Task stop_member48_314fe0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t holder = static_cast<std::uint32_t>(g.arg(1));
    std::uint32_t member = g.read32(holder + 48u);
    std::uint32_t method = g.read32(g.read32(member) + 28u);
    li(c, v0, method);
    g.cycles(8);
    co_await g.invoke(method, 0x00315000u, member);
    member = g.read32(holder + 48u);
    method = g.read32(g.read32(member) + 40u);
    li(c, v0, method);
    g.cycles(5);
    co_await g.invoke(method, 0x00315014u, member, std::uint64_t{0});
    g.write32(holder + 56u, 0u);
    g.write8(holder + 60u, 0u);
    g.write16(holder + 66u, 0u);
    g.write16(holder + 64u, 0u);
    li(c, v0, 1u);
    g.cycles(9);
    co_return c.r[v0].d[0];
}

// FUN_001CC650: volumen = (int)(127.0f * f12), 127 si llega a 128 o mas; llama a FUN_002B9BF0 con
// a0 = (*a0 << 16) + (a1 & 0xFFFF), a1 = a1 >> 16, a2 = volumen y a3 = a2 como llego.
Task set_voice_volume_1cc650(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t object = static_cast<std::uint32_t>(g.arg(0));
    const std::uint32_t packed = static_cast<std::uint32_t>(g.arg(1));
    c.r[a3].d[0] = c.r[a2].d[0];
    c.r[v1].d[0] = packed & 0xFFFFu;
    c.r[a1].d[0] = (packed >> 16) & 0xFFFFu;
    c.f[0] = fp::ee::mul(c.fcr31, 0x42FE0000u, c.f[12]);
    c.f[0] = fp::cvt_w_s(c.f[0]);
    li(c, a2, c.f[0]);
    g.cycles(15);
    if (!(c.r[a2].sd[0] < 128ll)) {
        li(c, a2, 127u);
        g.cycles(1);
    }
    li(c, v0, g.read32(object) << 16);
    li(c, a0, c.r[v0].w[0] + c.r[v1].w[0]);
    g.cycles(4);
    co_await g.invoke(0x002B9BF0u, 0x001CC6A0u);
    g.cycles(3);
    co_return c.r[v0].d[0];
}

// FUN_0021FB40: sound_bank_construct_001CCFA0(a0) y task_construct_00136ED0(a0 + 72, 2560); tablas 0x004C34B0
// (+68), 0x004C34C4 (+128), 0x004C34CC (+92) y 0x004C34D8 (+108); borra las medias palabras +132 y +134 y +136.
// Devuelve a0.
Task construct_bank_task_21fb40(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint32_t object = static_cast<std::uint32_t>(self);
    g.cycles(5);
    co_await g.invoke(0x001CCFA0u, 0x0021FB54u);
    g.cycles(3);
    co_await g.invoke(0x00136ED0u, 0x0021FB60u, object + 72u, 2560u);
    g.write32(object + 68u, 0x004C34B0u);
    g.write32(object + 128u, 0x004C34C4u);
    g.write32(object + 92u, 0x004C34CCu);
    g.write32(object + 108u, 0x004C34D8u);
    g.write16(object + 132u, 0u);
    g.write16(object + 134u, 0u);
    g.write32(object + 136u, 0u);
    li(c, v1, 0x004C34D8u);
    c.r[v0].d[0] = self;
    g.cycles(20);
    co_return c.r[v0].d[0];
}

// FUN_001CF720 (destructor): si a0 no es nulo pone la tabla 0x004BF948 en +8, llama a
// destroy_new_array_00101F90(+4, 0x001CEC40), borra +4 y, si la media palabra a1 es positiva, libera a0 con
// operator_delete_00100400. Devuelve a0.
Task stream_destruct_1cf720(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint64_t flags = g.arg(1);
    const std::uint32_t object = static_cast<std::uint32_t>(self);
    g.cycles(7);
    if (self != 0ull) {
        li(c, v0, 0x004BF948u);
        g.write32(object + 8u, 0x004BF948u);
        li(c, a0, g.read32(object + 4u));
        g.cycles(7);
        li(c, a1, 0x001CEC40u);
        co_await g.invoke(0x00101F90u, 0x001CF758u);
        c.r[v0].d[0] = static_cast<std::uint64_t>(static_cast<std::int64_t>(static_cast<std::int16_t>(flags)));
        g.write32(object + 4u, 0u);
        g.cycles(4);
        if (c.r[v0].sd[0] > 0) {
            g.cycles(2);
            co_await g.invoke(0x00100400u, 0x001CF770u, self);
        }
    }
    c.r[v0].d[0] = self;
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_001CE930: volumen = f12 por el factor de FUN_00359280(FUN_00359190()); llama a FUN_001CCFF0(a0, a1), lo
// multiplica por el f0 que deja y, si la entrada a1 (40 bytes, tabla en +4) tiene objeto, FUN_00313A80 con f12 =
// volumen; lo guarda en la entrada +28.
Task stream_set_volume_scaled_001CE930(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint32_t object = static_cast<std::uint32_t>(self);
    const std::uint64_t index = g.arg(1);
    std::uint32_t volume = c.f[12];
    g.cycles(9);
    co_await g.invoke(0x00359190u, 0x001CE954u);
    g.cycles(2);
    c.r[a0].d[0] = c.r[v0].d[0];
    co_await g.invoke(0x00359280u, 0x001CE95Cu);
    volume = fp::ee::mul(c.fcr31, volume, c.f[0]);
    g.cycles(4);
    co_await g.invoke(0x001CCFF0u, 0x001CE96Cu, self, index);
    const std::uint32_t idx = static_cast<std::uint32_t>(index);
    li(c, v1, g.read32(object + 4u));
    li(c, a0, idx << 2);
    li(c, a0, c.r[a0].w[0] + idx);
    li(c, a0, c.r[a0].w[0] << 3);
    const std::uint32_t entry = c.r[v1].w[0] + c.r[a0].w[0];
    li(c, a0, g.read32(entry));
    volume = fp::ee::mul(c.fcr31, volume, c.f[0]);
    g.cycles(8);
    if (c.r[a0].d[0] != 0ull) {
        g.cycles(2);
        c.f[12] = volume;
        co_await g.invoke(0x00313A80u, 0x001CE994u);
    }
    g.write32(entry + 28u, volume);
    g.cycles(7);
    co_return c.r[v0].d[0];
}

// FUN_001CE8B0: como FUN_001CE930 pero con el factor de FUN_00359220 y otro factor fijo 0.98f (queda en f0 y a1),
// sin llamar a FUN_001CCFF0.
Task stream_player_set_volume_001CE8B0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t object = static_cast<std::uint32_t>(g.arg(0));
    const std::uint32_t idx = static_cast<std::uint32_t>(g.arg(1));
    std::uint32_t volume = c.f[12];
    g.cycles(9);
    co_await g.invoke(0x00359190u, 0x001CE8D4u);
    g.cycles(2);
    c.r[a0].d[0] = c.r[v0].d[0];
    co_await g.invoke(0x00359220u, 0x001CE8DCu);
    li(c, v1, g.read32(object + 4u));
    li(c, a0, idx << 2);
    li(c, a0, c.r[a0].w[0] + idx);
    li(c, a1, 0x3F7AE148u);
    const std::uint32_t partial = fp::ee::mul(c.fcr31, volume, c.f[0]);
    li(c, a0, c.r[a0].w[0] << 3);
    const std::uint32_t entry = c.r[v1].w[0] + c.r[a0].w[0];
    c.f[0] = 0x3F7AE148u;
    li(c, a0, g.read32(entry));
    volume = fp::ee::mul(c.fcr31, partial, c.f[0]);
    g.cycles(12);
    if (c.r[a0].d[0] != 0ull) {
        g.cycles(2);
        c.f[12] = volume;
        co_await g.invoke(0x00313A80u, 0x001CE914u);
    }
    g.write32(entry + 28u, volume);
    g.cycles(7);
    co_return c.r[v0].d[0];
}

// FUN_001CF5B0: con el canal *a0 llama a FUN_00313C70, borra el byte +16 y, si f12 es positivo, pone 1000 * f12 en
// +20 y +24 y llama a FUN_00313A80; si no, pone 0 en ambos. Siempre termina con FUN_00313D00. Deja f12 en 0.
Task stream_fade_001CF5B0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t object = static_cast<std::uint32_t>(g.arg(0));
    const std::uint32_t seconds = c.f[12];
    li(c, a0, g.read32(object));
    g.cycles(8);
    co_await g.invoke(0x00313C70u, 0x001CF5D0u);
    c.f[12] = 0u;
    fpu_compare(c, fp::key(seconds) <= fp::key(c.f[12]));
    g.write8(object + 16u, 0u);
    g.cycles(5);
    if (!(c.fcr31 & kFpuCondition)) {
        li(c, v0, 0x447A0000u);
        c.f[0] = fp::ee::mul(c.fcr31, c.r[v0].w[0], seconds);
        g.write32(object + 24u, c.f[0]);
        g.write32(object + 20u, c.f[0]);
        g.cycles(8);
        li(c, a0, g.read32(object));
        co_await g.invoke(0x00313A80u, 0x001CF61Cu);
        g.cycles(2);
        co_await g.loop(0x001CF5ECu);
    } else {
        g.write32(object + 24u, c.f[12]);
        g.write32(object + 20u, c.f[12]);
        g.cycles(2);
    }
    g.cycles(2);
    li(c, a0, g.read32(object));
    co_await g.invoke(0x00313D00u, 0x001CF5F4u);
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_0021F580: volumen = 62 + 62 * (*a2 / +140 de a0), recortado a 0..127; llama a FUN_001CC8C0 con a2 = 127 y
// a3 = volumen (a0 y a1 como llegaron).
Task sound_bank_play_at_0021F580(Guest &g) {
    Cpu &c = *g.c;
    li(c, v0, 0x427C0000u);
    const std::uint32_t value = g.read32(c.r[a2].w[0]);
    std::uint32_t scale = g.read32(c.r[a0].w[0] + 140u);
    std::uint32_t volume = c.r[v0].w[0];
    c.f[0] = 0u;
    c.facc = fp::ee::add(c.fcr31, c.f[0], volume);
    scale = fp::ee::div(c.fcr31, value, scale);
    volume = fp::ee::madd(c.fcr31, c.facc, volume, scale);
    fpu_compare(c, fp::key(volume) < fp::key(c.f[0]));
    g.cycles(15);
    if (c.fcr31 & kFpuCondition) {
        volume = c.f[0];
        g.cycles(1);
    }
    li(c, v0, 0x42FE0000u);
    c.f[0] = c.r[v0].w[0];
    fpu_compare(c, fp::key(volume) <= fp::key(c.f[0]));
    g.cycles(6);
    if ((c.fcr31 & kFpuCondition) == 0) {
        volume = c.f[0];
        g.cycles(1);
    }
    c.f[0] = fp::cvt_w_s(volume);
    li(c, a3, c.f[0]);
    g.cycles(4);
    li(c, a2, 127u);
    co_await g.invoke(0x001CC8C0u, 0x0021F5ECu);
    g.cycles(3);
    co_return c.r[v0].d[0];
}

// FUN_001CF330: devuelve 1 si el canal *a0 existe y FUN_00313B20 da distinto de cero, o si FUN_002CC2A8 sobre su
// primer miembro da un estado distinto de 0 y de 5; si no, 0.
Task stream_busy_001CF330(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t object = static_cast<std::uint32_t>(g.arg(0));
    std::uint64_t result = 0ull;
    li(c, a0, g.read32(object));
    g.cycles(8);
    if (c.r[a0].d[0] != 0ull) {
        g.cycles(2);
        co_await g.invoke(0x00313B20u, 0x001CF358u);
        g.cycles(2);
        if (c.r[v0].d[0] != 0ull) {
            g.cycles(2);
            result = 1ull;
        } else {
            li(c, v0, g.read32(object));
            g.cycles(3);
            li(c, a0, g.read32(c.r[v0].w[0]));
            co_await g.invoke(0x002CC2A8u, 0x001CF374u);
            g.cycles(2);
            if (c.r[v0].d[0] != 0ull) {
                li(c, v1, 5u);
                g.cycles(3);
                if (c.r[v0].d[0] != c.r[v1].d[0]) {
                    result = 1ull;
                    g.cycles(1);
                }
            }
        }
    }
    c.r[v0].d[0] = result;
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_0021FAA0: llama a FUN_001CCE80 (a0, a1 como llegaron), guarda la cantidad a1 en la media palabra +132 y borra
// +134; reserva cantidad * 16 bytes (mas cabecera) con operator_new_array_00100480, los construye con
// construct_array_001022A0 (constructor 0x0021F8D0, tamano 16) y los guarda en +136; luego registra a0 + 72 con
// FUN_00137920 y FUN_001373A0.
Task alloc_voices_21faa0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t object = static_cast<std::uint32_t>(g.arg(0));
    const std::uint64_t count_in = g.arg(1);
    g.cycles(9);
    co_await g.invoke(0x001CCE80u, 0x0021FAC4u);
    g.write16(object + 132u, static_cast<std::uint16_t>(count_in));
    g.write16(object + 134u, 0u);
    const std::uint64_t count = g.read16(object + 132u);
    li(c, v0, static_cast<std::uint32_t>(count) << 4);
    g.cycles(7);
    co_await g.invoke(0x00100480u, 0x0021FAE0u, c.r[v0].w[0] + 16u);
    std::uint64_t array = c.r[v0].d[0];
    g.cycles(2);
    if (array != 0ull) {
        c.r[t0].d[0] = count;
        c.r[a2].d[0] = 0ull;
        g.cycles(8);
        co_await g.invoke(0x001022A0u, 0x0021FB08u, array, 0x0021F8D0u, std::uint64_t{0}, 16u);
        array = c.r[v0].d[0];
        g.cycles(1);
    }
    g.cycles(2);
    g.write32(object + 136u, static_cast<std::uint32_t>(array));
    co_await g.invoke(0x00137920u, 0x0021FB14u);
    li(c, a1, object + 72u);
    g.cycles(3);
    c.r[a0].d[0] = c.r[v0].d[0];
    co_await g.invoke(0x001373A0u, 0x0021FB20u);
    g.cycles(7);
    co_return c.r[v0].d[0];
}

// FUN_0021F830 (copia): FUN_001CC4C0(a0, a1) y copia el numero de voces de +132 de a1 a +132 de a0 (pone +134 en
// cero); reserva count * 16 + 16 bytes con operator_new_array_00100480 y, si hay memoria, construye las voces con
// FUN_001022A0(arreglo, 0x0021F8D0, 0, 16, count). Guarda el arreglo en +136 y registra a0 + 72 en la lista que
// devuelve FUN_00137920 con FUN_001373A0.
Task copy_voices_21f830(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t object = static_cast<std::uint32_t>(g.arg(0));
    const std::uint32_t source = static_cast<std::uint32_t>(g.arg(1));
    g.cycles(9);
    co_await g.invoke(0x001CC4C0u, 0x0021F854u);
    g.write16(object + 132u, static_cast<std::uint16_t>(g.read16(source + 132u)));
    g.write16(object + 134u, 0u);
    const std::uint64_t count = g.read16(object + 132u);
    li(c, v0, static_cast<std::uint32_t>(count) << 4);
    g.cycles(8);
    co_await g.invoke(0x00100480u, 0x0021F874u, c.r[v0].w[0] + 16u);
    std::uint64_t array = c.r[v0].d[0];
    g.cycles(2);
    if (array != 0ull) {
        c.r[t0].d[0] = count;
        g.cycles(8);
        co_await g.invoke(0x001022A0u, 0x0021F89Cu, array, 0x0021F8D0u, std::uint64_t{0}, 16u);
        array = c.r[v0].d[0];
        g.cycles(1);
    }
    g.cycles(2);
    g.write32(object + 136u, static_cast<std::uint32_t>(array));
    co_await g.invoke(0x00137920u, 0x0021F8A8u);
    li(c, a1, object + 72u);
    g.cycles(3);
    c.r[a0].d[0] = c.r[v0].d[0];
    co_await g.invoke(0x001373A0u, 0x0021F8B4u);
    g.cycles(7);
    co_return c.r[v0].d[0];
}

// FUN_001CF190: si el flujo de *a0 existe consulta su estado con FUN_002CC2A8(**a0), llama a FUN_00313A00(*a0) y a
// FUN_00154760 con el miembro +32 de a0; devuelve 1 si el estado era 1, 2 o 6 y 0 en otro caso (o sin flujo).
Task stream_state_ready_1cf190(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t object = static_cast<std::uint32_t>(g.arg(0));
    li(c, v0, g.read32(object));
    g.cycles(7);
    if (c.r[v0].d[0] != 0ull) {
        g.cycles(2);
        co_await g.invoke(0x002CC2A8u, 0x001CF1B4u, g.read32(c.r[v0].w[0]));
        const std::uint64_t state = c.r[v0].d[0];
        g.cycles(3);
        co_await g.invoke(0x00313A00u, 0x001CF1C0u, g.read32(object));
        g.cycles(2);
        co_await g.invoke(0x00154760u, 0x001CF1C8u, g.read32(object + 32u));
        c.r[v0].d[0] = 1ull;
        g.cycles(3);
        if (state != 1ull) {
            c.r[v0].d[0] = 2ull;
            g.cycles(3);
            if (state != 2ull) {
                c.r[v0].d[0] = 6ull;
                g.cycles(3);
                if (state != 6ull) {
                    c.r[v0].d[0] = 0ull;
                    g.cycles(6);
                    co_return c.r[v0].d[0];
                }
            }
        }
        g.cycles(2);
        c.r[v0].d[0] = 1ull;
        g.cycles(5);
        co_return c.r[v0].d[0];
    }
    c.r[v0].d[0] = 0ull;
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_001CEC40 (destructor): si a0 no es nulo pone la tabla 0x004BF958 en +36, libera los objetos +4 (metodo +8 de
// su tabla +8) y +0 (metodo +8 de su tabla +20) con a1 = 1, libera el bloque +12 con FUN_00100380, borra +0 a +12
// y, si la media palabra a1 es positiva, libera a0 con operator_delete_00100400. Devuelve a0.
Task voice_set_destruct_1cec40(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint64_t flags = g.arg(1);
    const std::uint32_t object = static_cast<std::uint32_t>(self);
    g.cycles(7);
    if (self != 0ull) {
        li(c, v0, 0x004BF958u);
        g.write32(object + 36u, 0x004BF958u);
        li(c, a0, g.read32(object + 4u));
        g.cycles(6);
        if (c.r[a0].d[0] != 0ull) {
            const std::uint32_t method = g.read32(g.read32(c.r[a0].w[0] + 8u) + 8u);
            g.cycles(4);
            co_await g.invoke(method, 0x001CEC84u, c.r[a0].d[0], 1u);
        }
        g.write32(object + 4u, 0u);
        li(c, a0, g.read32(object));
        g.cycles(4);
        if (c.r[a0].d[0] != 0ull) {
            const std::uint32_t method = g.read32(g.read32(c.r[a0].w[0] + 20u) + 8u);
            g.cycles(4);
            co_await g.invoke(method, 0x001CECA4u, c.r[a0].d[0], 1u);
        }
        g.write32(object, 0u);
        g.cycles(3);
        co_await g.invoke(0x00100380u, 0x001CECB0u, g.read32(object + 12u));
        g.write32(object + 12u, 0u);
        c.r[v0].d[0] = static_cast<std::uint64_t>(static_cast<std::int64_t>(static_cast<std::int16_t>(flags)));
        g.cycles(5);
        g.write32(object + 8u, 0u);
        if (c.r[v0].sd[0] > 0) {
            g.cycles(2);
            co_await g.invoke(0x00100400u, 0x001CECCCu, self);
        }
    }
    c.r[v0].d[0] = self;
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_001CCDE0: si el byte +65 de a0 es cero libera el objeto +12 (metodo +8 de su tabla +16, a1 = 1) y el bloque
// +8 (FUN_00100380), y suelta los recursos +4 (FUN_002B9798) y +0 (FUN_002B9960) que no sean -1. Siempre borra el
// byte +65 y deja +0 y +4 en -1.
Task voice_release_1ccde0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t object = static_cast<std::uint32_t>(g.arg(0));
    c.r[v1].d[0] = g.read8(object + 65u);
    g.cycles(6);
    if (c.r[v1].d[0] == 0ull) {
        li(c, a0, g.read32(object + 12u));
        g.cycles(3);
        if (c.r[a0].d[0] != 0ull) {
            const std::uint32_t method = g.read32(g.read32(c.r[a0].w[0] + 16u) + 8u);
            g.cycles(4);
            co_await g.invoke(method, 0x001CCE14u, c.r[a0].d[0], 1u);
        }
        g.write32(object + 12u, 0u);
        g.cycles(3);
        co_await g.invoke(0x00100380u, 0x001CCE20u, g.read32(object + 8u));
        g.write32(object + 8u, 0u);
        li(c, v1, 0xFFFFFFFFu);
        li(c, a0, g.read32(object + 4u));
        g.cycles(5);
        if (c.r[a0].w[0] != 0xFFFFFFFFu) {
            g.cycles(2);
            co_await g.invoke(0x002B9798u, 0x001CCE68u, c.r[a0].d[0] & 65535ull);
            g.cycles(2);
            li(c, a0, g.read32(object));
            co_await g.loop(0x001CCE38u);
        } else {
            li(c, a0, g.read32(object));
            g.cycles(1);
        }
        li(c, v1, 0xFFFFFFFFu);
        g.cycles(3);
        if (c.r[a0].w[0] != 0xFFFFFFFFu) {
            g.cycles(2);
            co_await g.invoke(0x002B9960u, 0x001CCE4Cu, c.r[a0].d[0] & 65535ull);
        }
    }
    g.write8(object + 65u, 0u);
    li(c, v1, 0xFFFFFFFFu);
    g.write32(object + 4u, 0xFFFFFFFFu);
    g.cycles(5);
    g.write32(object, 0xFFFFFFFFu);
    g.cycles(4);
    co_return c.r[v0].d[0];
}

// FUN_001CE9B0: con un indice a1 no negativo toma el valor de FUN_00359220(FUN_00359190(a0)) (f0) y lo aplica a la
// entrada a1 (40 bytes) de la tabla +4: si tiene canal lo pasa a FUN_00313A80, lo guarda en +28, llama a
// FUN_00313C70(canal, 0), borra el byte +16 y +20/+24 y termina con FUN_00313D00(canal).
Task voice_apply_level_1ce9b0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t object = static_cast<std::uint32_t>(g.arg(0));
    const std::uint64_t index = g.arg(1);
    g.cycles(9);
    if (static_cast<std::int64_t>(index) < 0) {
        g.cycles(8);
        co_return c.r[v0].d[0];
    }
    g.cycles(2);
    co_await g.invoke(0x00359190u, 0x001CE9E4u);
    g.cycles(2);
    co_await g.invoke(0x00359220u, 0x001CE9ECu, c.r[v0].d[0]);
    const std::uint32_t idx = static_cast<std::uint32_t>(index);
    li(c, v1, (idx << 2) + idx);
    const std::uint32_t offset = c.r[v1].w[0] << 3;
    li(c, v0, g.read32(object + 4u));
    std::uint32_t entry = c.r[v0].w[0] + offset;
    li(c, a0, g.read32(entry));
    g.cycles(8);
    const std::uint32_t level = c.f[0];
    if (c.r[a0].d[0] != 0ull) {
        g.cycles(2);
        c.f[12] = c.f[0];
        co_await g.invoke(0x00313A80u, 0x001CEA14u);
    }
    g.write32(entry + 28u, level);
    li(c, v0, g.read32(object + 4u));
    entry = c.r[v0].w[0] + offset;
    g.cycles(6);
    co_await g.invoke(0x00313C70u, 0x001CEA2Cu, g.read32(entry), 0u);
    g.write8(entry + 16u, 0u);
    g.write32(entry + 24u, 0u);
    g.write32(entry + 20u, 0u);
    g.cycles(5);
    co_await g.invoke(0x00313D00u, 0x001CEA40u, g.read32(entry));
    g.cycles(2);
    co_await g.loop(0x001CE9D4u);
    g.cycles(8);
    co_return c.r[v0].d[0];
}

// FUN_0021F350 (destructor): si a0 no es nulo pone las tablas 0x004C34B0 (+68, +128, +92, +108), libera el bloque
// +136 (su cabecera esta 16 bytes antes) con FUN_00100380, borra +136 y las medias palabras +132/+134, destruye el
// miembro +72 (FUN_00136940 y task_destruct_00136DC0(+72, 0)), llama a FUN_001CCEB0(a0, 0) y, si la media palabra
// a1 es positiva, libera a0 con operator_delete_00100400. Devuelve a0.
Task stream_destruct_21f350(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint64_t flags = g.arg(1);
    const std::uint32_t object = static_cast<std::uint32_t>(self);
    g.cycles(7);
    if (self != 0ull) {
        g.write32(object + 68u, 0x004C34B0u);
        g.write32(object + 128u, 0x004C34C4u);
        g.write32(object + 92u, 0x004C34CCu);
        g.write32(object + 108u, 0x004C34D8u);
        li(c, v1, 0x004C34CCu);
        li(c, v0, g.read32(object + 136u));
        g.cycles(15);
        if (c.r[v0].d[0] != 0ull) {
            g.cycles(2);
            co_await g.invoke(0x00100380u, 0x0021F3B0u, c.r[v0].w[0] - 16u);
        }
        g.write32(object + 136u, 0u);
        g.write16(object + 132u, 0u);
        g.cycles(5);
        g.write16(object + 134u, 0u);
        co_await g.invoke(0x00136940u, 0x0021F3C4u, object + 72u);
        g.cycles(3);
        co_await g.invoke(0x00136DC0u, 0x0021F3D0u, object + 72u, 0u);
        g.cycles(3);
        co_await g.invoke(0x001CCEB0u, 0x0021F3DCu, self, 0u);
        c.r[v0].d[0] = static_cast<std::uint64_t>(static_cast<std::int64_t>(static_cast<std::int16_t>(flags)));
        g.cycles(4);
        if (c.r[v0].sd[0] > 0) {
            g.cycles(2);
            co_await g.invoke(0x00100400u, 0x0021F3F4u, self);
        }
    }
    c.r[v0].d[0] = self;
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_001CE6E0: aplica el valor f12 a las cuatro entradas de 40 bytes de la tabla +4 con FUN_001CEE00.
Task voice_apply_all_1ce6e0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t object = static_cast<std::uint32_t>(g.arg(0));
    const std::uint32_t level = c.f[12];
    g.cycles(8);
    for (std::uint32_t i = 0u; i < 4u; ++i) {
        li(c, v0, g.read32(object + 4u));
        li(c, v1, i * 40u);
        c.f[12] = level;
        g.cycles(7);
        co_await g.invoke(0x001CEE00u, 0x001CE71Cu, c.r[v0].w[0] + c.r[v1].w[0]);
        c.r[v1].d[0] = i + 1u < 4u ? 1ull : 0ull;
        g.cycles(4);
        if (i + 1u < 4u) co_await g.loop(0x001CE700u);
    }
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_001CC850: abre el recurso (ld32(a0) << 16) + (a1 & 0xFFFF) con FUN_002B9A78(.., a1 >> 16); si da cero
// reintenta FUN_002B7BC0(&resultado) mientras devuelva negativo. Devuelve 1 si el resultado final es 1.
Task voice_open_check_1cc850(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t frame = c.r[sp].w[0];
    const std::uint64_t key = g.arg(1);
    c.r[v1].d[0] = key & 65535ull;
    li(c, v0, static_cast<std::uint32_t>(key) >> 16);
    li(c, a0, g.read32(c.r[a0].w[0]));
    c.r[a1].d[0] = c.r[v0].d[0] & 65535ull;
    li(c, v0, c.r[a0].w[0] << 16);
    g.cycles(9);
    li(c, a0, c.r[v0].w[0] + c.r[v1].w[0]);
    co_await g.invoke(0x002B9A78u, 0x001CC874u);
    g.cycles(2);
    g.write32(frame + 28u, c.r[v0].w[0]);
    if (c.r[v0].d[0] == 0ull) {
        for (;;) {
            g.cycles(2);
            co_await g.invoke(0x002B7BC0u, 0x001CC894u, frame + 28u);
            g.cycles(5);
            if (c.r[v0].sd[0] >= 0) break;
            co_await g.loop(0x001CC88Cu);
        }
        g.cycles(2);
        li(c, v0, g.read32(frame + 28u));
        co_await g.loop(0x001CC880u);
    } else {
        li(c, v0, g.read32(frame + 28u));
        g.cycles(1);
    }
    c.r[v0].d[0] ^= 1ull;
    g.cycles(3);
    c.r[v0].d[0] = c.r[v0].d[0] < 1ull ? 1ull : 0ull;
    g.cycles(3);
    co_return c.r[v0].d[0];
}

// FUN_0021F7B0: llama a FUN_001CC6B0(a0) y, si hay tabla +136, reinicia sus ld16(+132) entradas de 16 bytes
// (+0 = +4 = -1, +8 = 0, byte +12 = 0).
Task stream_reset_slots_21f7b0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t object = static_cast<std::uint32_t>(g.arg(0));
    g.cycles(5);
    co_await g.invoke(0x001CC6B0u, 0x0021F7C4u);
    li(c, v1, g.read32(object + 136u));
    g.cycles(3);
    if (c.r[v1].d[0] != 0ull) {
        c.r[v1].d[0] = g.read16(object + 132u);
        const bool any = 0 < c.r[v1].sd[0];
        g.cycles(4);
        c.r[a3].d[0] = 0ull;
        if (any) {
            li(c, a0, 0xFFFFFFFFu);
            g.cycles(1);
            for (;;) {
                li(c, a1, g.read32(object + 136u));
                c.r[v1].d[0] = c.r[a3].d[0] & 65535ull;
                li(c, a2, c.r[v1].w[0] << 4);
                li(c, v1, c.r[a3].w[0] + 1u);
                c.r[a3].d[0] = c.r[v1].d[0] & 65535ull;
                li(c, v1, c.r[a1].w[0] + c.r[a2].w[0]);
                g.write32(c.r[v1].w[0], 0xFFFFFFFFu);
                g.write32(c.r[v1].w[0] + 4u, 0xFFFFFFFFu);
                g.write32(c.r[v1].w[0] + 8u, 0u);
                g.write8(c.r[v1].w[0] + 12u, 0u);
                c.r[v1].d[0] = g.read16(object + 132u);
                c.r[v1].d[0] = c.r[a3].sd[0] < c.r[v1].sd[0] ? 1ull : 0ull;
                g.cycles(14);
                if (c.r[v1].d[0] == 0ull) break;
                co_await g.loop(0x0021F7E4u);
            }
            g.cycles(1);
        }
    }
    g.cycles(4);
    co_return c.r[v0].d[0];
}

// FUN_001CC6B0: suelta el recurso +0 con FUN_002BA0D8 si no es -1, borra las ld16(+26) palabras de +32 en adelante
// y borra el byte +64.
Task voice_slots_clear_1cc6b0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t object = static_cast<std::uint32_t>(g.arg(0));
    li(c, v1, 0xFFFFFFFFu);
    li(c, a0, g.read32(object));
    g.cycles(8);
    if (c.r[a0].d[0] != c.r[v1].d[0]) {
        g.cycles(2);
        co_await g.invoke(0x002BA0D8u, 0x001CC710u, c.r[a0].d[0] & 65535ull);
        g.cycles(2);
        c.r[v1].d[0] = g.read16(object + 26u);
        co_await g.loop(0x001CC6D4u);
    } else {
        c.r[v1].d[0] = g.read16(object + 26u);
        g.cycles(1);
    }
    const bool any = 0 < c.r[v1].sd[0];
    g.cycles(3);
    c.r[a1].d[0] = 0ull;
    if (any) {
        c.r[a0].d[0] = object;
        g.cycles(1);
        for (;;) {
            g.write32(c.r[a0].w[0] + 32u, 0u);
            li(c, a1, c.r[a1].w[0] + 1u);
            c.r[v1].d[0] = g.read16(object + 26u);
            li(c, a0, c.r[a0].w[0] + 4u);
            c.r[v1].d[0] = c.r[a1].sd[0] < c.r[v1].sd[0] ? 1ull : 0ull;
            g.cycles(7);
            if (c.r[v1].d[0] == 0ull) break;
            co_await g.loop(0x001CC6E4u);
        }
        g.cycles(2);
        g.write8(object + 64u, 0u);
    } else {
        g.write8(object + 64u, 0u);
        g.cycles(1);
    }
    g.cycles(4);
    co_return c.r[v0].d[0];
}

// FUN_001CECF0: constructor; pone la tabla 0x527370, crea el arreglo de 4 voces de 40 bytes (FUN_001022A0 con el
// constructor 0x1CEDB0 y el destructor 0x1CEC40), le da a cada voz un bufer de 0x4B224 bytes en +12, volumen 1.0
// en +28 y 0 en +32, y termina con FUN_00314BC0(tabla).
Task voice_set_construct_1cecf0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t object = static_cast<std::uint32_t>(g.arg(0));
    li(c, v0, 0x00527370u);
    g.write32(object, c.r[v0].w[0]);
    g.cycles(12);
    li(c, a0, 176u);
    co_await g.invoke(0x00100480u, 0x001CED20u);
    g.cycles(2);
    std::uint64_t array = c.r[v0].d[0];
    if (array != 0ull) {
        li(c, a1, 0x001CEDB0u);
        li(c, a2, 0x001CEC40u);
        c.r[a0].d[0] = array;
        li(c, a3, 40u);
        g.cycles(8);
        li(c, t0, 4u);
        co_await g.invoke(0x001022A0u, 0x001CED48u);
        array = c.r[v0].d[0];
        g.cycles(1);
    }
    g.write32(object + 4u, static_cast<std::uint32_t>(array));
    std::uint64_t index = 0ull;
    std::uint64_t offset = 0ull;
    g.cycles(3);
    for (;;) {
        li(c, v1, g.read32(object + 4u));
        li(c, v0, 0x00040000u);
        c.r[a0].d[0] = c.r[v0].d[0] | 45604ull;
        g.cycles(5);
        const std::uint32_t voice = c.r[v1].w[0] + static_cast<std::uint32_t>(offset);
        co_await g.invoke(0x00100480u, 0x001CED6Cu);
        g.write32(voice + 12u, c.r[v0].w[0]);
        index = word(static_cast<std::uint32_t>(index) + 1u);
        li(c, v0, 0x3F800000u);
        offset = word(static_cast<std::uint32_t>(offset) + 40u);
        g.write32(voice + 28u, c.r[v0].w[0]);
        c.r[v0].d[0] = static_cast<std::int64_t>(index) < 4ll ? 1ull : 0ull;
        g.cycles(8);
        g.write32(voice + 32u, 0u);
        if (c.r[v0].d[0] == 0ull) break;
        co_await g.loop(0x001CED58u);
    }
    g.cycles(2);
    li(c, a0, g.read32(object));
    co_await g.invoke(0x00314BC0u, 0x001CED94u);
    g.cycles(7);
    co_return c.r[v0].d[0];
}

// FUN_001CF0F0: si el manejador +0 no es nulo consulta FUN_00313B00; con a1 distinto de 0 llama a FUN_00313C20 cuando
// la consulta da 0, y con a1 = 0 llama a FUN_00313D00 cuando la consulta da distinto de 0.
Task voice_handle_toggle_1cf0f0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t object = static_cast<std::uint32_t>(g.arg(0));
    li(c, a0, g.read32(object));
    g.cycles(7);
    if (c.r[a0].d[0] != 0ull) {
        g.cycles(2);
        if (c.r[a1].d[0] != 0ull) {
            g.cycles(4);
            co_await g.invoke(0x00313B00u, 0x001CF124u);
            g.cycles(2);
            c.r[v1].d[0] = c.r[v0].d[0] & 255ull;
            g.cycles(3);
            if (c.r[v1].d[0] != 0ull) {
                g.cycles(4);
                co_return c.r[v0].d[0];
            }
            g.cycles(2);
            li(c, a0, g.read32(object));
            co_await g.invoke(0x00313C20u, 0x001CF144u);
            g.cycles(5);
            co_return c.r[v0].d[0];
        }
        g.cycles(4);
        co_await g.invoke(0x00313B00u, 0x001CF15Cu);
        g.cycles(2);
        c.r[v1].d[0] = c.r[v0].d[0] & 255ull;
        g.cycles(3);
        if (c.r[v1].d[0] != 0ull) {
            g.cycles(2);
            li(c, a0, g.read32(object));
            co_await g.invoke(0x00313D00u, 0x001CF17Cu);
        }
    }
    g.cycles(4);
    co_return c.r[v0].d[0];
}

// FUN_001CCC70 (sound_load_ssd_modules_001CCC70): carga los modulos 0x468610 y 0x468630 con FUN_001175B8 (si alguno
// falla el resultado es 0), arma en la pila el bloque de inicio (0x20000, 10, 16, 0x1CCD70, 0x1CCD50, 0, 0x468650)
// para FUN_002B7780, llama a FUN_002B92E8(1) y FUN_002B9408(0, 0, 0, 0). Devuelve 1 o 0.
Task sound_load_ssd_modules_001CCC70(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t frame = c.r[sp].w[0];
    li(c, a0, 0x00468610u);
    c.r[a1].d[0] = 0ull;
    c.r[a2].d[0] = 0ull;
    g.cycles(9);
    std::uint64_t result = 1ull;
    co_await g.invoke(0x001175B8u, 0x001CCC94u);
    g.cycles(2);
    if (c.r[v0].sd[0] < 0) {
        g.cycles(2);
        result = 0ull;
        co_await g.loop(0x001CCC9Cu);
    }
    c.r[a1].d[0] = 0ull;
    li(c, a0, 0x00468630u);
    g.cycles(5);
    c.r[a2].d[0] = 0ull;
    co_await g.invoke(0x001175B8u, 0x001CCCB0u);
    g.cycles(2);
    if (c.r[v0].sd[0] < 0) {
        g.cycles(2);
        result = 0ull;
        co_await g.loop(0x001CCCB8u);
    }
    li(c, a0, frame + 32u);
    g.write32(frame + 32u, 0x00020000u);
    g.write32(frame + 52u, 0u);
    g.write32(frame + 36u, 10u);
    g.write32(frame + 40u, 16u);
    g.write32(frame + 44u, 0x001CCD70u);
    g.write32(frame + 48u, 0x001CCD50u);
    li(c, v0, 0x00468650u);
    g.cycles(18);
    g.write32(frame + 56u, c.r[v0].w[0]);
    co_await g.invoke(0x002B7780u, 0x001CCD00u);
    g.cycles(2);
    li(c, a0, 1u);
    co_await g.invoke(0x002B92E8u, 0x001CCD08u);
    c.r[a0].d[0] = 0ull;
    c.r[a1].d[0] = 0ull;
    c.r[a2].d[0] = 0ull;
    g.cycles(5);
    c.r[a3].d[0] = 0ull;
    co_await g.invoke(0x002B9408u, 0x001CCD1Cu);
    g.cycles(2);
    c.r[v0].d[0] = result;
    g.cycles(4);
    co_return c.r[v0].d[0];
}

// FUN_001CF640 (stream_voice_start_001CF640): prepara el flujo de voz de la estructura a0 con la peticion a1:
// FUN_00154760(a1); crea un objeto de 24 bytes (FUN_00313FF0 con 2) en +0 y lo arranca dos veces con FUN_00313F40;
// crea uno de 20 bytes (FUN_00321F80 con +12, 0x4B1E4, 64, 0) en +8 y lo enlaza con FUN_00313EA0; guarda a1 en +32,
// borra +20, pone en +4 el resultado de FUN_00154A30(a1) y llama a FUN_00313DB0, FUN_00313D00 y FUN_00313C20.
Task stream_voice_start_001CF640(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t voice = c.r[a0].w[0];
    const std::uint64_t request = c.r[a1].d[0];
    g.cycles(9);
    c.r[a0].d[0] = request;
    co_await g.invoke(0x00154760u, 0x001CF664u);
    g.cycles(2);
    li(c, a0, 24u);
    co_await g.invoke(0x00100590u, 0x001CF66Cu);
    g.cycles(2);
    std::uint64_t created = c.r[v0].d[0];
    if (created != 0ull) {
        c.r[a0].d[0] = created;
        g.cycles(3);
        li(c, a1, 2u);
        co_await g.invoke(0x00313FF0u, 0x001CF680u);
    }
    g.write32(voice, static_cast<std::uint32_t>(created));
    g.cycles(3);
    li(c, a0, g.read32(voice));
    co_await g.invoke(0x00313F40u, 0x001CF68Cu);
    g.cycles(2);
    li(c, a0, g.read32(voice));
    co_await g.invoke(0x00313F40u, 0x001CF694u);
    g.cycles(2);
    li(c, a0, 20u);
    co_await g.invoke(0x00100590u, 0x001CF69Cu);
    g.cycles(2);
    created = c.r[v0].d[0];
    if (created != 0ull) {
        li(c, a1, g.read32(voice + 12u));
        li(c, v0, 0x00040000u);
        c.r[a0].d[0] = created;
        li(c, a3, 64u);
        li(c, a2, 0x0004B1E4u);
        g.cycles(7);
        c.r[t0].d[0] = 0ull;
        co_await g.invoke(0x00321F80u, 0x001CF6C0u);
    }
    g.write32(voice + 8u, static_cast<std::uint32_t>(created));
    li(c, a1, g.read32(voice + 8u));
    g.cycles(4);
    li(c, a0, g.read32(voice));
    co_await g.invoke(0x00313EA0u, 0x001CF6D0u);
    g.write32(voice + 32u, static_cast<std::uint32_t>(request));
    c.r[a0].d[0] = request;
    g.cycles(4);
    g.write32(voice + 20u, 0u);
    co_await g.invoke(0x00154A30u, 0x001CF6E0u);
    g.write32(voice + 4u, c.r[v0].w[0]);
    li(c, a1, g.read32(voice + 4u));
    g.cycles(4);
    li(c, a0, g.read32(voice));
    co_await g.invoke(0x00313DB0u, 0x001CF6F0u);
    g.cycles(2);
    li(c, a0, g.read32(voice));
    co_await g.invoke(0x00313D00u, 0x001CF6F8u);
    g.cycles(2);
    li(c, a0, g.read32(voice));
    co_await g.invoke(0x00313C20u, 0x001CF700u);
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_001CCB90: crea un objeto de 36 bytes (FUN_00154D40 y tabla 0x4BA650, +20..+28 y las medias palabras +32 y
// +34 en 0) y lo guarda en +12 de a0; le pasa a1 con el metodo +12 de su tabla, reserva con FUN_00100270 el tamano
// que devuelve su metodo +32 y lo guarda en +8, llama a su metodo +20 (+8, 0, 0), pone la media palabra +20 en 1 y
// guarda a2 en +16.
Task stream_object_setup_1ccb90(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t owner = c.r[a0].w[0];
    const std::uint64_t source = c.r[a1].d[0];
    const std::uint32_t extra = c.r[a2].w[0];
    li(c, a0, 36u);
    g.cycles(11);
    co_await g.invoke(0x00100590u, 0x001CCBBCu);
    g.cycles(2);
    const std::uint32_t created = c.r[v0].w[0];
    if (c.r[v0].d[0] != 0ull) {
        g.cycles(2);
        c.r[a0].d[0] = c.r[v0].d[0];
        co_await g.invoke(0x00154D40u, 0x001CCC30u);
        li(c, v0, 0x004BA650u);
        g.write32(created + 16u, 0x004BA650u);
        g.write32(created + 20u, 0u);
        g.write32(created + 24u, 0u);
        g.write32(created + 28u, 0u);
        g.write16(created + 32u, 0u);
        g.cycles(9);
        g.write16(created + 34u, 0u);
        co_await g.loop(0x001CCBC4u);
    }
    g.write32(owner + 12u, created);
    li(c, a0, g.read32(owner + 12u));
    std::uint32_t method = g.read32(g.read32(c.r[a0].w[0] + 16u) + 12u);
    g.cycles(6);
    c.r[a1].d[0] = source;
    co_await g.invoke(method, 0x001CCBDCu);
    li(c, a0, g.read32(owner + 12u));
    method = g.read32(g.read32(c.r[a0].w[0] + 16u) + 32u);
    g.cycles(5);
    co_await g.invoke(method, 0x001CCBF0u);
    g.cycles(2);
    c.r[a0].d[0] = c.r[v0].d[0];
    co_await g.invoke(0x00100270u, 0x001CCBF8u);
    g.write32(owner + 8u, c.r[v0].w[0]);
    c.r[a2].d[0] = 0ull;
    li(c, a0, g.read32(owner + 12u));
    li(c, a1, g.read32(owner + 8u));
    method = g.read32(g.read32(c.r[a0].w[0] + 16u) + 20u);
    g.cycles(8);
    c.r[a3].d[0] = 0ull;
    co_await g.invoke(method, 0x001CCC18u);
    li(c, v0, 1u);
    g.write16(owner + 20u, 1u);
    g.cycles(4);
    g.write32(owner + 16u, extra);
    g.cycles(7);
    co_return c.r[v0].d[0];
}

// FUN_001CC8C0 (sound_bank_play_001CC8C0): si a1 no es 0 y el banco a0 esta abierto (+0 distinto de -1), llama a
// FUN_001CC520 con la voz (+22 + +24) y avanza el indice circular +24 (modulo +26) hasta una voz libre segun la
// mascara del byte +64. Devuelve a1 | (voz << 16), o 0.
Task sound_bank_play_001CC8C0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t bank = c.r[a0].w[0];
    c.r[t1].d[0] = c.r[a1].d[0];
    c.r[t0].d[0] = c.r[a3].d[0];
    g.cycles(8);
    if (c.r[t1].d[0] != 0ull) {
        li(c, v1, g.read32(bank));
        c.r[v0].d[0] = 0xFFFFFFFFFFFFFFFFull;
        g.cycles(4);
        if (c.r[v1].d[0] != c.r[v0].d[0]) {
            c.r[v1].d[0] = g.read16(bank + 22u);
            c.r[a3].d[0] = c.r[a2].d[0];
            c.r[v0].d[0] = g.read16(bank + 24u);
            c.r[a2].d[0] = c.r[t1].d[0];
            li(c, a1, c.r[v1].w[0] + c.r[v0].w[0]);
            li(c, v0, c.r[a1].w[0] << 16);
            g.cycles(8);
            const std::uint64_t result = c.r[t1].d[0] | c.r[v0].d[0];
            co_await g.invoke(0x001CC520u, 0x001CC910u);
            c.r[a1].d[0] = 0ull;
            li(c, v1, 1u);
            g.cycles(2);
            for (;;) {
                c.r[a0].d[0] = g.read16(bank + 24u);
                c.r[v0].d[0] = g.read16(bank + 26u);
                li(c, a0, c.r[a0].w[0] + 1u);
                mmi::div(c, 0, c.r[a0].w[0], c.r[v0].w[0]);
                c.r[v0].d[0] = c.hi.d[0];
                li(c, a1, c.r[a1].w[0] + 1u);
                g.write16(bank + 24u, static_cast<std::uint16_t>(c.r[v0].w[0]));
                c.r[v0].d[0] = g.read16(bank + 26u);
                const bool done = c.r[v0].sd[0] < c.r[a1].sd[0];
                g.cycles(11);
                if (!done) {
                    c.r[v0].d[0] = g.read16(bank + 24u);
                    c.r[a0].d[0] = g.read8(bank + 64u);
                    li(c, v0, c.r[v1].w[0] << (c.r[v0].w[0] & 31u));
                    c.r[v0].d[0] = c.r[a0].d[0] & c.r[v0].d[0];
                    g.cycles(6);
                    if (c.r[v0].d[0] != 0ull) {
                        co_await g.loop(0x001CC918u);
                        continue;
                    }
                    g.cycles(1);
                }
                break;
            }
            g.cycles(2);
            c.r[v0].d[0] = result;
            g.cycles(5);
            co_return c.r[v0].d[0];
        }
    }
    c.r[v0].d[0] = 0ull;
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_00274290: busca self en la cache ADX 0x005277E8 (FUN_00320EF0); si ya esta devuelve lo encontrado. Si no,
// arma en el marco +64 el nombre con FUN_00324110(0x0046F160), lo procesa con FUN_00314A40 y FUN_003240B0(-1),
// llama a FUN_00315100 (a0 = palabra gp-28672 + 112 o 0, f12 = 59.94), crea un nodo de 20 bytes (FUN_00322DF0,
// tablas 0x004BD750 y 0x004CC5B0, +8 = self, +12 = 64, byte +16 = 0), lo agrega con FUN_00320F80 y borra self+4.
Task adx_cache_open_00274290(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint32_t object = static_cast<std::uint32_t>(self);
    const std::uint32_t frame = c.r[sp].w[0];
    li(c, a0, 0x005277E8u);
    c.r[a1].d[0] = self;
    g.cycles(10);
    co_await g.invoke(0x00320EF0u, 0x002742B8u);
    g.cycles(2);
    if (c.r[v0].d[0] != 0ull) {
        g.cycles(7);
        co_return c.r[v0].d[0];
    }
    li(c, a1, 0x0046F160u);
    li(c, a0, frame + 64u);
    g.cycles(4);
    co_await g.invoke(0x00324110u, 0x002742D8u);
    g.cycles(2);
    li(c, a0, frame + 64u);
    co_await g.invoke(0x00314A40u, 0x002742E0u);
    li(c, a0, frame + 64u);
    g.cycles(3);
    c.r[a1].d[0] = 0xFFFFFFFFFFFFFFFFull;
    co_await g.invoke(0x003240B0u, 0x002742ECu);
    li(c, a0, g.read32(c.r[gp].w[0] - 28672u));
    g.cycles(3);
    if (c.r[a0].d[0] != 0ull) {
        li(c, a0, c.r[a0].w[0] + 112u);
        g.cycles(1);
    }
    c.r[v0].d[0] = word(0x426FC28Fu);
    c.f[12] = c.r[v0].w[0];
    g.cycles(5);
    co_await g.invoke(0x00315100u, 0x00274310u);
    const std::uint64_t cache = word(0x005277E8u);
    li(c, a0, 20u);
    g.cycles(4);
    co_await g.invoke(0x00100590u, 0x00274320u);
    g.cycles(2);
    const std::uint64_t node = c.r[v0].d[0];
    if (node != 0ull) {
        const std::uint32_t box = static_cast<std::uint32_t>(node);
        g.cycles(2);
        c.r[a0].d[0] = node;
        co_await g.invoke(0x00322DF0u, 0x00274330u);
        li(c, v0, 0x004BD750u);
        li(c, v1, 0x004CC5B0u);
        g.write32(box, c.r[v0].w[0]);
        g.write32(box + 4u, 0u);
        li(c, v0, 64u);
        g.write32(box, c.r[v1].w[0]);
        g.write32(box + 8u, object);
        g.write32(box + 12u, c.r[v0].w[0]);
        g.write8(box + 16u, 0u);
        g.cycles(11);
    }
    c.r[a0].d[0] = cache;
    g.cycles(3);
    c.r[a1].d[0] = node;
    co_await g.invoke(0x00320F80u, 0x00274368u);
    g.cycles(2);
    g.write32(object + 4u, 0u);
    co_await g.loop(0x002742C0u);
    g.cycles(7);
    co_return c.r[v0].d[0];
}

// FUN_001CCEB0: destructor del banco de sonido: tabla 0x004BF930 en +68 y resta uno al contador de 16 bits en
// gp-32000. Si el byte +65 es cero libera +12 (metodo +8 de la tabla +16, a1 = 1) y +8 (FUN_00100380) y cierra
// los canales +4 (FUN_002B9798) y +0 (FUN_002B9960) cuando no son -1. Deja +65 = 0 y +0/+4 = -1 y libera self si
// la media palabra a1 es positiva. Devuelve self.
Task sound_bank_destruct_001CCEB0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint64_t flags = g.arg(1);
    const std::uint32_t object = static_cast<std::uint32_t>(self);
    g.cycles(7);
    if (self != 0ull) {
        const std::uint32_t counter = c.r[gp].w[0] - 32000u;
        li(c, v0, 0x004BF930u);
        g.write32(object + 68u, c.r[v0].w[0]);
        li(c, v0, static_cast<std::uint32_t>(g.read16(counter)) - 1u);
        g.write16(counter, static_cast<std::uint16_t>(c.r[v0].w[0]));
        c.r[v0].d[0] = g.read8(object + 65u);
        g.cycles(9);
        if (c.r[v0].d[0] == 0ull) {
            li(c, a0, g.read32(object + 12u));
            g.cycles(3);
            if (c.r[a0].d[0] != 0ull) {
                const std::uint32_t method = g.read32(g.read32(c.r[a0].w[0] + 16u) + 8u);
                g.cycles(4);
                li(c, a1, 1u);
                co_await g.invoke(method, 0x001CCF0Cu);
            }
            g.write32(object + 12u, 0u);
            g.cycles(3);
            li(c, a0, g.read32(object + 8u));
            co_await g.invoke(0x00100380u, 0x001CCF18u);
            g.write32(object + 8u, 0u);
            c.r[v0].d[0] = 0xFFFFFFFFFFFFFFFFull;
            li(c, v1, g.read32(object + 4u));
            g.cycles(5);
            if (c.r[v1].d[0] != c.r[v0].d[0]) {
                g.cycles(2);
                c.r[a0].d[0] = c.r[v1].d[0] & 0xFFFFull;
                co_await g.invoke(0x002B9798u, 0x001CCF78u);
                g.cycles(2);
                li(c, v1, g.read32(object));
                co_await g.loop(0x001CCF30u);
            } else {
                li(c, v1, g.read32(object));
                g.cycles(1);
            }
            c.r[v0].d[0] = 0xFFFFFFFFFFFFFFFFull;
            g.cycles(3);
            if (c.r[v1].d[0] != c.r[v0].d[0]) {
                g.cycles(2);
                c.r[a0].d[0] = c.r[v1].d[0] & 0xFFFFull;
                co_await g.invoke(0x002B9960u, 0x001CCF44u);
            }
        }
        c.r[v0].d[0] = static_cast<std::uint64_t>(static_cast<std::int64_t>(static_cast<std::int16_t>(flags)));
        g.write8(object + 65u, 0u);
        c.r[v1].d[0] = 0xFFFFFFFFFFFFFFFFull;
        g.write32(object + 4u, 0xFFFFFFFFu);
        g.cycles(7);
        g.write32(object, 0xFFFFFFFFu);
        if (c.r[v0].sd[0] > 0) {
            g.cycles(2);
            c.r[a0].d[0] = self;
            co_await g.invoke(0x00100400u, 0x001CCF68u);
        }
    }
    c.r[v0].d[0] = self;
    g.cycles(7);
    co_return c.r[v0].d[0];
}

// FUN_001CC520: si a2 no es cero, sincroniza el contador de cuadro +28 con la media palabra global gp-31996
// (reinicia +30), y mientras +30 sea menor que +26 lo incrementa, escala el volumen a3 con el factor de
// FUN_003592E0(FUN_00359190()), fuerza t0 = 63 si el modo de FUN_00359190 es 1, detiene la voz de la ranura +24
// (FUN_002B9CD0) si existe y lanza a2 + (palabra +0 << 16) con FUN_002B9B50(a1, volumen, t0); guarda la voz en la
// ranura y devuelve 1. Si no, devuelve 0.
Task voice_play_1cc520(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = g.arg(0);
    const std::uint64_t sound = g.arg(1);
    std::uint64_t data = g.arg(2);
    std::uint64_t volume = g.arg(3);
    std::uint64_t pan = c.r[t0].d[0];
    const std::uint32_t object = static_cast<std::uint32_t>(self);
    g.cycles(13);
    if (data != 0ull) {
        c.r[v1].d[0] = g.read16(c.r[gp].w[0] - 31996u);
        c.r[v0].d[0] = g.read16(object + 28u);
        g.cycles(4);
        if (c.r[v0].d[0] != c.r[v1].d[0]) {
            g.write16(object + 28u, static_cast<std::uint16_t>(c.r[v1].w[0]));
            g.cycles(3);
            g.write16(object + 30u, 0u);
            co_await g.loop(0x001CC564u);
        }
        c.r[v1].d[0] = g.read16(object + 30u);
        li(c, v0, c.r[v1].w[0] + 1u);
        g.write16(object + 30u, static_cast<std::uint16_t>(c.r[v0].w[0]));
        c.r[v0].d[0] = g.read16(object + 26u);
        g.cycles(7);
        if (c.r[v1].sd[0] < c.r[v0].sd[0]) {
            g.cycles(2);
            co_await g.invoke(0x00359190u, 0x001CC588u);
            g.cycles(2);
            c.r[a0].d[0] = c.r[v0].d[0];
            co_await g.invoke(0x003592E0u, 0x001CC590u);
            const std::uint32_t scale = fp::cvt_s_w(static_cast<std::uint32_t>(volume));
            c.f[0] = fp::ee::mul(c.fcr31, scale, c.f[0]);
            c.f[0] = fp::cvt_w_s(c.f[0]);
            volume = word(c.f[0]);
            g.cycles(8);
            co_await g.invoke(0x00359190u, 0x001CC5B0u);
            li(c, v1, g.read32(c.r[v0].w[0] + 8u));
            li(c, v0, 1u);
            g.cycles(4);
            if (c.r[v1].d[0] == c.r[v0].d[0]) {
                pan = 63ull;
                g.cycles(1);
            }
            c.r[v0].d[0] = g.read16(object + 24u);
            li(c, v1, g.read32(object));
            li(c, v0, (c.r[v0].w[0] << 2) + object);
            li(c, v1, c.r[v1].w[0] << 16);
            li(c, a0, g.read32(c.r[v0].w[0] + 32u));
            g.cycles(8);
            data = word(c.r[v1].w[0] + static_cast<std::uint32_t>(data));
            if (c.r[a0].d[0] != 0ull) {
                c.r[a1].d[0] = sound;
                g.cycles(3);
                c.r[a2].d[0] = 0ull;
                co_await g.invoke(0x002B9CD0u, 0x001CC5F0u);
            }
            c.r[a1].d[0] = sound;
            c.r[a2].d[0] = volume;
            c.r[a3].d[0] = pan;
            g.cycles(5);
            c.r[a0].d[0] = data;
            co_await g.invoke(0x002B9B50u, 0x001CC604u);
            c.r[v1].d[0] = g.read16(object + 24u);
            li(c, v0, 1u);
            li(c, v1, (c.r[v1].w[0] << 2) + object);
            g.cycles(6);
            g.write32(c.r[v1].w[0] + 32u, static_cast<std::uint32_t>(data));
            g.cycles(8);
            co_return c.r[v0].d[0];
        }
    }
    c.r[v0].d[0] = 0ull;
    g.cycles(9);
    co_return c.r[v0].d[0];
}

// FUN_001CFA30: si el bit (media palabra gp-31988) esta en +40, busca en la lista +32 (cuenta en +4) la entrada cuyo
// primer campo coincide y llama a FUN_00159270(e + 32, e + 4, self + 36, 1); devuelve en f0 1.0 - f0 si la encontro
// y 1.0 si no.
Task fade_out_level_1cfa30(Guest &g) {
    Cpu &c = *g.c;
    li(c, v0, 1u);
    c.r[v1].d[0] = g.read16(c.r[gp].w[0] - 31988u);
    c.r[a1].d[0] = g.read16(c.r[a0].w[0] + 40u);
    li(c, v0, c.r[v0].w[0] << (c.r[v1].w[0] & 31u));
    c.r[v0].d[0] = c.r[a1].d[0] & c.r[v0].d[0];
    g.cycles(9);
    bool found = false;
    const bool has_bit = c.r[v0].d[0] != 0ull;
    c.r[a3].d[0] = g.read16(c.r[gp].w[0] - 31988u);
    if (has_bit) {
        li(c, v0, g.read32(c.r[a0].w[0] + 32u));
        li(c, a2, g.read32(c.r[v0].w[0] + 4u));
        const bool any = 0ll < c.r[a2].sd[0];
        g.cycles(5);
        c.r[t0].d[0] = 0ull;
        if (any) {
            c.r[a1].d[0] = c.r[a3].d[0] & 65535ull;
            c.r[a3].d[0] = c.r[a0].d[0];
            g.cycles(2);
            bool again;
            do {
                li(c, v1, g.read32(c.r[a3].w[0]));
                li(c, v0, g.read32(c.r[v1].w[0]));
                g.cycles(4);
                if (c.r[v0].d[0] == c.r[a1].d[0]) {
                    li(c, a2, c.r[a0].w[0] + 36u);
                    li(c, a1, c.r[v1].w[0] + 4u);
                    li(c, a0, c.r[v1].w[0] + 32u);
                    g.cycles(5);
                    li(c, a3, 1u);
                    co_await g.invoke(0x00159270u, 0x001CFA94u);
                    g.cycles(2);
                    c.r[v0].d[0] = 1ull;
                    found = true;
                    break;
                }
                li(c, t0, c.r[t0].w[0] + 1u);
                c.r[v0].d[0] = c.r[t0].sd[0] < c.r[a2].sd[0] ? 1ull : 0ull;
                g.cycles(4);
                again = c.r[v0].d[0] != 0ull;
                li(c, a3, c.r[a3].w[0] + 4u);
                if (again) {
                    co_await g.loop(0x001CFA70u);
                }
            } while (again);
            if (!found) {
                g.cycles(1);
            }
        }
    }
    if (!found) {
        c.r[v0].d[0] = 0ull;
        g.cycles(1);
    }
    g.cycles(2);
    li(c, v0, 0x3F800000u);
    if (found) {
        const std::uint32_t one = c.r[v0].w[0];
        g.cycles(4);
        c.f[0] = fp::ee::sub(c.fcr31, one, c.f[0]);
    } else {
        c.f[0] = c.r[v0].w[0];
        g.cycles(2);
    }
    g.cycles(3);
    co_return c.r[v0].d[0];
}

// FUN_001CFAE0: igual busqueda con el bit de gp-31992 y FUN_00159270(e + 32, e + 4, self + 36, 0); si la encontro
// devuelve 1 cuando f0 es 0.0 y 0 si no; si no la encontro devuelve 1.
Task fade_done_1cfae0(Guest &g) {
    Cpu &c = *g.c;
    li(c, v0, 1u);
    c.r[v1].d[0] = g.read16(c.r[gp].w[0] - 31992u);
    c.r[a1].d[0] = g.read16(c.r[a0].w[0] + 40u);
    li(c, v0, c.r[v0].w[0] << (c.r[v1].w[0] & 31u));
    c.r[v0].d[0] = c.r[a1].d[0] & c.r[v0].d[0];
    g.cycles(9);
    bool found = false;
    const bool has_bit = c.r[v0].d[0] != 0ull;
    c.r[a3].d[0] = g.read16(c.r[gp].w[0] - 31992u);
    if (has_bit) {
        li(c, v0, g.read32(c.r[a0].w[0] + 32u));
        li(c, a2, g.read32(c.r[v0].w[0] + 4u));
        const bool any = 0ll < c.r[a2].sd[0];
        g.cycles(5);
        c.r[t0].d[0] = 0ull;
        if (any) {
            c.r[a1].d[0] = c.r[a3].d[0] & 65535ull;
            c.r[a3].d[0] = c.r[a0].d[0];
            g.cycles(2);
            bool again;
            do {
                li(c, v1, g.read32(c.r[a3].w[0]));
                li(c, v0, g.read32(c.r[v1].w[0]));
                g.cycles(4);
                if (c.r[v0].d[0] == c.r[a1].d[0]) {
                    li(c, a2, c.r[a0].w[0] + 36u);
                    li(c, a1, c.r[v1].w[0] + 4u);
                    li(c, a0, c.r[v1].w[0] + 32u);
                    g.cycles(5);
                    c.r[a3].d[0] = 0ull;
                    co_await g.invoke(0x00159270u, 0x001CFB44u);
                    g.cycles(2);
                    c.r[v0].d[0] = 1ull;
                    found = true;
                    break;
                }
                li(c, t0, c.r[t0].w[0] + 1u);
                c.r[v0].d[0] = c.r[t0].sd[0] < c.r[a2].sd[0] ? 1ull : 0ull;
                g.cycles(4);
                again = c.r[v0].d[0] != 0ull;
                li(c, a3, c.r[a3].w[0] + 4u);
                if (again) {
                    co_await g.loop(0x001CFB20u);
                }
            } while (again);
            if (!found) {
                g.cycles(1);
            }
        }
    }
    if (!found) {
        c.r[v0].d[0] = 0ull;
        g.cycles(1);
    }
    g.cycles(2);
    if (found) {
        const std::uint32_t zero = 0u;
        fpu_compare(c, fp::key(zero) == fp::key(c.f[0]));
        g.cycles(5);
        li(c, v0, 1u);
        if (!(c.fcr31 & kFpuCondition)) {
            g.cycles(3);
            co_return c.r[v0].d[0];
        }
        c.r[v0].d[0] = 0ull;
        g.cycles(5);
        co_return c.r[v0].d[0];
    }
    li(c, v0, 1u);
    g.cycles(4);
    co_return c.r[v0].d[0];
}

// FUN_0021F8F0: recorre las ranuras de 16 bytes en +136 (cuenta media palabra en +132); para cada ranura ocupada
// (primer campo distinto de -1) baja el contador +8 si no es cero; si la marca +12 esta puesta la limpia, si no
// llama a FUN_001CC730(self, ranura[+4], 1) y deja la ranura libre (-1, -1, 0, 0).
Task update_slots_21f8f0(Guest &g) {
    Cpu &c = *g.c;
    std::uint64_t self = c.r[a0].d[0];
    std::uint64_t index = 0ull;
    std::uint32_t offset = 0u;
    c.r[v1].d[0] = g.read16(c.r[a0].w[0] + 132u);
    const bool any = 0ll < c.r[v1].sd[0];
    g.cycles(10);
    if (any) {
        bool again;
        do {
            li(c, v1, g.read32(static_cast<std::uint32_t>(self) + 136u));
            c.r[a0].d[0] = index & 65535ull;
            offset = c.r[a0].w[0] << 4;
            li(c, a0, c.r[v1].w[0] + offset);
            li(c, v1, g.read32(c.r[a0].w[0]));
            c.r[v1].d[0] = ~c.r[v1].d[0];
            c.r[v1].d[0] = c.r[v1].d[0] < 1ull ? 1ull : 0ull;
            g.cycles(9);
            if (c.r[v1].d[0] == 0ull) {
                li(c, v1, g.read32(c.r[a0].w[0] + 8u));
                g.cycles(3);
                if (c.r[v1].d[0] != 0ull) {
                    li(c, v1, c.r[v1].w[0] - 1u);
                    g.cycles(3);
                    g.write32(c.r[a0].w[0] + 8u, c.r[v1].w[0]);
                    co_await g.loop(0x0021F948u);
                }
                li(c, v1, g.read32(static_cast<std::uint32_t>(self) + 136u));
                li(c, a1, c.r[v1].w[0] + offset);
                c.r[v1].d[0] = g.read8(c.r[a1].w[0] + 12u);
                g.cycles(5);
                const bool clear_only = c.r[v1].d[0] != 0ull;
                li(c, a0, c.r[a1].w[0] + 12u);
                if (clear_only) {
                    g.cycles(2);
                    g.write8(c.r[a0].w[0], 0u);
                } else {
                    li(c, a1, g.read32(c.r[a1].w[0] + 4u));
                    c.r[a0].d[0] = self;
                    g.cycles(4);
                    li(c, a2, 1u);
                    co_await g.invoke(0x001CC730u, 0x0021F988u);
                    li(c, a0, g.read32(static_cast<std::uint32_t>(self) + 136u));
                    li(c, v1, 0u - 1u);
                    li(c, a0, c.r[a0].w[0] + offset);
                    g.write32(c.r[a0].w[0], c.r[v1].w[0]);
                    g.write32(c.r[a0].w[0] + 4u, c.r[v1].w[0]);
                    g.write32(c.r[a0].w[0] + 8u, 0u);
                    g.write8(c.r[a0].w[0] + 12u, 0u);
                    g.cycles(8);
                }
            }
            li(c, v1, static_cast<std::uint32_t>(index) + 1u);
            index = c.r[v1].d[0] & 65535ull;
            c.r[v1].d[0] = g.read16(static_cast<std::uint32_t>(self) + 132u);
            c.r[v1].d[0] = static_cast<std::int64_t>(index) < c.r[v1].sd[0] ? 1ull : 0ull;
            g.cycles(6);
            again = c.r[v1].d[0] != 0ull;
            if (again) {
                co_await g.loop(0x0021F918u);
            }
        } while (again);
    }
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_001CF790: si el bit del canal actual (gp - 31992) esta en la mascara +40, busca en la lista de +32 la entrada
// de ese canal y llama a FUN_00159270 con ella; el resultado y f0 (cero o no) eligen el argumento del metodo +28 de
// la tabla (+256)->+16 de a1; luego arma en la pila + 48 el valor del metodo +68 de la tabla +276 de a1, lo pasa a
// FUN_001CF8C0 con gp - 31984 y llama al metodo +64 de la misma tabla.
Task apply_channel_1cf790(Guest &g) {
    Cpu &c = *g.c;
    li(c, v0, 1u);
    const std::uint64_t self = c.r[a0].d[0];
    const std::uint32_t base = static_cast<std::uint32_t>(self);
    c.r[v1].d[0] = g.read16(c.r[gp].w[0] - 31992u);
    c.r[a0].d[0] = g.read16(base + 40u);
    c.r[a2].d[0] = g.read16(c.r[gp].w[0] - 31992u);
    li(c, v0, c.r[v0].w[0] << (c.r[v1].w[0] & 31u));
    c.r[v0].d[0] = c.r[a0].d[0] & c.r[v0].d[0];
    g.cycles(13);
    const std::uint64_t owner = c.r[a1].d[0];
    bool found = false;
    if (c.r[v0].d[0] != 0ull) {
        li(c, v0, g.read32(base + 32u));
        li(c, a1, g.read32(c.r[v0].w[0] + 4u));
        const bool positive = 0ll < c.r[a1].sd[0];
        g.cycles(5);
        c.r[a3].d[0] = 0ull;
        if (positive) {
            c.r[a0].d[0] = c.r[a2].d[0] & 65535ull;
            c.r[a2].d[0] = self;
            g.cycles(2);
            bool again;
            do {
                li(c, v1, g.read32(c.r[a2].w[0]));
                li(c, v0, g.read32(c.r[v1].w[0]));
                g.cycles(4);
                if (c.r[v0].d[0] == c.r[a0].d[0]) {
                    li(c, a0, c.r[v1].w[0] + 32u);
                    li(c, a1, c.r[v1].w[0] + 4u);
                    li(c, a2, base + 36u);
                    g.cycles(5);
                    c.r[a3].d[0] = 0ull;
                    co_await g.invoke(0x00159270u, 0x001CF804u);
                    g.cycles(2);
                    c.r[v0].d[0] = 1ull;
                    found = true;
                    break;
                }
                li(c, a3, c.r[a3].w[0] + 1u);
                c.r[v0].d[0] = c.r[a3].sd[0] < c.r[a1].sd[0] ? 1ull : 0ull;
                g.cycles(4);
                again = c.r[v0].d[0] != 0ull;
                li(c, a2, c.r[a2].w[0] + 4u);
                if (again) {
                    co_await g.loop(0x001CF7E0u);
                }
            } while (again);
            if (!found) {
                g.cycles(1);
            }
        }
    }
    if (!found) {
        c.r[v0].d[0] = 0ull;
        g.cycles(1);
    }
    g.cycles(2);
    bool loaded = false;
    if (c.r[v0].d[0] != 0ull) {
        const std::uint32_t fp1 = 0u;
        fpu_compare(c, fp::key(fp1) == fp::key(c.f[0]));
        g.cycles(5);
        const bool not_zero = !(c.fcr31 & kFpuCondition);
        li(c, v0, 1u);
        if (!not_zero) {
            c.r[v0].d[0] = 0ull;
            g.cycles(3);
            li(c, a0, g.read32(static_cast<std::uint32_t>(owner) + 256u));
            loaded = true;
        }
    } else {
        li(c, v0, 1u);
        g.cycles(1);
    }
    if (!loaded) {
        li(c, a0, g.read32(static_cast<std::uint32_t>(owner) + 256u));
        g.cycles(1);
    }
    c.r[v0].d[0] = 0ull < c.r[v0].d[0] ? 1ull : 0ull;
    std::uint32_t method = g.read32(c.r[a0].w[0] + 16u);
    method = g.read32(method + 28u);
    g.cycles(5);
    c.r[a1].d[0] = c.r[v0].d[0] ^ 1ull;
    co_await g.invoke(method, 0x001CF868u);
    method = g.read32(static_cast<std::uint32_t>(owner) + 276u);
    li(c, a0, c.r[sp].w[0] + 48u);
    method = g.read32(method + 68u);
    g.cycles(5);
    c.r[a1].d[0] = owner;
    co_await g.invoke(method, 0x001CF87Cu);
    c.r[a0].d[0] = self;
    li(c, a1, c.r[sp].w[0] + 48u);
    g.cycles(4);
    li(c, a2, c.r[gp].w[0] - 31984u);
    co_await g.invoke(0x001CF8C0u, 0x001CF88Cu);
    method = g.read32(static_cast<std::uint32_t>(owner) + 276u);
    c.r[a0].d[0] = owner;
    method = g.read32(method + 64u);
    g.cycles(5);
    li(c, a1, c.r[sp].w[0] + 48u);
    co_await g.invoke(method, 0x001CF8A0u);
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_001CE750: recorre las cuatro entradas de 40 bytes de la lista +4; una entrada sin +4 pero con +0 o con +4
// cuenta como libre; una sin ninguno de los dos se suelta con FUN_00154760(+32). Para cada entrada ocupada con
// objeto +0 pregunta a FUN_00313B20 y, si no termino, a FUN_002CC2A8 (estado distinto de 0 y de 5 = sigue activo);
// devuelve 0 en cuanto una entrada sigue activa y 1 si ninguna lo esta o la lista no existe.
Task entries_idle_1ce750(Guest &g) {
    Cpu &c = *g.c;
    li(c, v0, g.read32(c.r[a0].w[0] + 4u));
    g.cycles(9);
    const std::uint32_t base = c.r[a0].w[0];
    if (c.r[v0].d[0] == 0ull) {
        g.cycles(2);
        li(c, v0, 1u);
        g.cycles(7);
        co_return c.r[v0].d[0];
    }
    std::uint64_t index = 0ull;
    g.cycles(1);
    for (;;) {
        li(c, v0, g.read32(base + 4u));
        li(c, v1, static_cast<std::uint32_t>(index) << 2);
        li(c, v1, c.r[v1].w[0] + static_cast<std::uint32_t>(index));
        li(c, v1, c.r[v1].w[0] << 3);
        const std::uint32_t entry = c.r[v0].w[0] + c.r[v1].w[0];
        li(c, v0, g.read32(entry + 4u));
        g.cycles(8);
        bool cleared = true;
        if (c.r[v0].d[0] == 0ull) {
            li(c, v0, g.read32(entry));
            g.cycles(3);
            if (c.r[v0].d[0] != 0ull) {
                co_await g.loop(0x001CE798u);
            } else {
                g.cycles(2);
                li(c, a0, g.read32(entry + 32u));
                co_await g.invoke(0x00154760u, 0x001CE804u);
                g.cycles(2);
                c.r[v0].d[0] = 1ull;
                co_await g.loop(0x001CE7A0u);
                cleared = false;
            }
        }
        if (cleared) {
            c.r[v0].d[0] = 0ull;
            g.cycles(2);
        }
        g.cycles(2);
        c.r[v1].d[0] = c.r[v0].d[0] & 255ull;
        if (c.r[v0].d[0] != 0ull) {
            li(c, a0, g.read32(entry));
            g.cycles(3);
            std::uint64_t active = 0ull;
            bool finished = false;
            if (c.r[a0].d[0] != 0ull) {
                g.cycles(2);
                co_await g.invoke(0x00313B20u, 0x001CE7BCu);
                g.cycles(2);
                if (c.r[v0].d[0] != 0ull) {
                    g.cycles(2);
                    active = 1ull;
                    c.r[v0].d[0] = 0ull < active ? 1ull : 0ull;
                    c.r[v0].d[0] = c.r[v0].d[0] ^ 1ull;
                    g.cycles(4);
                    c.r[v1].d[0] = c.r[v0].d[0] & 255ull;
                    co_await g.loop(0x001CE7D0u);
                    finished = true;
                } else {
                    li(c, v0, g.read32(entry));
                    g.cycles(3);
                    li(c, a0, g.read32(c.r[v0].w[0]));
                    co_await g.invoke(0x002CC2A8u, 0x001CE81Cu);
                    g.cycles(2);
                    if (c.r[v0].d[0] != 0ull) {
                        li(c, v1, 5u);
                        g.cycles(3);
                        if (c.r[v0].d[0] != c.r[v1].d[0]) {
                            active = 1ull;
                            g.cycles(2);
                        }
                    }
                }
            }
            if (!finished) {
                c.r[v0].d[0] = 0ull < active ? 1ull : 0ull;
                c.r[v0].d[0] = c.r[v0].d[0] ^ 1ull;
                g.cycles(4);
                c.r[v1].d[0] = c.r[v0].d[0] & 255ull;
                co_await g.loop(0x001CE7D0u);
            }
        }
        g.cycles(2);
        if (c.r[v1].d[0] == 0ull) {
            c.r[v0].d[0] = 0ull;
            g.cycles(8);
            co_return c.r[v0].d[0];
        }
        index = word(static_cast<std::uint32_t>(index) + 1u);
        c.r[v0].d[0] = static_cast<std::int64_t>(index) < 4ll ? 1ull : 0ull;
        g.cycles(4);
        if (c.r[v0].d[0] == 0ull) {
            break;
        }
        co_await g.loop(0x001CE778u);
    }
    g.cycles(2);
    li(c, v0, 1u);
    g.cycles(7);
    co_return c.r[v0].d[0];
}

// FUN_001CF210: si la voz del objeto +0 sigue activa (FUN_00313B20 o estado de FUN_002CC2A8 distinto de 0 y de 5)
// devuelve 0; si no y hay recurso en +32 lo suelta con FUN_00154760, vuelve a mirar la voz y la detiene con
// FUN_00313B90 si sigue activa, limpia +8, +20 y +32, pone 1.0f en +28 y devuelve 1.
Task stream_voice_release_if_finished_001CF210(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t self = c.r[a0].d[0];
    const std::uint32_t base = static_cast<std::uint32_t>(self);
    li(c, a0, g.read32(base));
    g.cycles(8);
    std::uint64_t active = 0ull;
    if (c.r[a0].d[0] != 0ull) {
        g.cycles(2);
        co_await g.invoke(0x00313B20u, 0x001CF238u);
        g.cycles(2);
        if (c.r[v0].d[0] != 0ull) {
            g.cycles(2);
            active = 1ull;
        } else {
            li(c, v0, g.read32(base));
            g.cycles(3);
            li(c, a0, g.read32(c.r[v0].w[0]));
            co_await g.invoke(0x002CC2A8u, 0x001CF254u);
            g.cycles(2);
            if (c.r[v0].d[0] != 0ull) {
                li(c, v1, 5u);
                g.cycles(3);
                if (c.r[v0].d[0] != c.r[v1].d[0]) {
                    active = 1ull;
                    g.cycles(1);
                }
            }
        }
    }
    g.cycles(2);
    if (active != 0ull) {
        g.cycles(2);
        c.r[v0].d[0] = 0ull;
        g.cycles(5);
        co_return c.r[v0].d[0];
    }
    li(c, a0, g.read32(base + 32u));
    g.cycles(3);
    if (c.r[a0].d[0] != 0ull) {
        g.cycles(2);
        co_await g.invoke(0x00154760u, 0x001CF298u);
        li(c, a0, g.read32(base));
        g.cycles(3);
        active = 0ull;
        if (c.r[a0].d[0] != 0ull) {
            g.cycles(2);
            co_await g.invoke(0x00313B20u, 0x001CF2ACu);
            g.cycles(2);
            if (c.r[v0].d[0] != 0ull) {
                g.cycles(2);
                active = 1ull;
            } else {
                li(c, v0, g.read32(base));
                g.cycles(3);
                li(c, a0, g.read32(c.r[v0].w[0]));
                co_await g.invoke(0x002CC2A8u, 0x001CF2C8u);
                g.cycles(2);
                if (c.r[v0].d[0] != 0ull) {
                    li(c, v1, 5u);
                    g.cycles(3);
                    if (c.r[v0].d[0] != c.r[v1].d[0]) {
                        active = 1ull;
                        g.cycles(1);
                    }
                }
            }
        }
        g.cycles(2);
        if (active != 0ull) {
            g.cycles(2);
            li(c, a0, g.read32(base));
            co_await g.invoke(0x00313B90u, 0x001CF308u);
            g.cycles(2);
            g.write32(base + 8u, 0u);
            co_await g.loop(0x001CF2ECu);
        } else {
            g.write32(base + 8u, 0u);
            g.cycles(1);
        }
        li(c, v0, 0x3F800000u);
        g.write32(base + 20u, 0u);
        g.write32(base + 32u, 0u);
        g.cycles(5);
        g.write32(base + 28u, c.r[v0].w[0]);
        co_await g.loop(0x001CF280u);
    }
    g.cycles(2);
    li(c, v0, 1u);
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_001CC730: si el id en +0 no es -1: con a1 distinto de cero busca entre las entradas de +32 (cantidad en +26)
// la que vale (id << 16) + (a1 & 0xFFFF); al encontrarla llama a FUN_002B9CD0 con a1 = (a1 >> 16) & 0x7FFF, limpia
// su bit en el byte +64 y la pone a cero. Con a1 cero llama a FUN_002BA0D8 (id & 0xFFFF, a2) y luego pone a cero
// todas las entradas y el byte +64.
Task stop_entry_1cc730(Guest &g) {
    Cpu &c = *g.c;
    li(c, v1, 0u - 1u);
    const std::uint64_t self = c.r[a0].d[0];
    const std::uint32_t base = static_cast<std::uint32_t>(self);
    li(c, a0, g.read32(base));
    g.cycles(9);
    if (c.r[a0].d[0] != c.r[v1].d[0]) {
        g.cycles(2);
        if (c.r[a1].d[0] != 0ull) {
            c.r[a3].d[0] = g.read16(base + 26u);
            li(c, a0, c.r[a0].w[0] << 16);
            c.r[v1].d[0] = c.r[a1].d[0] & 65535ull;
            std::uint64_t index = 0ull;
            const bool any = 0ll < c.r[a3].sd[0];
            g.cycles(7);
            li(c, a0, c.r[a0].w[0] + c.r[v1].w[0]);
            if (!any) {
                g.cycles(5);
                co_return c.r[v0].d[0];
            }
            c.r[t0].d[0] = self;
            g.cycles(1);
            bool again;
            do {
                li(c, v1, g.read32(c.r[t0].w[0] + 32u));
                g.cycles(3);
                if (c.r[v1].d[0] == c.r[a0].d[0]) {
                    li(c, v0, c.r[a1].w[0] >> 16);
                    g.cycles(3);
                    c.r[a1].d[0] = c.r[v0].d[0] & 32767ull;
                    co_await g.invoke(0x002B9CD0u, 0x001CC794u);
                    c.r[a0].d[0] = g.read8(base + 64u);
                    li(c, v1, 1u);
                    li(c, a1, c.r[v1].w[0] << (static_cast<std::uint32_t>(index) & 31u));
                    c.r[a1].d[0] = ~c.r[a1].d[0];
                    li(c, v1, static_cast<std::uint32_t>(index) << 2);
                    c.r[a1].d[0] = c.r[a1].d[0] & 255ull;
                    li(c, v1, c.r[v1].w[0] + base);
                    c.r[a0].d[0] = c.r[a0].d[0] & c.r[a1].d[0];
                    g.write8(base + 64u, static_cast<std::uint8_t>(c.r[a0].w[0]));
                    g.cycles(11);
                    g.write32(c.r[v1].w[0] + 32u, 0u);
                    g.cycles(5);
                    co_return c.r[v0].d[0];
                }
                index = word(static_cast<std::uint32_t>(index) + 1u);
                c.r[v1].d[0] = static_cast<std::int64_t>(index) < c.r[a3].sd[0] ? 1ull : 0ull;
                g.cycles(4);
                again = c.r[v1].d[0] != 0ull;
                li(c, t0, c.r[t0].w[0] + 4u);
                if (again) {
                    co_await g.loop(0x001CC77Cu);
                }
            } while (again);
            g.cycles(6);
            co_return c.r[v0].d[0];
        }
        g.cycles(2);
        if (c.r[a0].d[0] != c.r[v1].d[0]) {
            c.r[a0].d[0] = c.r[a0].d[0] & 65535ull;
            g.cycles(3);
            c.r[a1].d[0] = c.r[a2].d[0];
            co_await g.invoke(0x002BA0D8u, 0x001CC824u);
            g.cycles(2);
            c.r[v1].d[0] = g.read16(base + 26u);
            co_await g.loop(0x001CC7E4u);
        } else {
            c.r[v1].d[0] = g.read16(base + 26u);
            g.cycles(1);
        }
        const bool any = 0ll < c.r[v1].sd[0];
        g.cycles(3);
        c.r[a1].d[0] = 0ull;
        if (any) {
            c.r[a0].d[0] = self;
            g.cycles(1);
            bool again;
            do {
                g.write32(c.r[a0].w[0] + 32u, 0u);
                li(c, a1, c.r[a1].w[0] + 1u);
                c.r[v1].d[0] = g.read16(base + 26u);
                li(c, a0, c.r[a0].w[0] + 4u);
                c.r[v1].d[0] = c.r[a1].sd[0] < c.r[v1].sd[0] ? 1ull : 0ull;
                g.cycles(7);
                again = c.r[v1].d[0] != 0ull;
                if (again) {
                    co_await g.loop(0x001CC7F4u);
                }
            } while (again);
            g.cycles(2);
            g.write8(base + 64u, 0u);
        } else {
            g.write8(base + 64u, 0u);
            g.cycles(1);
        }
    }
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_0021F410: calcula el volumen 63 + 63 * (*a2 / self+140) limitado a 0..127 (entero en a3); si hay lugar
// (+134 menor que +132) busca en la tabla +136 (16 bytes por entrada) la primera con +0 igual a -1, llama a
// FUN_001CC8C0 (self, a1 & 0xFF, 127), llena la entrada con a1, el resultado, 2 y el byte 1, y llama a FUN_001CC440.
// Devuelve el resultado de FUN_001CC8C0 o 0.
Task play_slot_21f410(Guest &g) {
    Cpu &c = *g.c;
    li(c, v0, 0x427C0000u);
    const std::uint32_t fp3 = g.read32(c.r[a2].w[0]);
    std::uint32_t fp1 = c.r[v0].w[0];
    c.f[0] = 0u;
    const std::uint64_t id = c.r[a1].d[0];
    c.facc = fp::ee::add(c.fcr31, c.f[0], fp1);
    std::uint32_t fp2 = g.read32(c.r[a0].w[0] + 140u);
    const std::uint64_t self = c.r[a0].d[0];
    const std::uint32_t base = static_cast<std::uint32_t>(self);
    fp2 = fp::ee::div(c.fcr31, fp3, fp2);
    fp1 = fp::ee::madd(c.fcr31, c.facc, fp1, fp2);
    fpu_compare(c, fp::key(fp1) < fp::key(c.f[0]));
    g.cycles(20);
    if ((c.fcr31 & kFpuCondition) != 0) {
        fp1 = c.f[0];
        g.cycles(1);
    }
    li(c, v0, 0x42FE0000u);
    c.f[0] = c.r[v0].w[0];
    fpu_compare(c, fp::key(fp1) <= fp::key(c.f[0]));
    g.cycles(6);
    if ((c.fcr31 & kFpuCondition) == 0) {
        fp1 = c.f[0];
        g.cycles(1);
    }
    c.f[0] = fp::cvt_w_s(fp1);
    c.r[v1].d[0] = g.read16(base + 134u);
    c.r[v0].d[0] = g.read16(base + 132u);
    li(c, a3, c.f[0]);
    const bool room = c.r[v1].sd[0] < c.r[v0].sd[0];
    g.cycles(7);
    std::uint64_t result = 0ull;
    if (room) {
        c.r[v0].d[0] = g.read16(base + 132u);
        std::uint64_t slot = word(0u - 1u);
        const bool any = 0ll < c.r[v0].sd[0];
        g.cycles(5);
        c.r[a1].d[0] = 0ull;
        if (any) {
            li(c, a0, g.read32(base + 136u));
            g.cycles(1);
            for (;;) {
                c.r[v1].d[0] = c.r[a1].d[0] & 65535ull;
                li(c, v0, c.r[v1].w[0] << 4);
                li(c, v0, c.r[a0].w[0] + c.r[v0].w[0]);
                li(c, v0, g.read32(c.r[v0].w[0]));
                g.cycles(6);
                if (c.r[v0].d[0] == slot) {
                    g.cycles(2);
                    slot = c.r[v1].d[0];
                } else {
                    c.r[v0].d[0] = g.read16(base + 132u);
                    li(c, v1, c.r[a1].w[0] + 1u);
                    c.r[a1].d[0] = c.r[v1].d[0] & 65535ull;
                    c.r[v0].d[0] = c.r[a1].sd[0] < c.r[v0].sd[0] ? 1ull : 0ull;
                    g.cycles(6);
                    if (c.r[v0].d[0] != 0ull) {
                        co_await g.loop(0x0021F4B4u);
                        continue;
                    }
                    g.cycles(1);
                }
                break;
            }
        }
        li(c, v0, 0u - 1u);
        g.cycles(3);
        if (slot != c.r[v0].d[0]) {
            c.r[a1].d[0] = id & 255ull;
            c.r[a0].d[0] = self;
            g.cycles(4);
            li(c, a2, 127u);
            co_await g.invoke(0x001CC8C0u, 0x0021F50Cu);
            result = c.r[v0].d[0];
            li(c, a3, static_cast<std::uint32_t>(slot) << 4);
            li(c, v0, g.read32(base + 136u));
            li(c, a2, 2u);
            li(c, v1, 1u);
            c.r[a0].d[0] = self;
            c.r[a1].d[0] = result;
            li(c, v0, c.r[v0].w[0] + c.r[a3].w[0]);
            g.write32(c.r[v0].w[0], static_cast<std::uint32_t>(id));
            li(c, v0, g.read32(base + 136u));
            li(c, v0, c.r[v0].w[0] + c.r[a3].w[0]);
            g.write32(c.r[v0].w[0] + 4u, static_cast<std::uint32_t>(result));
            li(c, v0, g.read32(base + 136u));
            li(c, v0, c.r[v0].w[0] + c.r[a3].w[0]);
            g.write32(c.r[v0].w[0] + 8u, c.r[a2].w[0]);
            li(c, v0, g.read32(base + 136u));
            li(c, v0, c.r[v0].w[0] + c.r[a3].w[0]);
            g.cycles(19);
            g.write8(c.r[v0].w[0] + 12u, static_cast<std::uint8_t>(c.r[v1].w[0]));
            co_await g.invoke(0x001CC440u, 0x0021F558u);
        }
    }
    c.r[v0].d[0] = result;
    g.cycles(8);
    co_return c.r[v0].d[0];
}

// FUN_001CEAA0: reproduce el archivo a1 en un canal libre. Devuelve -1 si a1 es nulo. Hasta dos pasadas: busca entre
// los 4 canales de 40 bytes de la lista +4 uno con +4 nulo; si su +0 tambien es nulo libera +32 con FUN_00154760 y lo
// toma; si no consulta FUN_00313B20 y, si devuelve 0, FUN_002CC2A8 sobre el primer puntero de +0 (0 o 5 lo dejan
// libre). Al tomar un canal llama a FUN_001CF640 con a2 = 1 si el +8 de FUN_00359190 no es 1 y devuelve el indice.
// Si ningun canal sirve los detiene con FUN_001CEE00 (f12 = 0) y reintenta; al final libera a1 con FUN_00154760.
Task stream_player_play_file_001CEAA0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t file = c.r[a1].d[0];
    const std::uint32_t base = c.r[a0].w[0];
    g.cycles(12);
    if (file == 0ull) {
        g.cycles(2);
        li(c, v0, 0u - 1u);
        g.cycles(10);
        co_return c.r[v0].d[0];
    }
    std::uint64_t retries = word(1u);
    g.cycles(1);
    for (;;) {
        std::uint64_t slot = 0ull;
        g.cycles(1);
        for (;;) {
            li(c, v0, static_cast<std::uint32_t>(slot) << 2);
            li(c, v1, c.r[v0].w[0] + static_cast<std::uint32_t>(slot));
            li(c, v0, g.read32(base + 4u));
            const std::uint32_t offset = c.r[v1].w[0] << 3;
            const std::uint32_t entry = c.r[v0].w[0] + offset;
            li(c, v0, g.read32(entry + 4u));
            g.cycles(8);
            if (c.r[v0].d[0] == 0ull) {
                li(c, v0, g.read32(entry));
                g.cycles(3);
                if (c.r[v0].d[0] != 0ull) {
                    co_await g.loop(0x001CEAF8u);
                    c.r[v0].d[0] = 0ull;
                    g.cycles(2);
                } else {
                    g.cycles(2);
                    li(c, a0, g.read32(entry + 32u));
                    co_await g.invoke(0x00154760u, 0x001CEBACu);
                    g.cycles(2);
                    c.r[v0].d[0] = 1ull;
                    co_await g.loop(0x001CEB00u);
                }
            } else {
                c.r[v0].d[0] = 0ull;
                g.cycles(2);
            }
            g.cycles(2);
            const bool idle = c.r[v0].d[0] == 0ull;
            c.r[v1].d[0] = c.r[v0].d[0] & 255ull;
            if (!idle) {
                li(c, a0, g.read32(entry));
                g.cycles(3);
                std::uint64_t busy = 0ull;
                bool check = c.r[a0].d[0] == 0ull;
                if (!check) {
                    g.cycles(2);
                    co_await g.invoke(0x00313B20u, 0x001CEB1Cu);
                    g.cycles(2);
                    if (c.r[v0].d[0] == 0ull) {
                        li(c, v0, g.read32(entry));
                        g.cycles(3);
                        li(c, a0, g.read32(c.r[v0].w[0]));
                        co_await g.invoke(0x002CC2A8u, 0x001CEBC4u);
                        g.cycles(2);
                        if (c.r[v0].d[0] != 0ull) {
                            li(c, v1, 5u);
                            g.cycles(3);
                            if (c.r[v0].d[0] != c.r[v1].d[0]) {
                                busy = 1ull;
                                g.cycles(2);
                            }
                        }
                        check = true;
                    } else {
                        g.cycles(2);
                        busy = 1ull;
                        c.r[v0].d[0] = 0ull < busy ? 1ull : 0ull;
                        c.r[v0].d[0] = c.r[v0].d[0] ^ 1ull;
                        g.cycles(4);
                        c.r[v1].d[0] = c.r[v0].d[0] & 255ull;
                        co_await g.loop(0x001CEB30u);
                    }
                }
                if (check) {
                    c.r[v0].d[0] = 0ull < busy ? 1ull : 0ull;
                    c.r[v0].d[0] = c.r[v0].d[0] ^ 1ull;
                    g.cycles(4);
                    c.r[v1].d[0] = c.r[v0].d[0] & 255ull;
                    co_await g.loop(0x001CEB30u);
                }
            }
            g.cycles(2);
            if (c.r[v1].d[0] != 0ull) {
                g.cycles(2);
                co_await g.invoke(0x00359190u, 0x001CEBF8u);
                li(c, v1, g.read32(c.r[v0].w[0] + 8u));
                c.r[a1].d[0] = file;
                li(c, v0, g.read32(base + 4u));
                c.r[v1].d[0] = c.r[v1].d[0] ^ 1ull;
                c.r[a2].d[0] = 0ull < c.r[v1].d[0] ? 1ull : 0ull;
                g.cycles(7);
                li(c, a0, c.r[v0].w[0] + offset);
                co_await g.invoke(0x001CF640u, 0x001CEC14u);
                c.r[v0].d[0] = slot;
                g.cycles(11);
                co_return c.r[v0].d[0];
            }
            slot = word(static_cast<std::uint32_t>(slot) + 1u);
            c.r[v0].d[0] = static_cast<std::int64_t>(slot) < 4ll ? 1ull : 0ull;
            g.cycles(4);
            if (c.r[v0].d[0] == 0ull) {
                break;
            }
            co_await g.loop(0x001CEAD8u);
        }
        std::uint64_t index = 0ull;
        g.cycles(2);
        bool again;
        do {
            li(c, v0, static_cast<std::uint32_t>(index) << 2);
            li(c, v1, c.r[v0].w[0] + static_cast<std::uint32_t>(index));
            li(c, v0, g.read32(base + 4u));
            li(c, v1, c.r[v1].w[0] << 3);
            c.f[12] = 0u;
            g.cycles(7);
            li(c, a0, c.r[v0].w[0] + c.r[v1].w[0]);
            co_await g.invoke(0x001CEE00u, 0x001CEB6Cu);
            index = word(static_cast<std::uint32_t>(index) + 1u);
            c.r[v0].d[0] = static_cast<std::int64_t>(index) < 4ll ? 1ull : 0ull;
            g.cycles(4);
            again = c.r[v0].d[0] != 0ull;
            if (again) {
                co_await g.loop(0x001CEB50u);
            }
        } while (again);
        c.r[v0].d[0] = retries;
        g.cycles(3);
        const bool retry = c.r[v0].d[0] != 0ull;
        retries = word(static_cast<std::uint32_t>(retries) - 1u);
        if (!retry) {
            break;
        }
        co_await g.loop(0x001CEAD4u);
    }
    g.cycles(2);
    c.r[a0].d[0] = file;
    co_await g.invoke(0x00154760u, 0x001CEB90u);
    g.cycles(2);
    li(c, v0, 0u - 1u);
    g.cycles(10);
    co_return c.r[v0].d[0];
}

// FUN_001CF3B0: actualiza un fundido de audio. a0 es el estado y a1 apunta al tiempo (float). Si no hay nada en +4
// ni en +0 solo llama a FUN_00154760 con +32. Si el tiempo es positivo y el canal en +0 sigue sonando (FUN_00313B20 o
// FUN_002CC2A8 distinto de 0 y de 5) recalcula +20 y +24 (tiempo * 1000 escalado por la fraccion +20/+24) y pone 1 en
// +16; si no, libera +32 con FUN_00154760, detiene +0 con FUN_00313B90 si sigue activo y deja +8, +20, +32 en 0 y +28
// en 1.0.
Task update_fade_1cf3b0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t st = c.r[a0].w[0];
    std::uint64_t time_ptr = c.r[a1].d[0];
    li(c, v1, g.read32(st + 4u));
    g.cycles(9);
    if (c.r[v1].d[0] == 0ull) {
        li(c, v1, g.read32(st));
        g.cycles(3);
        if (c.r[v1].d[0] != 0ull) {
            co_await g.loop(0x001CF3D4u);
        } else {
            g.cycles(2);
            li(c, a0, g.read32(st + 32u));
            co_await g.invoke(0x00154760u, 0x001CF468u);
            g.cycles(2);
            c.r[v1].d[0] = 1ull;
            co_await g.loop(0x001CF3D8u);
            g.cycles(2);
            g.cycles(6);
            co_return c.r[v0].d[0];
        }
    }
    c.r[v1].d[0] = 0ull;
    g.cycles(1);
    g.cycles(2);
    std::uint32_t fp1 = g.read32(static_cast<std::uint32_t>(time_ptr));
    c.f[0] = 0u;
    fpu_compare(c, fp::key(fp1) <= fp::key(c.f[0]));
    g.cycles(6);
    bool detener = true;
    if ((c.fcr31 & kFpuCondition) == 0) {
        bool playing = false;
        li(c, a0, g.read32(st));
        g.cycles(3);
        if (c.r[a0].d[0] != 0ull) {
            g.cycles(2);
            co_await g.invoke(0x00313B20u, 0x001CF40Cu);
            g.cycles(2);
            if (c.r[v0].d[0] != 0ull) {
                g.cycles(2);
                playing = true;
            } else {
                li(c, v0, g.read32(st));
                g.cycles(3);
                li(c, a0, g.read32(c.r[v0].w[0]));
                co_await g.invoke(0x002CC2A8u, 0x001CF47Cu);
                g.cycles(2);
                if (c.r[v0].d[0] != 0ull) {
                    li(c, v1, 5u);
                    g.cycles(3);
                    if (c.r[v0].d[0] != c.r[v1].d[0]) {
                        playing = true;
                        g.cycles(1);
                    }
                }
            }
        }
        g.cycles(2);
        if (!playing) {
            co_await g.loop(0x001CF41Cu);
        } else {
            detener = false;
            std::uint32_t fp2 = g.read32(st + 20u);
            fp1 = 0u;
            fpu_compare(c, fp::key(fp2) <= fp::key(fp1));
            g.cycles(6);
            bool reset = (c.fcr31 & kFpuCondition) != 0;
            if (!reset) {
                c.f[0] = g.read32(st + 24u);
                fpu_compare(c, fp::key(c.f[0]) <= fp::key(fp1));
                g.cycles(4);
                reset = (c.fcr31 & kFpuCondition) != 0;
            }
            if (reset) {
                c.f[0] = g.read32(static_cast<std::uint32_t>(time_ptr));
                c.r[v1].sd[0] = static_cast<std::int32_t>(0x447A0000u);
                fp1 = c.r[v1].w[0];
                c.f[0] = fp::ee::mul(c.fcr31, fp1, c.f[0]);
                g.write32(st + 24u, c.f[0]);
                g.cycles(8);
                g.write32(st + 20u, c.f[0]);
                co_await g.loop(0x001CF514u);
            } else {
                fp2 = fp::ee::div(c.fcr31, fp2, c.f[0]);
                c.r[v1].sd[0] = static_cast<std::int32_t>(0x3F800000u);
                c.f[0] = c.r[v1].w[0];
                fpu_compare(c, fp::key(fp2) <= fp::key(c.f[0]));
                g.cycles(9);
                if ((c.fcr31 & kFpuCondition) != 0) {
                    fpu_compare(c, fp::key(fp2) <= fp::key(fp1));
                    g.cycles(3);
                    if ((c.fcr31 & kFpuCondition) == 0) {
                        c.f[0] = g.read32(static_cast<std::uint32_t>(time_ptr));
                        c.r[v1].sd[0] = static_cast<std::int32_t>(0x447A0000u);
                        fp1 = c.r[v1].w[0];
                        fp1 = fp::ee::mul(c.fcr31, fp1, c.f[0]);
                        c.f[0] = fp::ee::mul(c.fcr31, fp2, fp1);
                        g.write32(st + 24u, fp1);
                        g.write32(st + 20u, c.f[0]);
                        g.cycles(8);
                    }
                }
            }
            li(c, v1, 1u);
            g.cycles(3);
            g.write8(st + 16u, 1u);
        }
    }
    if (detener) {
        li(c, a0, g.read32(st + 32u));
        g.cycles(3);
        if (c.r[a0].d[0] == 0ull) {
            g.cycles(6);
            co_return c.r[v0].d[0];
        }
        g.cycles(2);
        co_await g.invoke(0x00154760u, 0x001CF430u);
        bool active = false;
        li(c, a0, g.read32(st));
        g.cycles(3);
        if (c.r[a0].d[0] != 0ull) {
            g.cycles(2);
            co_await g.invoke(0x00313B20u, 0x001CF444u);
            g.cycles(2);
            if (c.r[v0].d[0] != 0ull) {
                g.cycles(2);
                active = true;
            } else {
                li(c, v0, g.read32(st));
                g.cycles(3);
                li(c, a0, g.read32(c.r[v0].w[0]));
                co_await g.invoke(0x002CC2A8u, 0x001CF52Cu);
                g.cycles(2);
                if (c.r[v0].d[0] != 0ull) {
                    li(c, v1, 5u);
                    g.cycles(3);
                    if (c.r[v0].d[0] != c.r[v1].d[0]) {
                        active = true;
                        g.cycles(1);
                    }
                }
            }
        }
        g.cycles(2);
        if (active) {
            g.cycles(2);
            li(c, a0, g.read32(st));
            co_await g.invoke(0x00313B90u, 0x001CF570u);
            g.cycles(2);
            g.write32(st + 8u, 0u);
            co_await g.loop(0x001CF550u);
        } else {
            g.write32(st + 8u, 0u);
            g.cycles(1);
        }
        c.r[v1].sd[0] = static_cast<std::int32_t>(0x3F800000u);
        g.write32(st + 20u, 0u);
        g.write32(st + 32u, 0u);
        g.write32(st + 28u, c.r[v1].w[0]);
        g.cycles(4);
    }
    g.cycles(7);
    co_return c.r[v0].d[0];
}

// FUN_001CEE00 (stream_voice_stop): atiende el fundido de la voz en a0 (+0 manejador, +20 nivel, +24 nivel
// inicial, +28 volumen, +32 fundido activo, +16 curva). Sin manejador no hace nada. Con fundido activo baja +20 en
// f12 * 16.666 (0x41855555); si sigue positivo calcula la ganancia con la curva de +16 (dos polinomios), la
// limita a [0, 1] y llama a FUN_00313A80 con ganancia * +28. Si llega a 0 limpia +20 y, con curva, detiene el
// manejador (FUN_00154760; FUN_00313B90 si FUN_00313B20 o FUN_002CC2A8 indican que sigue sonando) y deja +8, +20,
// +32 en 0 y +28 en 1.0; sin curva solo aplica +28 con FUN_00313A80. Sin fundido, si la voz ya no suena libera +0
// y +4 con su virtual +8 (a1 = 1) y los deja en 0.
Task stream_voice_stop_001CEE00(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t self = c.r[a0].w[0];
    std::uint32_t k1 = 0u;
    std::uint32_t k2 = 0u;
    std::uint32_t k3 = 0u;
    std::uint32_t k4 = 0u;
    std::uint32_t k5 = 0u;
    std::uint32_t k6 = 0u;
    std::uint32_t k7 = 0u;
    std::uint32_t k8 = 0u;
    std::uint64_t playing = 0ull;
    li(c, a0, g.read32(self));
    g.cycles(8);
    if (c.r[a0].d[0] == 0ull) {
        g.cycles(5);
        co_return c.r[v0].d[0];
    }
    li(c, v1, g.read32(self + 32u));
    g.cycles(3);
    bool reset = false;
    if (c.r[v1].d[0] != 0ull) {
        c.f[0] = g.read32(self + 20u);
        k8 = 0u;
        fpu_compare(c, fp::key(c.f[0]) <= fp::key(k8));
        g.cycles(6);
        if ((c.fcr31 & kFpuCondition) != 0u) {
            g.cycles(5);
            co_return c.r[v0].d[0];
        }
        li(c, v1, 0x41855555u);
        c.facc = fp::ee::add(c.fcr31, k8, c.f[0]);
        c.f[0] = 0x41855555u;
        k7 = fp::ee::msub(c.fcr31, c.facc, c.f[0], c.f[12]);
        fpu_compare(c, fp::key(k7) <= fp::key(k8));
        g.cycles(9);
        reset = (c.fcr31 & kFpuCondition) != 0u;
        g.write32(self + 20u, k7);
        if (!reset) {
            c.r[v0].d[0] = g.read8(self + 16u);
            li(c, v1, 0x3F800000u);
            k6 = 0x3F800000u;
            g.cycles(5);
            if (c.r[v0].d[0] != 0ull) {
                k5 = g.read32(self + 24u);
                c.f[0] = 0x41200000u;
                li(c, v1, 0x3CD4FDF3u);
                k3 = fp::ee::sub(c.fcr31, k5, k7);
                k3 = fp::ee::div(c.fcr31, k3, k5);
                k5 = fp::ee::mul(c.fcr31, c.f[0], k3);
                k3 = fp::ee::mul(c.fcr31, k5, k5);
                k2 = 0x3FA66666u;
                k4 = 0x3CD4FDF3u;
                k1 = 0x40000000u;
                k2 = fp::ee::mul(c.fcr31, k2, k3);
                li(c, v0, 0x42C80000u);
                k1 = fp::ee::div(c.fcr31, k2, k1);
                c.facc = fp::ee::add(c.fcr31, k8, k1);
                c.f[0] = 0x42C80000u;
                k1 = fp::ee::madd(c.fcr31, c.facc, k4, k5);
                c.f[0] = fp::ee::div(c.fcr31, k1, c.f[0]);
                g.cycles(26);
                k1 = fp::ee::sub(c.fcr31, k6, c.f[0]);
            } else {
                k5 = g.read32(self + 24u);
                k3 = 0x41200000u;
                li(c, v1, 0x3C75C290u);
                c.f[0] = fp::ee::sub(c.fcr31, k5, k7);
                k5 = fp::ee::div(c.fcr31, c.f[0], k5);
                c.facc = fp::ee::add(c.fcr31, k8, k3);
                k5 = fp::ee::msub(c.fcr31, c.facc, k3, k5);
                k3 = fp::ee::mul(c.fcr31, k5, k5);
                k2 = 0xBF000000u;
                k4 = 0x3C75C290u;
                k2 = fp::ee::mul(c.fcr31, k2, k3);
                li(c, v0, 0x42C80000u);
                li(c, v1, 0x40000000u);
                k1 = 0x40000000u;
                c.f[0] = 0x42C80000u;
                k1 = fp::ee::div(c.fcr31, k2, k1);
                c.facc = fp::ee::add(c.fcr31, k8, k1);
                k1 = fp::ee::madd(c.fcr31, c.facc, k4, k5);
                c.f[0] = fp::ee::div(c.fcr31, k1, c.f[0]);
                k1 = fp::ee::add(c.fcr31, k6, c.f[0]);
                g.cycles(24);
            }
            // Limita la ganancia a [0, 1].
            c.f[0] = 0u;
            fpu_compare(c, fp::key(k1) < fp::key(c.f[0]));
            g.cycles(5);
            if ((c.fcr31 & kFpuCondition) != 0u) {
                g.cycles(2);
                k1 = c.f[0];
                co_await g.loop(0x001CEF74u);
            } else {
                li(c, v0, 0x3F800000u);
                c.f[0] = 0x3F800000u;
                fpu_compare(c, fp::key(k1) <= fp::key(c.f[0]));
                g.cycles(6);
                if ((c.fcr31 & kFpuCondition) == 0u) {
                    k1 = c.f[0];
                    g.cycles(1);
                }
            }
            c.f[0] = g.read32(self + 28u);
            li(c, a0, g.read32(self));
            g.cycles(4);
            c.f[12] = fp::ee::mul(c.fcr31, k1, c.f[0]);
            co_await g.invoke(0x00313A80u, 0x001CEF84u);
            g.cycles(2);
        }
    } else {
        // Sin fundido: comprueba si la voz sigue sonando.
        g.cycles(2);
        playing = 0ull;
        if (c.r[a0].d[0] != 0ull) {
            g.cycles(2);
            co_await g.invoke(0x00313B20u, 0x001CEF9Cu);
            g.cycles(2);
            if (c.r[v0].d[0] != 0ull) {
                g.cycles(2);
                playing = 1ull;
            } else {
                li(c, v0, g.read32(self));
                g.cycles(3);
                li(c, a0, g.read32(c.r[v0].w[0]));
                co_await g.invoke(0x002CC2A8u, 0x001CEFB8u);
                g.cycles(2);
                if (c.r[v0].d[0] != 0ull) {
                    li(c, v1, 5u);
                    g.cycles(3);
                    if (c.r[v0].d[0] != c.r[v1].d[0]) {
                        playing = 1ull;
                        g.cycles(1);
                    }
                }
            }
        }
        c.r[v1].d[0] = playing & 255ull;
        g.cycles(3);
        if (c.r[v1].d[0] != 0ull) {
            g.cycles(5);
            co_return c.r[v0].d[0];
        }
        li(c, a0, g.read32(self));
        g.cycles(3);
        if (c.r[a0].d[0] != 0ull) {
            const std::uint32_t target = g.read32(g.read32(c.r[a0].w[0] + 20u) + 8u);
            g.cycles(4);
            li(c, a1, 1u);
            co_await g.invoke(target, 0x001CEFF8u);
        }
        g.write32(self, 0u);
        li(c, a0, g.read32(self + 4u));
        g.cycles(4);
        if (c.r[a0].d[0] != 0ull) {
            const std::uint32_t target = g.read32(g.read32(c.r[a0].w[0] + 8u) + 8u);
            g.cycles(4);
            li(c, a1, 1u);
            co_await g.invoke(target, 0x001CF018u);
        }
        g.cycles(2);
        g.write32(self + 4u, 0u);
    }
    if (reset) {
        g.write32(self + 20u, k8);
        c.r[v1].d[0] = g.read8(self + 16u);
        g.cycles(4);
        if (c.r[v1].d[0] != 0ull) {
            li(c, a0, g.read32(self + 32u));
            g.cycles(3);
            if (c.r[a0].d[0] == 0ull) {
                g.cycles(5);
                co_return c.r[v0].d[0];
            }
            g.cycles(2);
            co_await g.invoke(0x00154760u, 0x001CF044u);
            li(c, a0, g.read32(self));
            g.cycles(3);
            playing = 0ull;
            if (c.r[a0].d[0] != 0ull) {
                g.cycles(2);
                co_await g.invoke(0x00313B20u, 0x001CF058u);
                g.cycles(2);
                if (c.r[v0].d[0] != 0ull) {
                    g.cycles(2);
                    playing = 1ull;
                } else {
                    li(c, v0, g.read32(self));
                    g.cycles(3);
                    li(c, a0, g.read32(c.r[v0].w[0]));
                    co_await g.invoke(0x002CC2A8u, 0x001CF074u);
                    g.cycles(2);
                    if (c.r[v0].d[0] != 0ull) {
                        li(c, v1, 5u);
                        g.cycles(3);
                        if (c.r[v0].d[0] != c.r[v1].d[0]) {
                            playing = 1ull;
                            g.cycles(1);
                        }
                    }
                }
            }
            g.cycles(2);
            if (playing != 0ull) {
                g.cycles(2);
                li(c, a0, g.read32(self));
                co_await g.invoke(0x00313B90u, 0x001CF0B4u);
                g.cycles(2);
                g.write32(self + 8u, 0u);
                co_await g.loop(0x001CF098u);
            } else {
                g.write32(self + 8u, 0u);
                g.cycles(1);
            }
            li(c, v1, 0x3F800000u);
            g.write32(self + 20u, 0u);
            g.write32(self + 32u, 0u);
            g.cycles(5);
            g.write32(self + 28u, 0x3F800000u);
        } else {
            c.f[12] = g.read32(self + 28u);
            g.cycles(3);
            li(c, a0, g.read32(self));
            co_await g.invoke(0x00313A80u, 0x001CF0C8u);
        }
    }
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_0021F650: arma en la pila (sp+80) el vector (0, [a1+4], [a1+8], 1.0) y llama a FUN_00323E30 con el. El f0 que
// devuelve dividido por [a0+140], limitado a 1.0 como maximo, da (1 - eso) * 127 limitado a [10, 127], que va como
// entero a [a2]. [a1] / [a0+140] * 63 + 63 (con el acumulador) limitado a [0, 127] va como entero a [a3].
Task FUN_0021F650(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t self = c.r[a0].w[0];
    const std::uint32_t vec = c.r[a1].w[0];
    const std::uint32_t out_a = c.r[a2].w[0];
    const std::uint32_t out_b = c.r[a3].w[0];
    const std::uint32_t frame = c.r[sp].w[0];
    li(c, v0, 0x3F800000u);
    const std::uint32_t z = g.read32(vec + 8u);
    c.f[0] = g.read32(vec + 4u);
    g.write32(frame + 92u, 0x3F800000u);
    g.write32(frame + 80u, 0u);
    g.write32(frame + 88u, z);
    g.write32(frame + 84u, c.f[0]);
    g.cycles(19);
    co_await g.invoke(0x00323E30u, 0x0021F69Cu, frame + 80u);
    const std::uint32_t scale = g.read32(self + 140u);
    li(c, v1, 0x3F800000u);
    std::uint32_t ratio = fp::ee::div(c.fcr31, c.f[0], scale);
    fpu_compare(c, fp::key(ratio) <= fp::key(0x3F800000u));
    g.cycles(10);
    if ((c.fcr31 & kFpuCondition) == 0) {
        ratio = 0x3F800000u;
        g.cycles(1);
    }
    li(c, v1, 0x3F800000u);
    li(c, a0, 0x42FE0000u);
    std::uint32_t level = fp::ee::sub(c.fcr31, 0x3F800000u, ratio);
    li(c, v1, 0x41200000u);
    level = fp::ee::mul(c.fcr31, level, 0x42FE0000u);
    c.f[0] = 0x41200000u;
    fpu_compare(c, fp::key(level) < fp::key(c.f[0]));
    g.cycles(13);
    if ((c.fcr31 & kFpuCondition) != 0) {
        level = c.f[0];
        g.cycles(1);
    }
    li(c, v1, 0x42FE0000u);
    c.f[0] = 0x42FE0000u;
    fpu_compare(c, fp::key(level) <= fp::key(c.f[0]));
    g.cycles(6);
    if ((c.fcr31 & kFpuCondition) == 0) {
        level = c.f[0];
        g.cycles(1);
    }
    const std::uint32_t x = g.read32(vec);
    li(c, v1, 0x427C0000u);
    c.f[0] = 0u;
    c.facc = fp::ee::add(c.fcr31, 0u, 0x427C0000u);
    const std::uint32_t part = fp::ee::div(c.fcr31, x, scale);
    std::uint32_t pan = fp::ee::madd(c.fcr31, c.facc, 0x427C0000u, part);
    fpu_compare(c, fp::key(pan) < fp::key(c.f[0]));
    g.cycles(12);
    if ((c.fcr31 & kFpuCondition) != 0) {
        pan = c.f[0];
        g.cycles(1);
    }
    li(c, v1, 0x42FE0000u);
    c.f[0] = 0x42FE0000u;
    fpu_compare(c, fp::key(pan) <= fp::key(c.f[0]));
    g.cycles(6);
    if ((c.fcr31 & kFpuCondition) == 0) {
        pan = c.f[0];
        g.cycles(1);
    }
    li(c, v1, fp::cvt_w_s(level));
    c.f[0] = fp::cvt_w_s(pan);
    g.write32(out_a, c.r[v1].w[0]);
    li(c, v1, c.f[0]);
    g.write32(out_b, c.r[v1].w[0]);
    g.cycles(14);
    co_return c.r[v0].d[0];
}

// lote l139.

// Ayuda: lee la palabra en a0+desplazamiento_objeto; si no es 0 la pasa en a0 y llama a la direccion que esta en la
// palabra en 0x003E0000+desplazamiento_tabla con la direccion de retorno indicada. Retorna v0.
Task audio_2baae0_llamar_por_tabla(Guest &g, std::uint32_t desplazamiento_objeto, std::uint32_t desplazamiento_tabla,
                                   std::uint32_t retorno) {
    Cpu &c = *g.c;
    li(c, v0, g.read32((c.r[a0].w[0] + desplazamiento_objeto)));
    g.cycles(5);
    const bool es_cero = c.r[v0].d[0] == 0ull;
    c.r[a0].d[0] = c.r[v0].d[0];
    if (!es_cero) {
        c.r[v0].sd[0] = static_cast<std::int32_t>(0x003E0000u);
        li(c, v1, g.read32((c.r[v0].w[0] + desplazamiento_tabla)));
        g.cycles(4);
        const std::uint32_t destino = c.r[v1].w[0];
        co_await g.invoke(destino, retorno);
    }
    g.cycles(3);
    co_return c.r[v0].d[0];
}

// Parametros de FUN_002B8C98_comun: lo que cambia entre FUN_002B8C98 y FUN_002B8DC0.
struct FUN_002B8C98_param {
    std::uint32_t inicio;   // direccion de la funcion (los retornos son inicio+0x1C, +0x28 y +0x30)
    std::uint32_t destino;  // funcion llamada entre ee_disable_interrupts_001184A0 y ee_enable_interrupts_001184F8
};

// FUN_002B8C98_comun: cuerpo compartido por FUN_002B8C98 y FUN_002B8DC0. Con a0 y a1 de entrada: llama a
// ee_disable_interrupts_001184A0, llama a destino con los mismos a0 y a1, llama a ee_enable_interrupts_001184F8 y
// retorna el v0 de destino.
Task FUN_002B8C98_comun(Guest &g, FUN_002B8C98_param p) {
    Cpu &c = *g.c;
    std::uint64_t resultado = c.r[a0].d[0];
    g.cycles(7);
    const std::uint64_t arg_a1 = c.r[a1].d[0];
    co_await g.invoke(0x001184A0u, p.inicio + 0x1Cu);
    c.r[a0].d[0] = resultado;
    g.cycles(3);
    c.r[a1].d[0] = arg_a1;
    co_await g.invoke(p.destino, p.inicio + 0x28u);
    g.cycles(2);
    resultado = c.r[v0].d[0];
    co_await g.invoke(0x001184F8u, p.inicio + 0x30u);
    c.r[v0].d[0] = resultado;
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_002BAAE0: palabra en a0+192, tabla en 0x003E0000+2872.
Task FUN_002BAAE0(Guest &g) { return audio_2baae0_llamar_por_tabla(g, 192u, 2872u, 0x002BAB04u); }
// FUN_002BAB30: palabra en a0+192, tabla en 0x003E0000+2876.
Task FUN_002BAB30(Guest &g) { return audio_2baae0_llamar_por_tabla(g, 192u, 2876u, 0x002BAB54u); }
// FUN_002BACC8: palabra en a0+180, tabla en 0x003E0000+2888.
Task FUN_002BACC8(Guest &g) { return audio_2baae0_llamar_por_tabla(g, 180u, 2888u, 0x002BACECu); }
// FUN_002BAD88: palabra en a0+180, tabla en 0x003E0000+2896.
Task FUN_002BAD88(Guest &g) { return audio_2baae0_llamar_por_tabla(g, 180u, 2896u, 0x002BADACu); }

// FUN_002B7DB0, FUN_002B7DF0 y FUN_002B9C90: borran el bit 5 de la palabra en 0x003E0280 y llaman a FUN_002B8740 con
// a0 = 3, 4 y 104 respectivamente (a1 = a2 = a3 = 0); retornan v0. Solo cambian a0 y la direccion de retorno.
static Task limpiar_bit5_y_llamar_002B8740(Guest &g, std::uint32_t codigo, std::uint32_t retorno) {
    Cpu &c = *g.c;
    const std::uint32_t banderas = 0x003E0000u + 640u;
    li(c, v0, banderas);
    li(c, t0, 0u - 33u);
    li(c, a0, codigo);
    li(c, v1, g.read32(banderas));
    c.r[a1].d[0] = 0ull;
    c.r[a2].d[0] = 0ull;
    c.r[a3].d[0] = 0ull;
    c.r[v1].d[0] = c.r[v1].d[0] & c.r[t0].d[0];
    g.cycles(13);
    g.write32(banderas, c.r[v1].w[0]);
    co_await g.invoke(0x002B8740u, retorno);
    g.cycles(3);
    co_return c.r[v0].d[0];
}
Task FUN_002B7DB0(Guest &g) {
    return limpiar_bit5_y_llamar_002B8740(g, 3u, 0x002B7DE4u);
}
Task FUN_002B7DF0(Guest &g) {
    return limpiar_bit5_y_llamar_002B8740(g, 4u, 0x002B7E24u);
}
Task FUN_002B9C90(Guest &g) {
    return limpiar_bit5_y_llamar_002B8740(g, 104u, 0x002B9CC4u);
}

// FUN_002B8C98: llama a ee_disable_interrupts_001184A0, FUN_002B8CE0 (a0, a1 de entrada) y
// ee_enable_interrupts_001184F8; retorna el v0 de FUN_002B8CE0.
Task FUN_002B8C98(Guest &g) {
    return FUN_002B8C98_comun(g, FUN_002B8C98_param{0x002B8C98u, 0x002B8CE0u});
}

// FUN_002B8DC0: llama a ee_disable_interrupts_001184A0, FUN_002B8E08 (a0, a1 de entrada) y
// ee_enable_interrupts_001184F8; retorna el v0 de FUN_002B8E08 (cuerpo en FUN_002B8C98_comun).
Task FUN_002B8DC0(Guest &g) {
    return FUN_002B8C98_comun(g, FUN_002B8C98_param{0x002B8DC0u, 0x002B8E08u});
}

// FUN_002BAD60: sin parametros. Llama por la direccion en la palabra en 0x003E0000+2900 y retorna v0.
Task FUN_002BAD60(Guest &g) {
    Cpu &c = *g.c;
    li(c, v0, 0x003E0000u);
    li(c, v1, g.read32(c.r[v0].w[0] + 2900u));
    g.cycles(6);
    const std::uint32_t destino = c.r[v1].w[0];
    co_await g.invoke(destino, 0x002BAD78u);
    g.cycles(3);
    co_return c.r[v0].d[0];
}

// FUN_002BAB60: a0 = objeto. Lee la palabra en objeto+192; si no es 0 llama a la direccion en la palabra en
// 0x003E0000+2880 (a0 sigue siendo el objeto). Pone v0 = 0x003E0000 antes de esa llamada y retorna v0.
Task FUN_002BAB60(Guest &g) {
    Cpu &c = *g.c;
    li(c, v0, g.read32(c.r[a0].w[0] + 192u));
    g.cycles(5);
    const bool sin_funcion = c.r[v0].d[0] == 0ull;
    c.r[v0].sd[0] = static_cast<std::int32_t>(0x003E0000u);
    if (!sin_funcion) {
        li(c, v1, g.read32(c.r[v0].w[0] + 2880u));
        g.cycles(3);
        const std::uint32_t destino = c.r[v1].w[0];
        co_await g.invoke(destino, 0x002BAB80u);
    }
    g.cycles(3);
    co_return c.r[v0].d[0];
}

// FUN_002B8F10: a0 = objeto. Llama a ee_disable_interrupts_001184A0, FUN_002B8F48 con a0 = objeto y
// ee_enable_interrupts_001184F8; retorna v0 como lo dejo la ultima llamada.
Task FUN_002B8F10(Guest &g) {
    Cpu &c = *g.c;
    std::uint64_t objeto;
    g.cycles(5);
    objeto = c.r[a0].d[0];
    co_await g.invoke(0x001184A0u, 0x002B8F24u);
    g.cycles(2);
    c.r[a0].d[0] = objeto;
    co_await g.invoke(0x002B8F48u, 0x002B8F2Cu);
    g.cycles(2);
    co_await g.invoke(0x001184F8u, 0x002B8F34u);
    g.cycles(4);
    co_return c.r[v0].d[0];
}

// FUN_002BC1B8: a0 = parametro (pasa a a1). Si la palabra en 0x003E0000+3424 no es 0, llama por esa direccion con
// a0 = palabra en 0x003E0000+3428. Retorna 0.
Task FUN_002BC1B8(Guest &g) {
    Cpu &c = *g.c;
    li(c, v0, 0x003E0000u);
    li(c, v1, g.read32(c.r[v0].w[0] + 3424u));
    c.r[a1].d[0] = c.r[a0].d[0];
    g.cycles(6);
    if (c.r[v1].d[0] != 0ull) {
        li(c, v0, 0x003E0000u);
        g.cycles(3);
        const std::uint32_t destino = c.r[v1].w[0];
        li(c, a0, g.read32(c.r[v0].w[0] + 3428u));
        co_await g.invoke(destino, 0x002BC1DCu);
    }
    c.r[v0].d[0] = 0ull;
    g.cycles(4);
    co_return c.r[v0].d[0];
}

// FUN_002BC6B8: a0 = objeto; retorna v0 como lo deje la ultima llamada.
// Si objeto no es 0: llama FUN_002D0750 con la palabra en objeto+8 (y escribe 0 en objeto+8), llama
// libc_memset_00124DC0 con a0 = objeto, a1 = 0 y a2 = 260, y escribe 0 en el 16 bits en objeto+0.
Task FUN_002BC6B8(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t objeto = c.r[a0].d[0];
    g.cycles(5);
    if (objeto != 0ull) {
        li(c, a0, g.read32((static_cast<std::uint32_t>(objeto) + 8u)));
        g.cycles(3);
        g.write32((static_cast<std::uint32_t>(objeto) + 8u), 0u);
        co_await g.invoke(0x002D0750u, 0x002BC6D8u);
        c.r[a0].d[0] = objeto;
        c.r[a1].d[0] = 0ull;
        g.cycles(4);
        li(c, a2, 260u);
        co_await g.invoke(0x00124DC0u, 0x002BC6E8u);
        g.write16((static_cast<std::uint32_t>(objeto)), static_cast<std::uint16_t>(0u));
        g.cycles(1);
    }
    g.cycles(4);
    co_return c.r[v0].d[0];
}

// FUN_002BA128: a0 = objeto; retorna v0 como lo deje FUN_002B9178.
// Llama FUN_002B9178 con a0 = 0x003E0280+324, a1 = objeto+32, a2 = (n + 2n) * 4 con n = la palabra en objeto+16 si
// es menor que 49 (con signo) o 48 en otro caso, y escribe n en el 16 bits en 0x003E0280+900.
Task FUN_002BA128(Guest &g) {
    Cpu &c = *g.c;
    li(c, a3, 48u);
    c.r[v1].sd[0] = static_cast<std::int32_t>(0x003E0000u);
    li(c, v1, c.r[v1].w[0] + 640u);
    li(c, a1, c.r[a0].w[0] + 32u);
    li(c, v0, g.read32((c.r[a0].w[0] + 16u)));
    li(c, a0, c.r[v1].w[0] + 324u);
    c.r[a2].d[0] = c.r[v0].sd[0] < 49ll ? 1ull : 0ull;
    if (c.r[a2].d[0] == 0) c.r[v0].d[0] = c.r[a3].d[0];
    li(c, a2, c.r[v0].w[0] << 1);
    g.write16((c.r[v1].w[0] + 900u), static_cast<std::uint16_t>(c.r[v0].w[0]));
    li(c, a2, c.r[a2].w[0] + c.r[v0].w[0]);
    g.cycles(15);
    li(c, a2, c.r[a2].w[0] << 2);
    co_await g.invoke(0x002B9178u, 0x002BA164u);
    g.cycles(3);
    co_return c.r[v0].d[0];
}

// FUN_002BA3C0: sin parametros. Lee la palabra en 0x003E0830; si es 0 llama a libc_memset_00124DC0 con a0 = 0x003E0838,
// a1 = 0 y a2 = 768 y la vuelve a leer. Escribe esa palabra + 1 en 0x003E0830 y retorna el valor escrito (v0).
Task FUN_002BA3C0(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t contador = 0x003E0000u + 2096u;
    li(c, v0, g.read32(contador));
    g.cycles(7);
    if (c.r[v0].d[0] == 0ull) {
        c.r[a1].d[0] = 0ull;
        li(c, a0, 0x003E0000u + 2104u);
        g.cycles(5);
        li(c, a2, 768u);
        co_await g.invoke(0x00124DC0u, 0x002BA3F0u);
        li(c, v0, g.read32(contador));
        g.cycles(1);
    }
    li(c, v0, c.r[v0].w[0] + 1u);
    g.write32(contador, c.r[v0].w[0]);
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_002BBA30: a0 = objeto. Llama a FUN_00124B70 con a1 = 0x00470000+1352 y a2 = 4; si v0 no es 0 la llama de nuevo
// con a0 = objeto, a1 = 0x00470000+1360 y a2 = 4 y, si v0 no es 0, retorna 0. En los demas casos retorna 1.
Task FUN_002BBA30(Guest &g) {
    Cpu &c = *g.c;
    li(c, a1, 0x00470000u);
    li(c, a2, 4u);
    li(c, a1, c.r[a1].w[0] + 1352u);
    g.cycles(8);
    const std::uint64_t objeto = c.r[a0].d[0];
    co_await g.invoke(0x00124B70u, 0x002BBA50u);
    li(c, a1, 0x00470000u);
    c.r[a0].d[0] = objeto;
    li(c, a1, c.r[a1].w[0] + 1360u);
    g.cycles(5);
    const bool primero_cero = c.r[v0].d[0] == 0ull;
    li(c, a2, 4u);
    if (!primero_cero) {
        g.cycles(2);
        co_await g.invoke(0x00124B70u, 0x002BBA6Cu);
        g.cycles(2);
        if (c.r[v0].d[0] != 0ull) {
            c.r[v0].d[0] = 0ull;
            g.cycles(4);
            co_return c.r[v0].d[0];
        }
    }
    li(c, v0, 1u);
    g.cycles(1);
    g.cycles(4);
    co_return c.r[v0].d[0];
}

// FUN_002B9038: llama a ee_disable_interrupts_001184A0, cuenta los nodos de la lista que empieza en la palabra en
// (palabra en 0x003E0000+844) (siguiente nodo en la palabra en nodo+0), llama a ee_enable_interrupts_001184F8 y retorna
// la cuenta.
Task FUN_002B9038(Guest &g) {
    Cpu &c = *g.c;
    std::uint64_t cuenta = 0ull;
    g.cycles(5);
    co_await g.invoke(0x001184A0u, 0x002B904Cu);
    c.r[v1].sd[0] = static_cast<std::int32_t>(0x003E0000u);
    li(c, v0, g.read32(c.r[v1].w[0] + 844u));
    li(c, v1, g.read32(c.r[v0].w[0]));
    g.cycles(5);
    if (c.r[v1].d[0] != 0ull) {
        bool repetir;
        do {
            li(c, v0, g.read32(c.r[v1].w[0]));
            cuenta = word(static_cast<std::uint32_t>(cuenta) + 1u);
            g.cycles(7);
            repetir = c.r[v0].d[0] != 0ull;
            c.r[v1].d[0] = c.r[v0].d[0];
            if (repetir) {
                co_await g.loop(0x002B9060u);
            }
        } while (repetir);
    }
    g.cycles(2);
    co_await g.invoke(0x001184F8u, 0x002B9084u);
    c.r[v0].d[0] = cuenta;
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_002BAA48: recorre 16 entradas de 48 bytes desde 0x003E0000+2104 (cuenta de 15 a 0); por cada una cuyo byte con
// signo es 1 llama a FUN_002BAA20 con a0 = direccion de la entrada. Retorna v0 como lo dejo el ultimo byte leido o la
// ultima llamada.
Task FUN_002BAA48(Guest &g) {
    Cpu &c = *g.c;
    std::uint64_t entrada;
    std::uint64_t restantes;
    c.r[v0].sd[0] = static_cast<std::int32_t>(0x003E0000u);
    entrada = word(c.r[v0].w[0] + 2104u);
    restantes = word(15u);
    g.cycles(10);
    bool repetir;
    do {
        c.r[v0].sd[0] = static_cast<std::int8_t>(g.read8(static_cast<std::uint32_t>(entrada)));
        g.cycles(3);
        if (c.r[v0].d[0] == 1ull) {
            g.cycles(2);
            c.r[a0].d[0] = entrada;
            co_await g.invoke(0x002BAA20u, 0x002BAA84u);
            restantes = word(static_cast<std::uint32_t>(restantes) - 1u);
            g.cycles(1);
        } else {
            restantes = word(static_cast<std::uint32_t>(restantes) - 1u);
        }
        g.cycles(2);
        repetir = static_cast<std::int64_t>(restantes) >= 0;
        entrada = word(static_cast<std::uint32_t>(entrada) + 48u);
        if (repetir) {
            co_await g.loop(0x002BAA70u);
        }
    } while (repetir);
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_002BB148: a0 = objeto (s0); retorna v0.
// Llama FUN_00124B70 con a0 = objeto, a1 = 0x00470000+1336 y a2 = 4. Si devuelve 0 llama FUN_00124B70 con
// a0 = objeto+8, a1 = 0x00470000+1344 y a2 = 4; si esa tambien devuelve 0 retorna 1. En los otros casos retorna 0.
Task FUN_002BB148(Guest &g) {
    Cpu &c = *g.c;
    c.r[a1].sd[0] = static_cast<std::int32_t>(0x00470000u);
    li(c, a2, 4u);
    li(c, a1, c.r[a1].w[0] + 1336u);
    g.cycles(8);
    const std::uint64_t objeto = c.r[a0].d[0];
    co_await g.invoke(0x00124B70u, 0x002BB168u);
    c.r[a1].sd[0] = static_cast<std::int32_t>(0x00470000u);
    li(c, a0, static_cast<std::uint32_t>(objeto) + 8u);
    li(c, a1, c.r[a1].w[0] + 1344u);
    g.cycles(5);
    const bool primera_no_cero = c.r[v0].d[0] != 0ull;
    li(c, a2, 4u);
    if (!primera_no_cero) {
        g.cycles(2);
        co_await g.invoke(0x00124B70u, 0x002BB184u);
        g.cycles(2);
        if (c.r[v0].d[0] == 0ull) {
            g.cycles(2);
            li(c, v0, 1u);
            g.cycles(4);
            co_return c.r[v0].d[0];
        }
        c.r[v0].d[0] = 0ull;
    } else {
        c.r[v0].d[0] = 0ull;
        g.cycles(1);
    }
    g.cycles(4);
    co_return c.r[v0].d[0];
}

// FUN_002BACF8: a0 = objeto, a1 = valor. Si la palabra en objeto+180 no es 0 llama a la direccion en la palabra en
// 0x003E0000+2892 con a0 = esa palabra. Luego escribe valor en objeto+184, divide valor entre 96 (con comprobacion
// de division por cero) y escribe el cociente en objeto+188. Retorna v0 (96).
Task FUN_002BACF8(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t valor = c.r[a1].d[0];
    const std::uint64_t objeto = c.r[a0].d[0];
    li(c, v0, g.read32(static_cast<std::uint32_t>(objeto) + 180u));
    g.cycles(9);
    const bool sin_funcion = c.r[v0].d[0] == 0ull;
    c.r[a0].d[0] = c.r[v0].d[0];
    if (!sin_funcion) {
        c.r[v0].sd[0] = static_cast<std::int32_t>(0x003E0000u);
        li(c, v1, g.read32(c.r[v0].w[0] + 2892u));
        g.cycles(4);
        const std::uint32_t destino = c.r[v1].w[0];
        co_await g.invoke(destino, 0x002BAD2Cu);
    }
    li(c, v0, 96u);
    g.write32(static_cast<std::uint32_t>(objeto) + 184u, static_cast<std::uint32_t>(valor));
    mmi::div(c, 0, static_cast<std::uint32_t>(valor), c.r[v0].w[0]);
    g.cycles(5);
    if (c.r[v0].d[0] == 0ull) {
        breakpoint(c, 0x002BAD3Cu);
    }
    c.r[v1].d[0] = c.lo.d[0];
    g.write32(static_cast<std::uint32_t>(objeto) + 188u, c.r[v1].w[0]);
    g.cycles(7);
    co_return c.r[v0].d[0];
}

// FUN_002BC3E8: a0 = objeto (s0), a1 = arg1 (s1), a2 = arg2 (s2); retorna 0.
// Si la palabra en 0x003E0000+3420 es 0 llama FUN_002BC1F0. Llama FUN_002BC230 con a0 = 0x00470000+3464, a1 = 6,
// a2 = objeto, a3 = arg1 y t0 = arg2.
Task FUN_002BC3E8(Guest &g) {
    Cpu &c = *g.c;
    c.r[v0].sd[0] = static_cast<std::int32_t>(0x003E0000u);
    li(c, v1, g.read32((c.r[v0].w[0] + 3420u)));
    const std::uint64_t objeto = c.r[a0].d[0];
    const std::uint64_t arg1 = c.r[a1].d[0];
    const std::uint64_t arg2 = c.r[a2].d[0];
    g.cycles(11);
    if (c.r[v1].d[0] == 0ull) {
        g.cycles(2);
        co_await g.invoke(0x002BC1F0u, 0x002BC41Cu);
    }
    c.r[a0].sd[0] = static_cast<std::int32_t>(0x00470000u);
    c.r[a2].d[0] = objeto;
    c.r[a3].d[0] = arg1;
    c.r[t0].d[0] = arg2;
    li(c, a0, c.r[a0].w[0] + 3464u);
    g.cycles(7);
    li(c, a1, 6u);
    co_await g.invoke(0x002BC230u, 0x002BC438u);
    c.r[v0].d[0] = 0ull;
    g.cycles(7);
    co_return c.r[v0].d[0];
}

// FUN_002B8308: a0 = objeto (v1). Llama a FUN_002B9178 con a0 = palabra en 0x003E0280+220, a1 = objeto+32 y
// a2 = palabra en objeto+20; suma esa palabra a la palabra en 0x003E0280+220 y, si la palabra en objeto+24 es 0,
// borra el bit 2 de la palabra en 0x003E0280. Retorna v0.
Task FUN_002B8308(Guest &g) {
    Cpu &c = *g.c;
    const std::uint32_t tabla = 0x003E0000u + 640u;
    c.r[v1].d[0] = c.r[a0].d[0];
    li(c, v0, 0x003E0000u);
    li(c, a1, c.r[v1].w[0] + 32u);
    li(c, a0, g.read32(tabla + 220u));
    const std::uint64_t cantidad = word(g.read32(c.r[v1].w[0] + 20u));
    const std::uint64_t bandera = word(g.read32(c.r[v1].w[0] + 24u));
    g.cycles(14);
    c.r[a2].d[0] = cantidad;
    co_await g.invoke(0x002B9178u, 0x002B8340u);
    li(c, v0, g.read32(tabla + 220u));
    li(c, v0, c.r[v0].w[0] + static_cast<std::uint32_t>(cantidad));
    g.cycles(4);
    g.write32(tabla + 220u, c.r[v0].w[0]);
    if (bandera == 0ull) {
        li(c, v0, g.read32(tabla));
        li(c, v1, 0u - 5u);
        c.r[v0].d[0] = c.r[v0].d[0] & c.r[v1].d[0];
        g.write32(tabla, c.r[v0].w[0]);
        g.cycles(4);
    }
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_002B8418: recorre la lista que empieza en la palabra en 0x003E0000+640+264 (siguiente nodo en la palabra en
// nodo+4) y llama a FUN_0010F390 con a0 = palabra en nodo. Luego, con base = 0x003E0000+640, escribe 0 en base+264;
// si la palabra en base+284 no es 0 llama a esa direccion con a0 = 0, a1 = 0, a2 = palabra en base+288 y escribe 0
// en base+284.
Task FUN_002B8418(Guest &g) {
    Cpu &c = *g.c;
    std::uint64_t nodo;
    const std::uint32_t base = 0x003E0000u + 640u;
    li(c, v0, base);
    nodo = word(g.read32(c.r[v0].w[0] + 264u));
    g.cycles(9);
    if (nodo != 0ull) {
        g.cycles(1);
        bool repetir;
        do {
            g.cycles(2);
            li(c, a0, g.read32(static_cast<std::uint32_t>(nodo)));
            co_await g.invoke(0x0010F390u, 0x002B8448u);
            nodo = word(g.read32(static_cast<std::uint32_t>(nodo) + 4u));
            g.cycles(3);
            repetir = nodo != 0ull;
            if (repetir) {
                co_await g.loop(0x002B8440u);
            }
        } while (repetir);
        nodo = word(base);
        g.cycles(1);
    } else {
        nodo = word(base);
    }
    li(c, v0, g.read32(static_cast<std::uint32_t>(nodo) + 284u));
    g.cycles(3);
    const bool sin_funcion = c.r[v0].d[0] == 0ull;
    g.write32(static_cast<std::uint32_t>(nodo) + 264u, 0u);
    if (!sin_funcion) {
        li(c, a2, g.read32(static_cast<std::uint32_t>(nodo) + 288u));
        c.r[a0].d[0] = 0ull;
        g.cycles(4);
        const std::uint32_t destino = c.r[v0].w[0];
        c.r[a1].d[0] = 0ull;
        co_await g.invoke(destino, 0x002B8474u);
        g.write32(static_cast<std::uint32_t>(nodo) + 284u, 0u);
        g.cycles(1);
    }
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_002B8288: a0 = objeto. Copia la palabra en objeto+28 a la palabra en 0x003E0280+20. Si la palabra en objeto+4 es
// negativa llama a FUN_00111688 con a0 = 0x00470000+856 y a1 = 0x04050000|9984. Si no, hace OR 2 a la palabra en
// 0x003E0280, copia la palabra en objeto+16 a 0x003E0280+8 y las medias palabras en objeto+26 (con signo) y objeto+24 a
// 0x003E0280+18 y +16. Luego llama a FUN_0010F480 con a0 = palabra en 0x003E0280+184 y retorna v0.
Task FUN_002B8288(Guest &g) {
    Cpu &c = *g.c;
    li(c, a1, 0x003E0000u + 640u);
    li(c, v1, g.read32(c.r[a0].w[0] + 28u));
    g.write32(c.r[a1].w[0] + 20u, c.r[v1].w[0]);
    li(c, v0, g.read32(c.r[a0].w[0] + 4u));
    g.cycles(10);
    if (c.r[v0].sd[0] < 0) {
        li(c, a1, 0x04050000u);
        li(c, a0, 0x00470000u + 856u);
        g.cycles(4);
        c.r[a1].d[0] = c.r[a1].d[0] | 9984ull;
        co_await g.invoke(0x00111688u, 0x002B82E8u);
    } else {
        li(c, v0, g.read32(c.r[a1].w[0]));
        c.r[v0].d[0] = c.r[v0].d[0] | 2ull;
        g.write32(c.r[a1].w[0], c.r[v0].w[0]);
        li(c, v1, g.read32(c.r[a0].w[0] + 16u));
        g.write32(c.r[a1].w[0] + 8u, c.r[v1].w[0]);
        c.r[v0].sd[0] = static_cast<std::int16_t>(g.read16(c.r[a0].w[0] + 26u));
        c.r[v1].d[0] = g.read16(c.r[a0].w[0] + 24u);
        g.write16(c.r[a1].w[0] + 18u, static_cast<std::uint16_t>(c.r[v0].w[0]));
        g.cycles(10);
        g.write16(c.r[a1].w[0] + 16u, static_cast<std::uint16_t>(c.r[v1].w[0]));
    }
    li(c, v0, 0x003E0000u + 640u);
    g.cycles(3);
    li(c, a0, g.read32(c.r[v0].w[0] + 184u));
    co_await g.invoke(0x0010F480u, 0x002B82F4u);
    g.cycles(4);
    co_return c.r[v0].d[0];
}

// FUN_002B8FA8: sin argumentos; retorna v0.
// Llama ee_disable_interrupts_001184A0 y recorre la lista que empieza en la palabra en 0x003E0280+204 (palabra en nodo+0 = siguiente,
// palabra en nodo+4 = inicio), quedandose con el mayor de (siguiente - inicio) & -64. Al final compara con la palabra
// en 0x003E0280+208 menos la palabra en el ultimo nodo+4 (& -64), llama ee_enable_interrupts_001184F8 y retorna el mayor.
Task FUN_002B8FA8(Guest &g) {
    Cpu &c = *g.c;
    std::uint64_t mayor = 0ull;
    g.cycles(5);
    co_await g.invoke(0x001184A0u, 0x002B8FBCu);
    c.r[t0].sd[0] = static_cast<std::int32_t>(0x003E0000u);
    li(c, v0, c.r[t0].w[0] + 640u);
    li(c, a2, g.read32((c.r[v0].w[0] + 204u)));
    li(c, a1, g.read32((c.r[a2].w[0])));
    g.cycles(6);
    const bool lista_vacia = c.r[a1].d[0] == 0ull;
    li(c, v1, c.r[t0].w[0] + 640u);
    if (!lista_vacia) {
        li(c, a3, 0u - 64u);
        g.cycles(1);
        bool repetir;
        do {
            li(c, v0, g.read32((c.r[a2].w[0] + 4u)));
            c.r[a2].d[0] = c.r[a1].d[0];
            li(c, v1, g.read32((c.r[a2].w[0])));
            li(c, v0, c.r[a1].w[0] - c.r[v0].w[0]);
            c.r[a0].d[0] = c.r[v0].d[0] & c.r[a3].d[0];
            c.r[a1].d[0] = c.r[v1].d[0];
            c.r[v0].d[0] = static_cast<std::int64_t>(mayor) < c.r[a0].sd[0] ? 1ull : 0ull;
            g.cycles(9);
            repetir = c.r[v1].d[0] != 0ull;
            if (c.r[v0].d[0] != 0) mayor = c.r[a0].d[0];
            if (repetir) { co_await g.loop(0x002B8FD8u); }
        } while (repetir);
        li(c, v1, c.r[t0].w[0] + 640u);
        g.cycles(1);
    }
    li(c, a1, g.read32((c.r[a2].w[0] + 4u)));
    li(c, v0, g.read32((c.r[v1].w[0] + 208u)));
    li(c, a0, 0u - 64u);
    li(c, v0, c.r[v0].w[0] - c.r[a1].w[0]);
    c.r[a0].d[0] = c.r[v0].d[0] & c.r[a0].d[0];
    c.r[v1].d[0] = static_cast<std::int64_t>(mayor) < c.r[a0].sd[0] ? 1ull : 0ull;
    g.cycles(8);
    if (c.r[v1].d[0] != 0) mayor = c.r[a0].d[0];
    co_await g.invoke(0x001184F8u, 0x002B9020u);
    c.r[v0].d[0] = mayor;
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_002B8940: a0 = objeto. Llama a ee_disable_interrupts_001184A0, lee la palabra en 0x003E0000+640+32 (contador), la
// incrementa (si el nuevo valor es mayor que 0x7FFFFFFE guarda 1) y recuerda el valor leido. Si la palabra en
// 0x003E0000+640+252 es 0 guarda objeto ahi, llama a ee_enable_interrupts_001184F8 y a FUN_002B89F8; si no, recorre la
// lista por la palabra en +48 de cada nodo hasta el ultimo, guarda objeto en esa palabra y llama a
// ee_enable_interrupts_001184F8. Retorna el valor leido del contador.
Task FUN_002B8940(Guest &g) {
    Cpu &c = *g.c;
    std::uint64_t contador;
    const std::uint64_t objeto = c.r[a0].d[0];
    g.cycles(6);
    co_await g.invoke(0x001184A0u, 0x002B8958u);
    c.r[v1].sd[0] = static_cast<std::int32_t>(0x003E0000u);
    c.r[v0].sd[0] = static_cast<std::int32_t>(0x7FFF0000u);
    li(c, a1, c.r[v1].w[0] + 640u);
    c.r[v0].d[0] = c.r[v0].d[0] | 65534ull;
    li(c, a0, c.r[a1].w[0] + 32u);
    contador = word(g.read32(c.r[a0].w[0]));
    li(c, v1, static_cast<std::uint32_t>(contador) + 1u);
    c.r[v0].d[0] = c.r[v0].sd[0] < c.r[v1].sd[0] ? 1ull : 0ull;
    g.cycles(10);
    const bool sin_desborde = c.r[v0].d[0] == 0ull;
    g.write32(c.r[a0].w[0], c.r[v1].w[0]);
    if (!sin_desborde) {
        li(c, v0, 1u);
        g.write32(c.r[a0].w[0], c.r[v0].w[0]);
        g.cycles(2);
    }
    li(c, v0, g.read32(c.r[a1].w[0] + 252u));
    g.cycles(3);
    const bool lista_vacia = c.r[v0].d[0] == 0ull;
    c.r[a0].d[0] = c.r[v0].d[0];
    if (!lista_vacia) {
        g.cycles(2);
        li(c, v1, c.r[a1].w[0] + 252u);
        if (c.r[a0].d[0] != 0ull) {
            g.cycles(1);
            bool repetir;
            do {
                li(c, v1, c.r[a0].w[0] + 48u);
                li(c, v0, g.read32(c.r[v1].w[0]));
                g.cycles(7);
                repetir = c.r[v0].d[0] != 0ull;
                c.r[a0].d[0] = c.r[v0].d[0];
                if (repetir) {
                    co_await g.loop(0x002B89A0u);
                }
            } while (repetir);
        }
        g.cycles(2);
        g.write32(c.r[v1].w[0], static_cast<std::uint32_t>(objeto));
        co_await g.invoke(0x001184F8u, 0x002B89C4u);
        g.cycles(2);
        c.r[v0].d[0] = contador;
        g.cycles(5);
        co_return c.r[v0].d[0];
    }
    g.cycles(2);
    g.write32(c.r[a1].w[0] + 252u, static_cast<std::uint32_t>(objeto));
    co_await g.invoke(0x001184F8u, 0x002B89D8u);
    g.cycles(2);
    co_await g.invoke(0x002B89F8u, 0x002B89E0u);
    c.r[v0].d[0] = contador;
    g.cycles(1);
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_002B8868: a0 = origen (s0), a1 = valor4 (s1), a2 = valor8 (s2); retorna v0.
// Llama FUN_002B8B88. Si devuelve 0 llama FUN_00111688 (a0 = 0x00470000+1080, a1 = 16 bits con signo en origen) y
// retorna 0-255. Si no, con el nodo devuelto copia 32 bytes de origen a nodo+16 (4 pares ldl/ldr y sdl/sdr), escribe
// valor4 en nodo+4, valor8 en nodo+8 y 0 en nodo+48, y llama FUN_002B8940. Si el bit 8 de la palabra en
// 0x003E0280 no es 0 llama FUN_002B7CA0 con a0 = 1. Retorna el valor de FUN_002B8940.
Task FUN_002B8868(Guest &g) {
    Cpu &c = *g.c;
    std::uint64_t resultado;
    const std::uint64_t origen = c.r[a0].d[0];
    const std::uint64_t valor4 = c.r[a1].d[0];
    g.cycles(9);
    const std::uint64_t valor8 = c.r[a2].d[0];
    co_await g.invoke(0x002B8B88u, 0x002B888Cu);
    g.cycles(2);
    const bool hay_nodo = c.r[v0].d[0] != 0ull;
    c.r[a0].d[0] = c.r[v0].d[0];
    if (!hay_nodo) {
        c.r[a1].sd[0] = static_cast<std::int16_t>(g.read16((static_cast<std::uint32_t>(origen))));
        c.r[a0].sd[0] = static_cast<std::int32_t>(0x00470000u);
        g.cycles(4);
        li(c, a0, c.r[a0].w[0] + 1080u);
        co_await g.invoke(0x00111688u, 0x002B88A4u);
        g.cycles(2);
        li(c, v0, 0u - 255u);
        g.cycles(6);
        co_return c.r[v0].d[0];
    }
    ldl(c.r[v1], (static_cast<std::uint32_t>(origen) + 7u));
    ldr(c.r[v1], (static_cast<std::uint32_t>(origen)));
    ldl(c.r[a1], (static_cast<std::uint32_t>(origen) + 15u));
    ldr(c.r[a1], (static_cast<std::uint32_t>(origen) + 8u));
    ldl(c.r[a2], (static_cast<std::uint32_t>(origen) + 23u));
    ldr(c.r[a2], (static_cast<std::uint32_t>(origen) + 16u));
    ldl(c.r[a3], (static_cast<std::uint32_t>(origen) + 31u));
    ldr(c.r[a3], (static_cast<std::uint32_t>(origen) + 24u));
    sdl(c.r[v1], (c.r[v0].w[0] + 23u));
    sdr(c.r[v1], (c.r[v0].w[0] + 16u));
    sdl(c.r[a1], (c.r[v0].w[0] + 31u));
    sdr(c.r[a1], (c.r[v0].w[0] + 24u));
    sdl(c.r[a2], (c.r[v0].w[0] + 39u));
    sdr(c.r[a2], (c.r[v0].w[0] + 32u));
    sdl(c.r[a3], (c.r[v0].w[0] + 47u));
    sdr(c.r[a3], (c.r[v0].w[0] + 40u));
    g.write32((c.r[v0].w[0] + 4u), static_cast<std::uint32_t>(valor4));
    g.write32((c.r[v0].w[0] + 8u), static_cast<std::uint32_t>(valor8));
    g.cycles(20);
    g.write32((c.r[v0].w[0] + 48u), 0u);
    co_await g.invoke(0x002B8940u, 0x002B8900u);
    c.r[v1].sd[0] = static_cast<std::int32_t>(0x003E0000u);
    resultado = c.r[v0].d[0];
    li(c, v0, g.read32((c.r[v1].w[0] + 640u)));
    c.r[v0].d[0] = c.r[v0].d[0] & 256ull;
    g.cycles(6);
    const bool sin_bit8 = c.r[v0].d[0] == 0ull;
    li(c, a0, 1u);
    if (!sin_bit8) {
        g.cycles(2);
        co_await g.invoke(0x002B7CA0u, 0x002B8920u);
    }
    c.r[v0].d[0] = resultado;
    g.cycles(1);
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_002B8CE0: a0 = tamano (t0), a1 = valor para bloque+12. Parte de nodo = palabra en (0x003E0280+204) y de
// a3 = ((tamano+63)&-64)+64. Bucle: a2 = palabra en nodo+0; si es 0 termina; bloque = palabra en nodo+4; si
// (a2 - bloque) no es menor que a3 (con signo) sale a la parte de escritura; si no, nodo = a2. Si termina por a2 = 0:
// bloque = palabra en nodo+4 y si (palabra en 0x003E0280+208 - bloque) es menor que a3 retorna 0. Escritura: bloque =
// (bloque+63)&-64; datos = bloque+64; +12 = a1, byte +8 = 2, +4 = datos+tamano, +0 = 0, byte +9 = 0; llama a
// FUN_002B9258 (a0 = datos, a1 = tamano); luego bloque+0 = palabra en nodo+0, palabra en nodo+0 = bloque; retorna
// datos.
Task FUN_002B8CE0(Guest &g) {
    Cpu &c = *g.c;
    std::uint64_t nodo = c.r[s2].d[0];
    std::uint64_t bloque = c.r[s0].d[0];
    std::uint64_t datos = c.r[s1].d[0];
    bool hay_hueco = false;
    c.r[t0].d[0] = c.r[a0].d[0];
    li(c, t1, 0x003E0000u);
    li(c, v0, c.r[t0].w[0] + 63u);
    li(c, v1, 0u - 64u);
    li(c, a0, c.r[t1].w[0] + 640u);
    c.r[v0].d[0] = c.r[v0].d[0] & c.r[v1].d[0];
    nodo = word(g.read32(c.r[a0].w[0] + 204u));
    li(c, a3, c.r[v0].w[0] + 64u);
    g.cycles(14);
    for (;;) {
        li(c, a2, g.read32(static_cast<std::uint32_t>(nodo)));
        g.cycles(3);
        li(c, v0, c.r[t1].w[0] + 640u);
        if (c.r[a2].d[0] == 0ull) {
            break;
        }
        bloque = word(g.read32(static_cast<std::uint32_t>(nodo) + 4u));
        li(c, v1, c.r[a2].w[0] - static_cast<std::uint32_t>(bloque));
        c.r[v0].d[0] = c.r[v1].sd[0] < c.r[a3].sd[0] ? 1ull : 0ull;
        g.cycles(5);
        const bool cabe = c.r[v0].d[0] == 0ull;
        li(c, v0, 0u - 64u);
        if (cabe) {
            hay_hueco = true;
            break;
        }
        g.cycles(3);
        nodo = c.r[a2].d[0];
        co_await g.loop(0x002B8D18u);
    }
    if (!hay_hueco) {
        bloque = word(g.read32(static_cast<std::uint32_t>(nodo) + 4u));
        li(c, a0, g.read32(c.r[v0].w[0] + 208u));
        li(c, v1, c.r[a0].w[0] - static_cast<std::uint32_t>(bloque));
        c.r[v1].d[0] = c.r[v1].sd[0] < c.r[a3].sd[0] ? 1ull : 0ull;
        g.cycles(6);
        c.r[v0].d[0] = 0ull;
        if (c.r[v1].d[0] != 0ull) {
            g.cycles(6);
            co_return c.r[v0].d[0];
        }
        li(c, v0, 0u - 64u);
        g.cycles(1);
    }
    bloque = word(static_cast<std::uint32_t>(bloque) + 63u);
    bloque = bloque & c.r[v0].d[0];
    li(c, v1, 2u);
    datos = word(static_cast<std::uint32_t>(bloque) + 64u);
    g.write32(static_cast<std::uint32_t>(bloque) + 12u, c.r[a1].w[0]);
    li(c, v0, static_cast<std::uint32_t>(datos) + c.r[t0].w[0]);
    g.write8(static_cast<std::uint32_t>(bloque) + 8u, static_cast<std::uint8_t>(c.r[v1].w[0]));
    g.write32(static_cast<std::uint32_t>(bloque) + 4u, c.r[v0].w[0]);
    c.r[a1].d[0] = c.r[t0].d[0];
    g.write32(static_cast<std::uint32_t>(bloque), 0u);
    c.r[a0].d[0] = datos;
    g.cycles(13);
    g.write8(static_cast<std::uint32_t>(bloque) + 9u, static_cast<std::uint8_t>(0u));
    co_await g.invoke(0x002B9258u, 0x002B8D98u);
    li(c, v1, g.read32(static_cast<std::uint32_t>(nodo)));
    c.r[v0].d[0] = datos;
    g.write32(static_cast<std::uint32_t>(bloque), c.r[v1].w[0]);
    g.write32(static_cast<std::uint32_t>(nodo), static_cast<std::uint32_t>(bloque));
    g.cycles(4);
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_002B9098: a0 = destino, a1 = origen, a2 = cantidad. Si destino & 7 no es 0 llama a FUN_00125FC8 con
// a0 = 0x00470000+1184 y a1 = destino; si origen & 7 no es 0, con a0 = 0x00470000+1232 y a1 = origen. Mientras la
// cantidad sea 32 o mas copia bloques de 32 bytes con ld64/st64 (a1, a0, v0, v1) restando 32. Luego, si queda cantidad,
// copia byte a byte (read8/write8) hasta agotarla. Retorna v0 como queda.
Task FUN_002B9098(Guest &g) {
    Cpu &c = *g.c;
    const std::uint64_t destino = c.r[a0].d[0];
    const std::uint64_t origen = c.r[a1].d[0];
    std::uint64_t restante = c.r[a2].d[0];
    c.r[v0].d[0] = destino & 7ull;
    g.cycles(10);
    if (c.r[v0].d[0] != 0ull) {
        li(c, a0, 0x00470000u);
        c.r[a1].d[0] = destino;
        g.cycles(4);
        li(c, a0, c.r[a0].w[0] + 1184u);
        co_await g.invoke(0x00125FC8u, 0x002B90D0u);
    }
    c.r[v0].d[0] = origen & 7ull;
    g.cycles(3);
    c.r[a1].d[0] = origen;
    if (c.r[v0].d[0] != 0ull) {
        li(c, a0, 0x00470000u);
        g.cycles(3);
        li(c, a0, c.r[a0].w[0] + 1232u);
        co_await g.invoke(0x00125FC8u, 0x002B90E8u);
    }
    c.r[v0].d[0] = static_cast<std::int64_t>(restante) < 32ll ? 1ull : 0ull;
    c.r[t0].d[0] = destino;
    g.cycles(4);
    c.r[a3].d[0] = origen;
    if (c.r[v0].d[0] == 0ull) {
        bool repetir;
        do {
            c.r[a1].d[0] = ld64(c.r[a3].w[0]);
            restante = word(static_cast<std::uint32_t>(restante) - 32u);
            c.r[a0].d[0] = ld64(c.r[a3].w[0] + 8u);
            c.r[a2].d[0] = static_cast<std::int64_t>(restante) < 32ll ? 1ull : 0ull;
            c.r[v0].d[0] = ld64(c.r[a3].w[0] + 16u);
            c.r[v1].d[0] = ld64(c.r[a3].w[0] + 24u);
            li(c, a3, c.r[a3].w[0] + 32u);
            st64(c.r[t0].w[0], c.r[a1].d[0]);
            st64(c.r[t0].w[0] + 8u, c.r[a0].d[0]);
            st64(c.r[t0].w[0] + 16u, c.r[v0].d[0]);
            st64(c.r[t0].w[0] + 24u, c.r[v1].d[0]);
            g.cycles(13);
            repetir = c.r[a2].d[0] == 0ull;
            li(c, t0, c.r[t0].w[0] + 32u);
            if (repetir) {
                co_await g.loop(0x002B90F8u);
            }
        } while (repetir);
    }
    g.cycles(2);
    if (restante != 0ull) {
        c.r[a1].d[0] = c.r[a3].d[0];
        c.r[a0].d[0] = c.r[t0].d[0];
        g.cycles(3);
        bool repetir;
        do {
            c.r[v0].d[0] = g.read8(c.r[a1].w[0]);
            li(c, a1, c.r[a1].w[0] + 1u);
            restante = word(static_cast<std::uint32_t>(restante) - 1u);
            g.write8(c.r[a0].w[0], static_cast<std::uint8_t>(c.r[v0].w[0]));
            g.cycles(7);
            repetir = restante != 0ull;
            li(c, a0, c.r[a0].w[0] + 1u);
            if (repetir) {
                co_await g.loop(0x002B9140u);
            }
        } while (repetir);
        g.cycles(1);
    }
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_002B9178: a0 = destino, a1 = origen, a2 = cantidad de bytes. Si a0 o a1 tienen alguno de los 2 bits bajos
// activos llama a FUN_00125FC8 (a0 = 0x00470000+1184 y a1 = destino; o a0 = 0x00470000+1232 y a1 = origen).
// Copia bloques de 16 bytes (4 palabras) mientras queden 16 o mas, y luego byte a byte lo que reste. Retorna v0 como
// lo dejo la ultima operacion.
Task FUN_002B9178(Guest &g) {
    Cpu &c = *g.c;
    std::uint64_t restante = c.r[a2].d[0];
    const std::uint64_t destino = c.r[a0].d[0];
    const std::uint64_t origen = c.r[a1].d[0];
    c.r[v0].d[0] = destino & 3ull;
    g.cycles(10);
    if (c.r[v0].d[0] != 0ull) {
        c.r[a0].sd[0] = static_cast<std::int32_t>(0x00470000u);
        c.r[a1].d[0] = destino;
        g.cycles(4);
        li(c, a0, c.r[a0].w[0] + 1184u);
        co_await g.invoke(0x00125FC8u, 0x002B91B0u);
    }
    c.r[v0].d[0] = origen & 3ull;
    g.cycles(3);
    c.r[a1].d[0] = origen;
    if (c.r[v0].d[0] != 0ull) {
        c.r[a0].sd[0] = static_cast<std::int32_t>(0x00470000u);
        g.cycles(3);
        li(c, a0, c.r[a0].w[0] + 1232u);
        co_await g.invoke(0x00125FC8u, 0x002B91C8u);
    }
    c.r[v0].d[0] = static_cast<std::int64_t>(restante) < 16ll ? 1ull : 0ull;
    c.r[t0].d[0] = destino;
    g.cycles(4);
    c.r[a3].d[0] = origen;
    if (c.r[v0].d[0] == 0ull) {
        bool repetir;
        do {
            li(c, a1, g.read32(c.r[a3].w[0]));
            restante = word(static_cast<std::uint32_t>(restante) - 16u);
            li(c, a0, g.read32(c.r[a3].w[0] + 4u));
            c.r[a2].d[0] = static_cast<std::int64_t>(restante) < 16ll ? 1ull : 0ull;
            li(c, v0, g.read32(c.r[a3].w[0] + 8u));
            li(c, v1, g.read32(c.r[a3].w[0] + 12u));
            li(c, a3, c.r[a3].w[0] + 16u);
            g.write32(c.r[t0].w[0], c.r[a1].w[0]);
            g.write32(c.r[t0].w[0] + 4u, c.r[a0].w[0]);
            g.write32(c.r[t0].w[0] + 8u, c.r[v0].w[0]);
            g.write32(c.r[t0].w[0] + 12u, c.r[v1].w[0]);
            g.cycles(13);
            repetir = c.r[a2].d[0] == 0ull;
            li(c, t0, c.r[t0].w[0] + 16u);
            if (repetir) {
                co_await g.loop(0x002B91D8u);
            }
        } while (repetir);
    }
    g.cycles(2);
    if (restante != 0ull) {
        c.r[a1].d[0] = c.r[a3].d[0];
        c.r[a0].d[0] = c.r[t0].d[0];
        g.cycles(3);
        bool repetir;
        do {
            c.r[v0].d[0] = g.read8(c.r[a1].w[0]);
            li(c, a1, c.r[a1].w[0] + 1u);
            restante = word(static_cast<std::uint32_t>(restante) - 1u);
            g.write8(c.r[a0].w[0], static_cast<std::uint8_t>(c.r[v0].w[0]));
            g.cycles(7);
            repetir = restante != 0ull;
            li(c, a0, c.r[a0].w[0] + 1u);
            if (repetir) {
                co_await g.loop(0x002B9220u);
            }
        } while (repetir);
        g.cycles(1);
    }
    g.cycles(5);
    co_return c.r[v0].d[0];
}

// FUN_002B8E08: a0 = tamano (a3), a1 = valor (t1); retorna v0.
// Recorre desde la palabra en 0x003E0280+204 la lista de nodos (palabra en nodo+0 = siguiente, palabra en nodo+4 =
// inicio) con n = (tamano+63 & -64)+64. Solo sale del bucle cuando el siguiente es 0. Si (siguiente - inicio) no es
// menor que n (con signo) recuerda ese nodo y su inicio y sigue; al final, si (palabra en 0x003E0280+208 - inicio) no
// es menor que n tambien recuerda el ultimo nodo. Si no guardo nodo retorna 0. Si lo guardo, escribe
// en el bloque alineado a 64 una cabecera (18 en el byte +8, 0 en el byte +9, 0 en +0, valor en +12, fin en +4), llama
// FUN_002B9258, copia en bloque+0 la palabra en nodo+0 y escribe el bloque en nodo+0.
Task FUN_002B8E08(Guest &g) {
    Cpu &c = *g.c;
    std::uint64_t bloque_ini = 0ull;
    std::uint64_t bloque_fin;
    std::uint64_t nodo = 0ull;
    c.r[a3].d[0] = c.r[a0].d[0];
    c.r[v0].sd[0] = static_cast<std::int32_t>(0x003E0000u);
    li(c, v0, c.r[v0].w[0] + 640u);
    li(c, v1, c.r[a3].w[0] + 63u);
    li(c, a0, 0u - 64u);
    c.r[v1].d[0] = c.r[v1].d[0] & c.r[a0].d[0];
    li(c, a2, g.read32((c.r[v0].w[0] + 204u)));
    c.r[t1].d[0] = c.r[a1].d[0];
    li(c, a1, c.r[v1].w[0] + 64u);
    c.r[t0].d[0] = c.r[v0].d[0];
    g.cycles(18);
    for (;;) {
        li(c, a0, g.read32((c.r[a2].w[0])));
        g.cycles(3);
        const bool hay_siguiente = c.r[a0].d[0] != 0ull;
        li(c, v0, g.read32((c.r[a2].w[0] + 4u)));
        if (!hay_siguiente) {
            li(c, a0, g.read32((c.r[t0].w[0] + 208u)));
            li(c, v1, c.r[a0].w[0] - c.r[v0].w[0]);
            c.r[v1].d[0] = c.r[v1].sd[0] < c.r[a1].sd[0] ? 1ull : 0ull;
            g.cycles(5);
            if (c.r[v1].d[0] != 0ull) { break; }
            nodo = c.r[a2].d[0];
            g.cycles(3);
            bloque_ini = c.r[a0].d[0];
            break;
        }
        li(c, v1, c.r[a0].w[0] - c.r[v0].w[0]);
        c.r[v1].d[0] = c.r[v1].sd[0] < c.r[a1].sd[0] ? 1ull : 0ull;
        g.cycles(4);
        if (c.r[v1].d[0] == 0ull) {
            bloque_ini = c.r[a0].d[0];
            nodo = c.r[a2].d[0];
            g.cycles(4);
        }
        c.r[a2].d[0] = c.r[a0].d[0];
        co_await g.loop(0x002B8E50u);
    }
    g.cycles(2);
    const bool sin_nodo = nodo == 0ull;
    c.r[v0].d[0] = 0ull;
    if (!sin_nodo) {
        bloque_ini = word(static_cast<std::uint32_t>(bloque_ini) - c.r[a1].w[0]);
        c.r[a1].d[0] = c.r[a3].d[0];
        li(c, v0, 0u - 64u);
        bloque_ini = word(static_cast<std::uint32_t>(bloque_ini) + 63u);
        bloque_ini = bloque_ini & c.r[v0].d[0];
        li(c, v1, 18u);
        bloque_fin = word(static_cast<std::uint32_t>(bloque_ini) + 64u);
        g.write8((static_cast<std::uint32_t>(bloque_ini) + 8u), static_cast<std::uint8_t>(c.r[v1].w[0]));
        li(c, v0, static_cast<std::uint32_t>(bloque_fin) + c.r[a3].w[0]);
        g.write32((static_cast<std::uint32_t>(bloque_ini) + 12u), c.r[t1].w[0]);
        g.write32((static_cast<std::uint32_t>(bloque_ini) + 4u), c.r[v0].w[0]);
        c.r[a0].d[0] = bloque_fin;
        g.write32((static_cast<std::uint32_t>(bloque_ini)), 0u);
        g.cycles(15);
        g.write8((static_cast<std::uint32_t>(bloque_ini) + 9u), static_cast<std::uint8_t>(0u));
        co_await g.invoke(0x002B9258u, 0x002B8EE4u);
        li(c, v1, g.read32((static_cast<std::uint32_t>(nodo))));
        c.r[v0].d[0] = bloque_fin;
        g.write32((static_cast<std::uint32_t>(bloque_ini)), c.r[v1].w[0]);
        g.write32((static_cast<std::uint32_t>(nodo)), static_cast<std::uint32_t>(bloque_ini));
        g.cycles(4);
    }
    g.cycles(6);
    co_return c.r[v0].d[0];
}

// FUN_002BC598: a0 = objeto, a1, a2, a3 = parametros 1, 2, 3 (se copian a variables locales). Recorre la tabla de
// 16 entradas de 260 bytes en 0x003E0D80 hasta la primera cuya media palabra en entrada+0 es 0 (a1 = indice; si no hay
// ninguna retorna 0). Con la entrada: libc_memset_00124DC0 (a1 = 0, a2 = 260), escribe 1 en la media palabra en
// entrada+0, llama a FUN_002D05D8 y guarda v0 en la palabra en entrada+8. Si v0 es 0 llama a FUN_002BC6B8
// (a0 = entrada) y retorna 0.
// Si no, escribe en la entrada las palabras +120 = 0x002C0000-15088, +56 = objeto, +60, +64, +68 = parametros 1, 2, 3,
// +128 = 0x002C0000-15040, +124 = entrada y +132 = entrada, llama a FUN_002BC560 (a0 = entrada) y retorna la entrada.
Task FUN_002BC598(Guest &g) {
    Cpu &c = *g.c;
    std::uint64_t entrada = c.r[s0].d[0];
    const std::uint64_t parametro2 = c.r[a2].d[0];
    const std::uint64_t parametro3 = c.r[a3].d[0];
    const std::uint64_t parametro1 = c.r[a1].d[0];
    const std::uint64_t objeto = c.r[a0].d[0];
    li(c, t0, 0x003E0000u);
    li(c, v1, 0x003E0000u + 3456u);
    c.r[v0].sd[0] = static_cast<std::int16_t>(g.read16(c.r[v1].w[0]));
    g.cycles(16);
    c.r[a1].d[0] = 0ull;
    if (c.r[v0].d[0] != 0ull) {
        li(c, a1, 1u);
        g.cycles(2);
        for (;;) {
            c.r[v0].d[0] = c.r[a1].sd[0] < 16ll ? 1ull : 0ull;
            g.cycles(3);
            li(c, v1, c.r[v1].w[0] + 260u);
            if (c.r[v0].d[0] == 0ull) {
                break;
            }
            c.r[v0].sd[0] = static_cast<std::int16_t>(g.read16(c.r[v1].w[0]));
            g.cycles(6);
            if (c.r[v0].d[0] != 0ull) {
                li(c, a1, c.r[a1].w[0] + 1u);
                co_await g.loop(0x002BC5E0u);
                continue;
            }
            break;
        }
    }
    li(c, v1, 16u);
    g.cycles(3);
    c.r[v0].d[0] = 0ull;
    if (c.r[a1].d[0] != c.r[v1].d[0]) {
        const std::uint32_t desplazamiento = c.r[a1].w[0] * 260u;
        li(c, v0, desplazamiento);
        li(c, v1, 0x003E0000u + 3456u);
        c.r[a1].d[0] = 0ull;
        li(c, a2, 260u);
        entrada = word(desplazamiento + c.r[v1].w[0]);
        g.cycles(9);
        c.r[a0].d[0] = entrada;
        co_await g.invoke(0x00124DC0u, 0x002BC634u);
        li(c, v1, 1u);
        g.cycles(3);
        g.write16(static_cast<std::uint32_t>(entrada), static_cast<std::uint16_t>(c.r[v1].w[0]));
        co_await g.invoke(0x002D05D8u, 0x002BC640u);
        g.cycles(2);
        g.write32(static_cast<std::uint32_t>(entrada) + 8u, c.r[v0].w[0]);
        if (c.r[v0].d[0] == 0ull) {
            g.cycles(2);
            c.r[a0].d[0] = entrada;
            co_await g.invoke(0x002BC6B8u, 0x002BC650u);
            g.cycles(2);
            c.r[v0].d[0] = 0ull;
        } else {
            li(c, v0, 0x002C0000u - 15088u);
            li(c, v1, 0x002C0000u - 15040u);
            g.write32(static_cast<std::uint32_t>(entrada) + 120u, c.r[v0].w[0]);
            c.r[a0].d[0] = entrada;
            g.write32(static_cast<std::uint32_t>(entrada) + 56u, static_cast<std::uint32_t>(objeto));
            g.write32(static_cast<std::uint32_t>(entrada) + 60u, static_cast<std::uint32_t>(parametro1));
            g.write32(static_cast<std::uint32_t>(entrada) + 64u, static_cast<std::uint32_t>(parametro2));
            g.write32(static_cast<std::uint32_t>(entrada) + 68u, static_cast<std::uint32_t>(parametro3));
            g.write32(static_cast<std::uint32_t>(entrada) + 128u, c.r[v1].w[0]);
            g.write32(static_cast<std::uint32_t>(entrada) + 124u, static_cast<std::uint32_t>(entrada));
            g.cycles(14);
            g.write32(static_cast<std::uint32_t>(entrada) + 132u, static_cast<std::uint32_t>(entrada));
            co_await g.invoke(0x002BC560u, 0x002BC690u);
            c.r[v0].d[0] = entrada;
            g.cycles(1);
        }
    }
    g.cycles(8);
    co_return c.r[v0].d[0];
}

// FUN_002B8740: a0 = objeto (s2), a1 = origen (s1), a2 = valor24 (s3), a3 = valor28 (s4); retorna v0.
// Con la palabra en 0x003E0280+188 llama FUN_0010F4A0 y FUN_002B8B88. Si FUN_002B8B88 devuelve 0 llama
// FUN_00111688 (a0 = 0x00470000+1080) y retorna 0-255. Si no, con el nodo devuelto (a2): escribe valor24 en nodo+24 y,
// si origen no es 0, antes copia 32 bytes de origen a nodo+16 (4 pares ldl/ldr y sdl/sdr). Luego copia las palabras
// en 0x003E0280+276 y +280 a nodo+4 y +8, escribe en nodo+16 el 16 bits bajo de objeto, en nodo+28 valor28 y en nodo+48
// un 0, pone 0 en 0x003E0280+276 y +280 y llama FUN_002B8940. Si el bit 8 de la palabra en 0x003E0280 no es 0 llama
// FUN_002B7CA0 con a0 = 1. Llama FUN_0010F480 con la palabra en 0x003E0280+188 y retorna el valor de FUN_002B8940.
Task FUN_002B8740(Guest &g) {
    Cpu &c = *g.c;
    std::uint32_t estado;
    std::uint64_t origen;
    std::uint64_t resultado;
    c.r[v0].sd[0] = static_cast<std::int32_t>(0x003E0000u);
    estado = c.r[v0].w[0] + 640u;
    const std::uint64_t objeto = c.r[a0].d[0];
    li(c, a0, g.read32((estado + 188u)));
    origen = c.r[a1].d[0];
    const std::uint64_t valor24 = c.r[a2].d[0];
    g.cycles(15);
    const std::uint64_t valor28 = c.r[a3].d[0];
    co_await g.invoke(0x0010F4A0u, 0x002B877Cu);
    g.cycles(2);
    co_await g.invoke(0x002B8B88u, 0x002B8784u);
    c.r[a1].d[0] = objeto;
    c.r[a2].d[0] = c.r[v0].d[0];
    g.cycles(4);
    const bool sin_nodo = c.r[a2].d[0] == 0ull;
    c.r[a0].d[0] = c.r[a2].d[0];
    if (sin_nodo) {
        c.r[a0].sd[0] = static_cast<std::int32_t>(0x00470000u);
        g.cycles(3);
        li(c, a0, c.r[a0].w[0] + 1080u);
        co_await g.invoke(0x00111688u, 0x002B87A0u);
        g.cycles(2);
        li(c, v0, 0u - 255u);
    } else {
        g.cycles(2);
        if (origen == 0ull) {
            g.write32((c.r[a2].w[0] + 24u), static_cast<std::uint32_t>(valor24));
        } else {
            ldl(c.r[v0], (static_cast<std::uint32_t>(origen) + 7u));
            ldr(c.r[v0], (static_cast<std::uint32_t>(origen)));
            ldl(c.r[v1], (static_cast<std::uint32_t>(origen) + 15u));
            ldr(c.r[v1], (static_cast<std::uint32_t>(origen) + 8u));
            ldl(c.r[a1], (static_cast<std::uint32_t>(origen) + 23u));
            ldr(c.r[a1], (static_cast<std::uint32_t>(origen) + 16u));
            ldl(c.r[a3], (static_cast<std::uint32_t>(origen) + 31u));
            ldr(c.r[a3], (static_cast<std::uint32_t>(origen) + 24u));
            sdl(c.r[v0], (c.r[a2].w[0] + 23u));
            sdr(c.r[v0], (c.r[a2].w[0] + 16u));
            sdl(c.r[v1], (c.r[a2].w[0] + 31u));
            sdr(c.r[v1], (c.r[a2].w[0] + 24u));
            sdl(c.r[a1], (c.r[a2].w[0] + 39u));
            sdr(c.r[a1], (c.r[a2].w[0] + 32u));
            sdl(c.r[a3], (c.r[a2].w[0] + 47u));
            sdr(c.r[a3], (c.r[a2].w[0] + 40u));
            g.write32((c.r[a2].w[0] + 24u), static_cast<std::uint32_t>(valor24));
            g.cycles(17);
        }
        li(c, v1, g.read32((estado + 276u)));
        li(c, v0, g.read32((estado + 280u)));
        g.write32((c.r[a2].w[0] + 4u), c.r[v1].w[0]);
        g.write32((c.r[a2].w[0] + 8u), c.r[v0].w[0]);
        g.write16((c.r[a2].w[0] + 16u), static_cast<std::uint16_t>(static_cast<std::uint32_t>(objeto)));
        g.write32((c.r[a2].w[0] + 28u), static_cast<std::uint32_t>(valor28));
        g.write32((c.r[a2].w[0] + 48u), 0u);
        g.write32((estado + 276u), 0u);
        g.cycles(10);
        g.write32((estado + 280u), 0u);
        co_await g.invoke(0x002B8940u, 0x002B881Cu);
        resultado = c.r[v0].d[0];
        li(c, v0, g.read32((estado)));
        c.r[v0].d[0] = c.r[v0].d[0] & 256ull;
        g.cycles(5);
        const bool sin_bit8 = c.r[v0].d[0] == 0ull;
        li(c, a0, 1u);
        if (!sin_bit8) {
            g.cycles(2);
            co_await g.invoke(0x002B7CA0u, 0x002B8838u);
        }
        g.cycles(2);
        li(c, a0, g.read32((estado + 188u)));
        co_await g.invoke(0x0010F480u, 0x002B8840u);
        c.r[v0].d[0] = resultado;
        g.cycles(1);
    }
    g.cycles(8);
    co_return c.r[v0].d[0];
}

// FUN_002BA460: a0 = objeto (cuenta), a1 = tabla de 32 bits origen 1, a2 = tabla de 32 bits origen 2.
// Busca desde el indice 0 la primera entrada de 48 bytes (desde 0x003E0000+2104) cuyo byte con signo es 0
// (indice < 16). Si el indice es 16 retorna 0. Si no llama a FUN_002BE520, rellena la entrada elegida (byte +2 =
// objeto, copia las tablas en +4 y +12 hasta objeto elementos y escribe 0 en +20+4i, +28 = objeto, +32 = 44100, +40 y +36 = 0x3DCCCCCC,
// byte 0 = 1, byte +1 = 0, +44 = 0), llama a FUN_002BE538 y retorna la direccion de la entrada.
Task FUN_002BA460(Guest &g) {
    Cpu &c = *g.c;
    std::uint64_t indice = 0ull;
    const std::uint64_t objeto = c.r[a0].d[0];
    const std::uint64_t tabla_a1 = c.r[a1].d[0];
    const std::uint64_t tabla_a2 = c.r[a2].d[0];
    const std::uint32_t base = 0x003E0000u;
    li(c, v1, base + 2104u);
    c.r[v0].sd[0] = static_cast<std::int8_t>(g.read8(c.r[v1].w[0]));
    g.cycles(15);
    if (c.r[v0].d[0] != 0ull) {
        indice = 1ull;
        g.cycles(1);
        for (;;) {
            c.r[v0].d[0] = static_cast<std::int64_t>(indice) < 16ll ? 1ull : 0ull;
            g.cycles(3);
            const bool fin = c.r[v0].d[0] == 0ull;
            li(c, v1, c.r[v1].w[0] + 48u);
            if (fin) {
                break;
            }
            c.r[v0].sd[0] = static_cast<std::int8_t>(g.read8(c.r[v1].w[0]));
            g.cycles(6);
            if (c.r[v0].d[0] == 0ull) {
                break;
            }
            indice = word(static_cast<std::uint32_t>(indice) + 1u);
            co_await g.loop(0x002BA4A0u);
        }
    }
    li(c, v1, 16u);
    g.cycles(3);
    c.r[v0].d[0] = 0ull;
    if (indice != c.r[v1].d[0]) {
        g.cycles(2);
        co_await g.invoke(0x002BE520u, 0x002BA4D8u);
        li(c, v0, static_cast<std::uint32_t>(indice) << 1);
        li(c, v0, c.r[v0].w[0] + static_cast<std::uint32_t>(indice));
        li(c, v1, base + 2104u);
        li(c, v0, c.r[v0].w[0] << 4);
        c.r[t0].d[0] = 0ull;
        const std::uint64_t entrada = word(c.r[v0].w[0] + c.r[v1].w[0]);
        g.cycles(8);
        const bool sin_elementos = static_cast<std::int64_t>(objeto) <= 0;
        g.write8(static_cast<std::uint32_t>(entrada) + 2u,
                 static_cast<std::uint8_t>(static_cast<std::uint32_t>(objeto)));
        if (!sin_elementos) {
            li(c, t1, static_cast<std::uint32_t>(entrada) + 12u);
            li(c, a3, static_cast<std::uint32_t>(entrada) + 4u);
            g.cycles(2);
            bool repetir;
            do {
                li(c, v1, c.r[t0].w[0] << 2);
                li(c, t0, c.r[t0].w[0] + 1u);
                li(c, v0, c.r[v1].w[0] + static_cast<std::uint32_t>(tabla_a1));
                li(c, a2, c.r[v1].w[0] + static_cast<std::uint32_t>(tabla_a2));
                li(c, a0, g.read32(c.r[v0].w[0]));
                c.r[a1].d[0] = c.r[t0].sd[0] < static_cast<std::int64_t>(objeto) ? 1ull : 0ull;
                li(c, v1, c.r[t1].w[0] + c.r[v1].w[0]);
                g.write32(c.r[a3].w[0] + 16u, 0u);
                g.write32(c.r[a3].w[0], c.r[a0].w[0]);
                li(c, a3, c.r[a3].w[0] + 4u);
                li(c, v0, g.read32(c.r[a2].w[0]));
                g.cycles(13);
                repetir = c.r[a1].d[0] != 0ull;
                g.write32(c.r[v1].w[0], c.r[v0].w[0]);
                if (repetir) {
                    co_await g.loop(0x002BA500u);
                }
            } while (repetir);
        }
        c.f[0] = 0x3DCCCCCCu;
        c.r[v0].d[0] = 0ull | 44100ull;
        li(c, v1, 1u);
        g.write32(static_cast<std::uint32_t>(entrada) + 32u, c.r[v0].w[0]);
        g.write32(static_cast<std::uint32_t>(entrada) + 28u, static_cast<std::uint32_t>(objeto));
        g.write32(static_cast<std::uint32_t>(entrada) + 40u, c.f[0]);
        g.write8(static_cast<std::uint32_t>(entrada), static_cast<std::uint8_t>(c.r[v1].w[0]));
        g.write8(static_cast<std::uint32_t>(entrada) + 1u, static_cast<std::uint8_t>(0u));
        g.write32(static_cast<std::uint32_t>(entrada) + 44u, 0u);
        g.cycles(13);
        g.write32(static_cast<std::uint32_t>(entrada) + 36u, c.f[0]);
        co_await g.invoke(0x002BE538u, 0x002BA568u);
        c.r[v0].d[0] = entrada;
        g.cycles(1);
    }
    g.cycles(8);
    co_return c.r[v0].d[0];
}

}  // namespace
