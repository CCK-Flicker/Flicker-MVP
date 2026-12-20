#pragma once
#include "Scene.h"
#include <windows.h>
#include <d3d11.h>
#include <d2d1.h>
#include <dwrite.h>
#include <wrl/client.h>
#include <map>
#include <functional>
namespace dot {
using Microsoft::WRL::ComPtr;
struct Renderer {
    HWND window{};
    UINT w = 0, h = 0;
    ComPtr<ID3D11Device> dev;
    ComPtr<ID3D11DeviceContext> ctx;
    ComPtr<IDXGISwapChain> chain;
    ComPtr<ID3D11RenderTargetView> color;
    ComPtr<ID3D11DepthStencilView> depth, shadow;
    ComPtr<ID3D11ShaderResourceView> shadowView;
    ComPtr<ID3D11Buffer> verts, instances, uniform;
    ComPtr<ID3D11VertexShader> vs;
    ComPtr<ID3D11PixelShader> ps;
    ComPtr<ID3D11InputLayout> layout;
    ComPtr<ID3D11VertexShader> fullscreen;
    ComPtr<ID3D11PixelShader> finish, extractLight;
    ComPtr<ID3D11ShaderResourceView> bloom;
    ComPtr<ID3D11RenderTargetView> bloomTarget;
    ComPtr<ID3D11ShaderResourceView> image;
    ComPtr<ID3D11RenderTargetView> buffer;
    ComPtr<ID3D11SamplerState> linear;
    ComPtr<ID3D11RasterizerState> raster;
    ComPtr<ID3D11BlendState> blend;
    ComPtr<ID3D11DepthStencilState> readOnly;
    ComPtr<ID3D11SamplerState> sampler;
    ComPtr<ID2D1Factory> factory;
    ComPtr<ID2D1RenderTarget> canvas;
    ComPtr<IDWriteFactory> writer;
    ComPtr<ID2D1SolidColorBrush> brush;
    std::array<ComPtr<ID2D1Bitmap>, 2> logos;
    std::map<int, ComPtr<IDWriteTextFormat>> fonts;
    int start[MeshCount]{}, count[MeshCount]{};
    Scene scene;
    Camera camera;
    float sx = 1, sy = 1;
    void init(HWND hwnd, bool software = false);
    void resize();
    void draw(const Game &g, const wchar_t *capture = nullptr);
    void renderScene(Camera view, V focus, float palette, float seconds,
                     const std::function<void()> &overlay, const wchar_t *capture = nullptr);
    std::array<ComPtr<ID3D11ShaderResourceView>, 2> artwork;
    void screenshot(const wchar_t *path);
    void rect(float x, float y, float width, float height, int rgb, float a = 1);
    void panel(float x, float y, float width, float height, float radius, int rgb, float a = 1);
    void reticle(int rgb, bool focused);
    void text(float x, float y, float size, const Str &s, int rgb = 0xf5f3df, bool bold = false,
              bool centered = false);
    void hud(const Game &g);
};
} // namespace dot
