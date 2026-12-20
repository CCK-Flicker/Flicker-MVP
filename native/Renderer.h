#pragma once
#include "Game.h"
#include <windows.h>
#include <d3d11.h>
#include <d2d1.h>
#include <dwrite.h>
#include <wrl/client.h>
#include <DirectXMath.h>
#include <map>
#include <functional>
namespace dot {
using Microsoft::WRL::ComPtr;
using F4 = DirectX::XMFLOAT4;
struct Instance {
    F4 pos, x, y, z, color;
};
enum Pass { Opaque, Shell, Ghost, Device };
enum Mesh { Cube, Cylinder, Sphere };
struct Label {
    V pos;
    Str text;
    int color;
    float size;
};
struct Scene {
    std::vector<Instance> data[4][3];
    std::vector<Label> labels;
    // xyz = world position, w = signed charge (past / future).
    std::array<F4, 3> cellLights{};
    Pass pass = Opaque;
    int tint = 0;
    float alpha = 1, tag = 0;
    void add(Mesh shape, V center, V x, V y, V z, int col, float light = 0, float style = 0);
    void box(V p, V size, int col, float glow = 0, float style = 0);
    void rod(V a, V b, float radius, int col, float glow = 0);
    void ball(V c, V size, int col, float glow = 0);
    void label(V p, Str s, int col = 0xe8e4d8, float size = .28f);
    void office(const Game &g);
    void lab(const Game &g);
    void actor(const Game &g, int id, int time);
    void instrument(const Game &g, V c, float scale);
    void build(const Game &g);
};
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
    std::map<int, ComPtr<IDWriteTextFormat>> fonts;
    int start[3]{}, count[3]{};
    Scene scene;
    Camera camera;
    float sx = 1, sy = 1;
    void init(HWND hwnd, bool software = false);
    void resize();
    void draw(const Game &g, const wchar_t *capture = nullptr);
    void renderScene(Camera view, V focus, float palette, float seconds,
                     const std::function<void()> &overlay, const wchar_t *capture = nullptr);
    ComPtr<ID3D11ShaderResourceView> artwork[5];
    void screenshot(const wchar_t *path);
    void rect(float x, float y, float width, float height, int rgb, float a = 1);
    void panel(float x, float y, float width, float height, float radius, int rgb, float a = 1);
    void reticle(int rgb, bool focused);
    void text(float x, float y, float size, const Str &s, int rgb = 0xf5f3df, bool bold = false,
              bool centered = false);
    void hud(const Game &g);
};
} // namespace dot
