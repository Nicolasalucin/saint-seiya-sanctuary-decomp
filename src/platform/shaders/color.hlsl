// Único sombreador de la plataforma por ahora: posición x matriz (vectores fila, como el juego) y color por vértice.
// Se compila a mano con tools/setup/build_shaders.py; lo generado (color_shaders.hpp) se versiona.
cbuffer Frame : register(b0, space1) {
    row_major float4x4 transform;
};
struct Vertex {
    float3 position : TEXCOORD0;
    float4 color : TEXCOORD1;
};
struct Pixel {
    float4 color : TEXCOORD0;
    float4 position : SV_Position;
};
Pixel vertex_main(Vertex v) {
    Pixel p;
    p.position = mul(float4(v.position, 1.0), transform);
    p.color = v.color;
    return p;
}
float4 pixel_main(Pixel p) : SV_Target0 {
    return p.color;
}
