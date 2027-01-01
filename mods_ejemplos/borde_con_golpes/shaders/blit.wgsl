// Ejemplo de último paso de la imagen: un borde oscuro que se tiñe con los golpes y con el Big Bang Attack.
// Es el mismo archivo para todos los dibujadores. Los primeros ocho números existen desde la v0.9; los demás valen con --renderer=native y con los
// otros llegan en 0, así que hay que escribirlos de modo que 0 no rompa nada.
struct Blit {
    width: u32, height: u32,          // la imagen del juego, en pixeles
    current: u32, previous: u32,      // donde empieza en `pixels` la imagen de ahora y la anterior
    blend: u32,                       // 0 a 256: cuanto entra de la anterior
    out_width: u32, out_height: u32,  // el tamaño con el que se muestra
    options: u32,                     // lo que eligio el jugador en Video: 1 bordes suaves, 2 filtro suave, 4 nitida
    time: f32,                        // segundos, contados por el juego
    improved: f32,                    // 1 con los graficos mejorados, 0 con el aspecto original (PS2 fiel)
    attack: f32,                      // 0 a 1: hay un Big Bang Attack en pantalla
    impact: f32,                      // 1 cuando un golpe acaba de sacar vida; baja a 0 en un tercio de segundo
    tint: vec4<f32>,                  // el color del Big Bang Attack (alfa 0: ninguno)
    stage: vec4<f32>,                 // el color de la niebla del escenario
    user: vec4<f32>,                  // "parametros" de config/graphics.json
    look: vec4<f32>,                  // bloom, contraste, saturacion y tonos pedidos
    fight: vec4<f32>,                 // vida de cada luchador (0 a 1) y su numero de personaje (255: nadie)
}
@group(0) @binding(0) var<storage, read> pixels: array<u32>;
@group(0) @binding(1) var<uniform> blit: Blit;

struct Out {
    @builtin(position) at: vec4<f32>,
    @location(0) uv: vec2<f32>,
}
@vertex fn vs(@builtin(vertex_index) i: u32) -> Out {
    let p = vec2<f32>(f32((i << 1u) & 2u), f32(i & 2u));
    return Out(vec4<f32>(p * 2.0 - 1.0, 0.0, 1.0), vec2<f32>(p.x, 1.0 - p.y));  // un triangulo que tapa toda la imagen
}

fn texel(p: vec2<i32>) -> vec3<f32> {
    let c = vec2<u32>(clamp(p, vec2<i32>(0), vec2<i32>(i32(blit.width), i32(blit.height)) - 1));
    return unpack4x8unorm(pixels[blit.current + c.y * blit.width + c.x]).rgb;
}
@fragment fn fs(in: Out) -> @location(0) vec4<f32> {
    let p = in.uv * vec2<f32>(f32(blit.width), f32(blit.height)) - 0.5;
    let at = vec2<i32>(floor(p));
    let k = fract(p);
    var c = mix(mix(texel(at), texel(at + vec2<i32>(1, 0)), k.x), mix(texel(at + vec2<i32>(0, 1)), texel(at + vec2<i32>(1, 1)), k.x), k.y);
    // parametros[0]: cuanto oscurece el borde; parametros[1]: cuanto se tiñe con un golpe
    let far = smoothstep(0.35, 0.95, length(in.uv - 0.5) * 1.35);
    let hot = select(vec3<f32>(1.0, 0.55, 0.25), blit.tint.rgb, blit.tint.a > 0.0);
    c = c * (1.0 - far * blit.user.x) + hot * far * blit.user.y * max(blit.impact, blit.attack * 0.5);
    return vec4<f32>(c, 1.0);
}
