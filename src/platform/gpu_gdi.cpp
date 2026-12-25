// Presentador por GDI (StretchDIBits): muestra la imagen que el juego dibuja por software sin OpenGL ni WebGPU. Para placas viejas, maquinas virtuales
// y equipos donde el controlador de OpenGL falla. Solo Windows; en otros sistemas open_gdi_picture lanza std::runtime_error.
#include "gpu.hpp"

#include <SDL3/SDL.h>

#include <stdexcept>
#include <vector>

#ifdef _WIN32
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#endif

namespace platform {

#ifdef _WIN32

namespace {

class GdiPicture final : public PictureScreen {
public:
    explicit GdiPicture(Window &window) : window_(window) {
        hwnd_ = static_cast<HWND>(SDL_GetPointerProperty(SDL_GetWindowProperties(window.sdl()), SDL_PROP_WINDOW_WIN32_HWND_POINTER, nullptr));
        if (!hwnd_) throw std::runtime_error("GDI: la ventana no tiene HWND");
    }
    std::string name() const override { return "GDI (StretchDIBits)"; }
    bool vsync(bool) override { return false; }  // GDI no espera al monitor
    void smooth(bool on) override { smooth_ = on; }
    bool show(const std::uint32_t *rgba, std::uint32_t width, std::uint32_t height, float aspect) override {
        std::uint32_t w = 0, h = 0;
        window_.size(w, h);
        if (!w || !h || (SDL_GetWindowFlags(window_.sdl()) & SDL_WINDOW_MINIMIZED)) return false;
        if (rgba && width && height) {
            // La imagen trae el rojo en el byte bajo (0xAABBGGRR); un DIB de 32 bits espera el azul en el byte bajo (0x00RRGGBB): se cambian rojo y azul.
            // Las filas ya van de arriba hacia abajo, por eso biHeight es negativo.
            if (width != width_ || height != height_) {
                width_ = width, height_ = height;
                pixels_.assign(static_cast<std::size_t>(width) * height, 0);
            }
            const std::size_t count = static_cast<std::size_t>(width) * height;
            for (std::size_t i = 0; i < count; ++i) {
                const std::uint32_t p = rgba[i];
                pixels_[i] = (p & 0xFF00FF00u) | ((p & 0xFFu) << 16) | ((p >> 16) & 0xFFu);
            }
        }
        HDC dc = GetDC(hwnd_);
        if (!dc) return false;
        RECT client{};
        GetClientRect(hwnd_, &client);
        const int cw = client.right - client.left, ch = client.bottom - client.top;
        if (cw > 0 && ch > 0) {
            int dw = cw, dh = ch, dx = 0, dy = 0;
            if (width_ && height_) {
                // bandas negras para respetar el aspecto pedido (o el de la imagen si no se pide ninguno)
                const double want = aspect > 0 ? aspect : static_cast<double>(width_) / height_;
                const double have = static_cast<double>(cw) / ch;
                if (have > want) dw = static_cast<int>(ch * want + 0.5), dx = (cw - dw) / 2;
                else dh = static_cast<int>(cw / want + 0.5), dy = (ch - dh) / 2;
            }
            if (dw != last_dw_ || dh != last_dh_ || dx != last_dx_ || dy != last_dy_ || cw != last_cw_ || ch != last_ch_) {
                const HBRUSH black = static_cast<HBRUSH>(GetStockObject(BLACK_BRUSH));
                FillRect(dc, &client, black);  // al cambiar de forma se limpian las bandas; despues solo se pisa la imagen
                last_dw_ = dw, last_dh_ = dh, last_dx_ = dx, last_dy_ = dy, last_cw_ = cw, last_ch_ = ch;
            }
            if (width_ && height_) {
                BITMAPINFO info{};
                info.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
                info.bmiHeader.biWidth = static_cast<LONG>(width_);
                info.bmiHeader.biHeight = -static_cast<LONG>(height_);
                info.bmiHeader.biPlanes = 1;
                info.bmiHeader.biBitCount = 32;
                info.bmiHeader.biCompression = BI_RGB;
                // HALFTONE (promedia) cuesta ~25% de cuadros en PCs viejas: solo al achicar la imagen; al agrandar, filas y columnas repetidas
                const bool shrink = dw < static_cast<int>(width_) || dh < static_cast<int>(height_);
                const bool halftone = smooth_ && shrink;
                SetStretchBltMode(dc, halftone ? HALFTONE : COLORONCOLOR);
                if (halftone) SetBrushOrgEx(dc, 0, 0, nullptr);
                StretchDIBits(dc, dx, dy, dw, dh, 0, 0, static_cast<int>(width_), static_cast<int>(height_), pixels_.data(), &info, DIB_RGB_COLORS, SRCCOPY);
            }
        }
        ReleaseDC(hwnd_, dc);
        return true;
    }

private:
    Window &window_;
    HWND hwnd_ = nullptr;
    bool smooth_ = true;
    std::uint32_t width_ = 0, height_ = 0;
    std::vector<std::uint32_t> pixels_;
    int last_dw_ = -1, last_dh_ = -1, last_dx_ = -1, last_dy_ = -1, last_cw_ = -1, last_ch_ = -1;
};

}

std::unique_ptr<PictureScreen> open_gdi_picture(Window &window) { return std::make_unique<GdiPicture>(window); }

#else

std::unique_ptr<PictureScreen> open_gdi_picture(Window &) { throw std::runtime_error("GDI solo existe en Windows"); }

#endif

}
