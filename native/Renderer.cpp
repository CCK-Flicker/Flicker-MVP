#include "Renderer.h"
#include "PropMeshes.h"
#include <d3dcompiler.h>
#include <fstream>
#include <stdexcept>
#include <wincodec.h>
#pragma comment(lib, "windowscodecs")
#pragma comment(lib, "ole32")
using namespace DirectX;
namespace dot {
static void check(HRESULT h) {
    if (FAILED(h))
        throw std::runtime_error("Windows graphics API failure " + std::to_string(unsigned(h)));
}
static const char *shader =
#include "Shader.hlsl.inc"
    ;
struct Params {
    XMFLOAT4X4 vp, sun;
    F4 eye, mode, clock;
    std::array<F4, 3> cellLights;
    F4 workLight, deskLight, vision;
};
static XMVECTOR vec(V v) {
    return XMVectorSet(v.x, v.y, v.z, 0);
}
void Renderer::init(HWND hwnd, bool software) {
    window = hwnd;
    DXGI_SWAP_CHAIN_DESC d{};
    d.BufferCount = 2;
    d.BufferDesc.Format = DXGI_FORMAT_B8G8R8A8_UNORM;
    d.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
    d.OutputWindow = hwnd;
    d.SampleDesc.Count = 1;
    d.Windowed = TRUE;
    d.SwapEffect = DXGI_SWAP_EFFECT_FLIP_DISCARD;
    D3D_FEATURE_LEVEL level = D3D_FEATURE_LEVEL_11_0;
    auto create = [&](D3D_DRIVER_TYPE type) {
        return D3D11CreateDeviceAndSwapChain(nullptr, type, nullptr, D3D11_CREATE_DEVICE_BGRA_SUPPORT,
                                             &level, 1, D3D11_SDK_VERSION, &d, &chain, &dev, nullptr,
                                             &ctx);
    };
    if (software || FAILED(create(D3D_DRIVER_TYPE_HARDWARE)))
        check(create(D3D_DRIVER_TYPE_WARP));
    check(D2D1CreateFactory(D2D1_FACTORY_TYPE_SINGLE_THREADED, factory.GetAddressOf()));
    check(DWriteCreateFactory(DWRITE_FACTORY_TYPE_SHARED, __uuidof(IDWriteFactory),
                              reinterpret_cast<IUnknown **>(writer.GetAddressOf())));
    auto compile = [&](const char *name, const char *profile) {
        ComPtr<ID3DBlob> code, error;
        HRESULT hr = D3DCompile(shader, strlen(shader), nullptr, nullptr, nullptr, name, profile,
                                D3DCOMPILE_OPTIMIZATION_LEVEL3, 0, &code, &error);
        if (FAILED(hr) && error)
            throw std::runtime_error((char *)error->GetBufferPointer());
        check(hr);
        return code;
    };
    auto v = compile("VS", "vs_5_0"), p = compile("PS", "ps_5_0");
    check(dev->CreateVertexShader(v->GetBufferPointer(), v->GetBufferSize(), nullptr, &vs));
    check(dev->CreatePixelShader(p->GetBufferPointer(), p->GetBufferSize(), nullptr, &ps));
    auto triCode = compile("quadVS", "vs_5_0"), postCode = compile("finish", "ps_5_0");
    check(dev->CreateVertexShader(triCode->GetBufferPointer(), triCode->GetBufferSize(), nullptr,
                                  &fullscreen));
    check(dev->CreatePixelShader(postCode->GetBufferPointer(), postCode->GetBufferSize(), nullptr,
                                 &finish));
    auto bright = compile("extractLight", "ps_5_0");
    check(dev->CreatePixelShader(bright->GetBufferPointer(), bright->GetBufferSize(), nullptr,
                                 &extractLight));
    D3D11_INPUT_ELEMENT_DESC fields[7] = {
        {"POSITION", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, 0, D3D11_INPUT_PER_VERTEX_DATA, 0},
        {"NORMAL", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, 12, D3D11_INPUT_PER_VERTEX_DATA, 0}};
    for (UINT i = 0; i < 5; ++i)
        fields[2 + i] = {
            "DATA", i, DXGI_FORMAT_R32G32B32A32_FLOAT, 1, i * 16, D3D11_INPUT_PER_INSTANCE_DATA, 1};
    check(dev->CreateInputLayout(fields, 7, v->GetBufferPointer(), v->GetBufferSize(), &layout));
    std::vector<Vertex> mesh;
    auto tri = [&](Vertex a, Vertex b, Vertex c) { mesh.insert(mesh.end(), {a, b, c}); };
    for (V n : {V{1, 0, 0}, V{-1, 0, 0}, V{0, 1, 0}, V{0, -1, 0}, V{0, 0, 1}, V{0, 0, -1}}) {
        V x = cross(n, fabsf(n.y) > .9f ? V{1, 0, 0} : V{0, 1, 0}), y = cross(n, x);
        auto pt = [&](int a, int b) {
            auto side = [](int i) { return i < 2 ? -1.f : 1.f; };
            auto edge = [](int i) { return i == 0 ? -1.f : i == 3 ? 1.f : 0.f; };
            return Vertex{(n + x * side(a) + y * side(b)) * .5f, (n + x * edge(a) + y * edge(b)).unit()};
        };
        for (int i = 0; i < 3; ++i)
            for (int j = 0; j < 3; ++j) {
                tri(pt(i, j), pt(i, j + 1), pt(i + 1, j + 1));
                tri(pt(i, j), pt(i + 1, j + 1), pt(i + 1, j));
            }
    }
    count[0] = start[1] = int(mesh.size());
    for (int i = 0; i < 36; i++) {
        float a = i * pi / 18, b = a + pi / 18;
        V u{cosf(a), 0, sinf(a)}, r{cosf(b), 0, sinf(b)}, y{0, 1, 0};
        tri({(u - y) * .5f, u}, {(u + y) * .5f, u}, {(r - y) * .5f, r});
        tri({(r - y) * .5f, r}, {(r + y) * .5f, r}, {(u + y) * .5f, u});
        for (V n : {y, y * (-1)})
            tri({n * .5f, n}, {(u + n) * .5f, n}, {(r + n) * .5f, n});
    }
    start[2] = int(mesh.size());
    count[1] = start[2] - start[1];
    auto sphere = [](int i, int j) {
        float a = i * pi / 12, b = j * pi / 16;
        V n{cosf(a) * sinf(b), cosf(b), sinf(a) * sinf(b)};
        return Vertex{n * .5f, n};
    };
    for (int i = 0; i < 24; i++)
        for (int j = 0; j < 16; j++) {
            tri(sphere(i, j), sphere(i + 1, j), sphere(i, j + 1));
            tri(sphere(i + 1, j), sphere(i + 1, j + 1), sphere(i, j + 1));
        }
    count[2] = int(mesh.size()) - start[2];
    appendPropMeshes(mesh, start, count);
    D3D11_BUFFER_DESC bd{};
    bd.ByteWidth = UINT(mesh.size() * sizeof(Vertex));
    bd.BindFlags = D3D11_BIND_VERTEX_BUFFER;
    D3D11_SUBRESOURCE_DATA data{mesh.data(), 0, 0};
    check(dev->CreateBuffer(&bd, &data, &verts));
    bd.ByteWidth = sizeof(Instance) * 32768;
    bd.Usage = D3D11_USAGE_DYNAMIC;
    bd.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;
    check(dev->CreateBuffer(&bd, nullptr, &instances));
    bd = {};
    bd.ByteWidth = sizeof(Params);
    bd.BindFlags = D3D11_BIND_CONSTANT_BUFFER;
    check(dev->CreateBuffer(&bd, nullptr, &uniform));
    D3D11_RASTERIZER_DESC rs{};
    rs.FillMode = D3D11_FILL_SOLID;
    rs.CullMode = D3D11_CULL_NONE;
    rs.DepthClipEnable = true;
    check(dev->CreateRasterizerState(&rs, &raster));
    D3D11_BLEND_DESC bl{};
    bl.RenderTarget[0] = {TRUE,
                          D3D11_BLEND_SRC_ALPHA,
                          D3D11_BLEND_INV_SRC_ALPHA,
                          D3D11_BLEND_OP_ADD,
                          D3D11_BLEND_ONE,
                          D3D11_BLEND_ZERO,
                          D3D11_BLEND_OP_ADD,
                          7};
    check(dev->CreateBlendState(&bl, &blend));
    D3D11_DEPTH_STENCIL_DESC ds{};
    ds.DepthEnable = TRUE;
    ds.DepthFunc = D3D11_COMPARISON_LESS_EQUAL;
    check(dev->CreateDepthStencilState(&ds, &readOnly));
    D3D11_TEXTURE2D_DESC td{};
    td.Width = td.Height = 2048;
    td.ArraySize = td.MipLevels = td.SampleDesc.Count = 1;
    td.Format = DXGI_FORMAT_R32_TYPELESS;
    td.BindFlags = D3D11_BIND_DEPTH_STENCIL | D3D11_BIND_SHADER_RESOURCE;
    ComPtr<ID3D11Texture2D> map;
    check(dev->CreateTexture2D(&td, nullptr, &map));
    D3D11_DEPTH_STENCIL_VIEW_DESC dd{};
    dd.Format = DXGI_FORMAT_D32_FLOAT;
    dd.ViewDimension = D3D11_DSV_DIMENSION_TEXTURE2D;
    check(dev->CreateDepthStencilView(map.Get(), &dd, &shadow));
    D3D11_SHADER_RESOURCE_VIEW_DESC sd{};
    sd.Format = DXGI_FORMAT_R32_FLOAT;
    sd.ViewDimension = D3D11_SRV_DIMENSION_TEXTURE2D;
    sd.Texture2D.MipLevels = 1;
    check(dev->CreateShaderResourceView(map.Get(), &sd, &shadowView));
    D3D11_SAMPLER_DESC ss{};
    ss.Filter = D3D11_FILTER_COMPARISON_MIN_MAG_LINEAR_MIP_POINT;
    ss.AddressU = ss.AddressV = ss.AddressW = D3D11_TEXTURE_ADDRESS_CLAMP;
    ss.ComparisonFunc = D3D11_COMPARISON_LESS_EQUAL;
    ss.MaxLOD = 1;
    check(dev->CreateSamplerState(&ss, &sampler));
    ss.Filter = D3D11_FILTER_MIN_MAG_MIP_LINEAR;
    ss.ComparisonFunc = D3D11_COMPARISON_ALWAYS;
    ss.MaxLOD = D3D11_FLOAT32_MAX;
    check(dev->CreateSamplerState(&ss, &linear));
    resize();
}
void Renderer::resize() {
    RECT r{};
    GetClientRect(window, &r);
    if (!r.right || !r.bottom || (w == UINT(r.right) && h == UINT(r.bottom)))
        return;
    ctx->ClearState();
    logos = {};
    canvas.Reset();
    color.Reset();
    depth.Reset();
    brush.Reset();
    image.Reset();
    buffer.Reset();
    bloom.Reset();
    bloomTarget.Reset();
    w = r.right;
    h = r.bottom;
    sx = w / 1280.f;
    sy = h / 720.f;
    check(chain->ResizeBuffers(0, w, h, DXGI_FORMAT_UNKNOWN, 0));
    ComPtr<ID3D11Texture2D> surface;
    check(chain->GetBuffer(0, IID_PPV_ARGS(&surface)));
    check(dev->CreateRenderTargetView(surface.Get(), nullptr, &color));
    D3D11_TEXTURE2D_DESC td{};
    td.Width = w;
    td.Height = h;
    td.ArraySize = td.MipLevels = td.SampleDesc.Count = 1;
    td.Format = DXGI_FORMAT_D32_FLOAT;
    td.BindFlags = D3D11_BIND_DEPTH_STENCIL;
    ComPtr<ID3D11Texture2D> buf;
    check(dev->CreateTexture2D(&td, nullptr, &buf));
    check(dev->CreateDepthStencilView(buf.Get(), nullptr, &depth));
    td.Format = DXGI_FORMAT_R16G16B16A16_FLOAT;
    td.BindFlags = D3D11_BIND_RENDER_TARGET | D3D11_BIND_SHADER_RESOURCE;
    ComPtr<ID3D11Texture2D> hdr;
    check(dev->CreateTexture2D(&td, nullptr, &hdr));
    check(dev->CreateRenderTargetView(hdr.Get(), nullptr, &buffer));
    check(dev->CreateShaderResourceView(hdr.Get(), nullptr, &image));
    // Extract highlights at quarter resolution. Only the top mip is drawn to.
    td.Width = (w + 3) / 4;
    td.Height = (h + 3) / 4;
    td.MipLevels = 0;
    td.MiscFlags = D3D11_RESOURCE_MISC_GENERATE_MIPS;
    ComPtr<ID3D11Texture2D> light;
    check(dev->CreateTexture2D(&td, nullptr, &light));
    check(dev->CreateRenderTargetView(light.Get(), nullptr, &bloomTarget));
    check(dev->CreateShaderResourceView(light.Get(), nullptr, &bloom));
    ComPtr<IDXGISurface> dx;
    check(surface.As(&dx));
    auto prop = D2D1::RenderTargetProperties(
        D2D1_RENDER_TARGET_TYPE_DEFAULT,
        D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM, D2D1_ALPHA_MODE_IGNORE), 96, 96);
    check(factory->CreateDxgiSurfaceRenderTarget(dx.Get(), prop, &canvas));
    canvas->SetTextAntialiasMode(D2D1_TEXT_ANTIALIAS_MODE_GRAYSCALE);
    check(canvas->CreateSolidColorBrush(D2D1::ColorF(0xffffff), &brush));
}
void Renderer::draw(const Game &g, const wchar_t *capture) {
    resize();
    if (!w || !h)
        return;
    scene.build(g);
    bool outside = (g.mode == Mode::Film || g.mode == Mode::End) && g.result == 3;
    V focus{0, 1, g.mode == Mode::Home ? 4.f : g.stage == 9 ? 14.f : 10.f};
    renderScene(
        g.view(), focus,
        outside                       ? 2.f
        : (!g.stage || g.stage == 10) ? 1.f
        : g.tutorial                  ? -1.f
                                      : 0.f,
        g.tutorial ? g.t : 0.f, [&] { hud(g); }, capture);
}
void Renderer::renderScene(Camera view, V focus, float palette, float seconds,
                           const std::function<void()> &overlay, const wchar_t *capture) {
    resize();
    if (!w || !h)
        return;
    camera = view;
    auto c = ctx.Get();
    c->ClearState();
    c->IASetInputLayout(layout.Get());
    c->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
    c->VSSetShader(vs.Get(), nullptr, 0);
    c->VSSetConstantBuffers(0, 1, uniform.GetAddressOf());
    c->PSSetConstantBuffers(0, 1, uniform.GetAddressOf());
    c->RSSetState(raster.Get());
    UINT stride[] = {sizeof(Vertex), sizeof(Instance)}, offset[] = {0, 0};
    ID3D11Buffer *vb[] = {verts.Get(), instances.Get()};
    c->IASetVertexBuffers(0, 2, vb, stride, offset);
    UINT base[4][MeshCount]{}, used = 0;
    D3D11_MAPPED_SUBRESOURCE mem{};
    check(c->Map(instances.Get(), 0, D3D11_MAP_WRITE_DISCARD, 0, &mem));
    for (int i = 0; i < 4; i++)
        for (int j = 0; j < MeshCount; j++) {
            auto &list = scene.data[i][j];
            base[i][j] = used;
            if (used + list.size() > 32768)
                throw std::runtime_error("Instance capacity exceeded");
            if (!list.empty())
                memcpy(static_cast<Instance *>(mem.pData) + used, list.data(),
                       list.size() * sizeof(Instance));
            used += UINT(list.size());
        }
    c->Unmap(instances.Get(), 0);
    float aspect = float(w) / h;
    bool outside = palette == 2;
    V up{0, 1, 0};
    float span = palette >= 8 ? 11.f : 39.f;
    auto sun = XMMatrixLookAtLH(vec(focus + V{14, 27, -14}), vec(focus), vec(up)) *
               XMMatrixOrthographicLH(span, span, .1f, 86);
    if (float roll = scene.vision.z)
        up = camera.up() * cosf(roll) + camera.right() * sinf(roll);
    auto proj = XMMatrixLookToLH(vec(camera.eye), vec(camera.forward()), vec(up)) *
                XMMatrixPerspectiveFovLH(camera.fov * pi / 180, aspect, .035f, 120);
    Params p{};
    XMStoreFloat4x4(&p.sun, sun);
    p.eye = {camera.eye.x, camera.eye.y, camera.eye.z, 1.f / h};
    p.mode = {0, 0, palette, 1.f / w};
    V dir = view.forward();
    p.clock = {seconds, dir.x, dir.y, dir.z};
    p.cellLights = scene.cellLights;
    p.vision = scene.vision;
    p.workLight = {scene.workLight.x, scene.workLight.y, scene.workLight.z, 0};
    p.deskLight = {scene.deskLight.x, scene.deskLight.y, scene.deskLight.z, 0};
    auto batch = [&](int index, XMMATRIX matrix) {
        p.mode.y = float(index);
        XMStoreFloat4x4(&p.vp, matrix);
        c->UpdateSubresource(uniform.Get(), 0, nullptr, &p, 0, 0);
        for (int j = 0; j < MeshCount; j++)
            if (!scene.data[index][j].empty())
                c->DrawInstanced(count[j], UINT(scene.data[index][j].size()), start[j], base[index][j]);
    };
    D3D11_VIEWPORT port{0, 0, 2048, 2048, 0, 1};
    c->RSSetViewports(1, &port);
    c->OMSetRenderTargets(0, nullptr, shadow.Get());
    c->ClearDepthStencilView(shadow.Get(), D3D11_CLEAR_DEPTH, 1, 0);
    p.mode.x = 1;
    batch(Opaque, sun);
    p.mode.x = 0;
    port.Width = float(w);
    port.Height = float(h);
    c->RSSetViewports(1, &port);
    c->OMSetRenderTargets(1, buffer.GetAddressOf(), depth.Get());
    if (palette >= 3) {
        for (UINT i = 0; i < artwork.size(); ++i)
            c->PSSetShaderResources(i + 2, 1, artwork[i].GetAddressOf());
        c->PSSetSamplers(1, 1, linear.GetAddressOf());
    }
    float clear[] = {outside ? 1.f : .17f, outside ? .59f : .25f, outside ? .41f : .24f, 90};
    if (palette >= 8)
        clear[0] = clear[1] = clear[2] = 0;
    c->ClearRenderTargetView(buffer.Get(), clear);
    c->ClearDepthStencilView(depth.Get(), D3D11_CLEAR_DEPTH, 1, 0);
    c->PSSetShader(ps.Get(), nullptr, 0);
    c->PSSetSamplers(0, 1, sampler.GetAddressOf());
    c->PSSetShaderResources(0, 1, shadowView.GetAddressOf());
    batch(Opaque, proj);
    c->OMSetDepthStencilState(readOnly.Get(), 0);
    c->OMSetBlendState(blend.Get(), nullptr, 0xffffffff);
    batch(Shell, proj);
    batch(Ghost, proj);
    c->OMSetDepthStencilState(nullptr, 0);
    c->OMSetBlendState(nullptr, nullptr, 0xffffffff);
    c->ClearDepthStencilView(depth.Get(), D3D11_CLEAR_DEPTH, 1, 0);
    p.eye.x = p.eye.y = p.eye.z = 0;
    batch(Device, XMMatrixPerspectiveFovLH(.96f, aspect, .01f, 4));
    c->OMSetRenderTargets(1, bloomTarget.GetAddressOf(), nullptr);
    port.Width = float((w + 3) / 4);
    port.Height = float((h + 3) / 4);
    c->RSSetViewports(1, &port);
    c->IASetInputLayout(nullptr);
    c->VSSetShader(fullscreen.Get(), nullptr, 0);
    c->PSSetShader(extractLight.Get(), nullptr, 0);
    c->PSSetSamplers(1, 1, linear.GetAddressOf());
    c->PSSetShaderResources(1, 1, image.GetAddressOf());
    c->Draw(3, 0);
    c->OMSetRenderTargets(1, color.GetAddressOf(), nullptr);
    c->GenerateMips(bloom.Get());
    port.Width = float(w);
    port.Height = float(h);
    c->RSSetViewports(1, &port);
    c->PSSetShader(finish.Get(), nullptr, 0);
    c->PSSetShaderResources(7, 1, bloom.GetAddressOf());
    c->Draw(3, 0);
    c->OMSetRenderTargets(0, nullptr, nullptr);
    canvas->BeginDraw();
    canvas->SetTransform(D2D1::Matrix3x2F::Scale(sx, sy));
    overlay();
    check(canvas->EndDraw());
    if (capture)
        screenshot(capture);
    check(chain->Present(1, 0));
}
void Renderer::screenshot(const wchar_t *path) {
    ComPtr<ID3D11Texture2D> front, read;
    check(chain->GetBuffer(0, IID_PPV_ARGS(&front)));
    D3D11_TEXTURE2D_DESC td{};
    front->GetDesc(&td);
    td.Usage = D3D11_USAGE_STAGING;
    td.BindFlags = td.MiscFlags = 0;
    td.CPUAccessFlags = D3D11_CPU_ACCESS_READ;
    check(dev->CreateTexture2D(&td, nullptr, &read));
    ctx->CopyResource(read.Get(), front.Get());
    ComPtr<IWICImagingFactory> f;
    check(CoCreateInstance(CLSID_WICImagingFactory, nullptr, CLSCTX_INPROC_SERVER, IID_PPV_ARGS(&f)));
    ComPtr<IWICStream> s;
    check(f->CreateStream(&s));
    check(s->InitializeFromFilename(path, GENERIC_WRITE));
    ComPtr<IWICBitmapEncoder> en;
    check(f->CreateEncoder(GUID_ContainerFormatPng, nullptr, &en));
    check(en->Initialize(s.Get(), WICBitmapEncoderNoCache));
    ComPtr<IWICBitmapFrameEncode> frame;
    check(en->CreateNewFrame(&frame, nullptr));
    check(frame->Initialize(nullptr));
    check(frame->SetSize(w, h));
    auto fmt = GUID_WICPixelFormat32bppBGRA;
    check(frame->SetPixelFormat(&fmt));
    D3D11_MAPPED_SUBRESOURCE mem{};
    check(ctx->Map(read.Get(), 0, D3D11_MAP_READ, 0, &mem));
    auto bytes = static_cast<BYTE *>(mem.pData);
    std::vector<BYTE> pixels(w * h * 4);
    for (UINT i = 0; i < h; ++i)
        memcpy(pixels.data() + i * w * 4, bytes + mem.RowPitch * i, w * 4);
    for (UINT i = 3; i < pixels.size(); i += 4)
        pixels[i] = 255;
    ctx->Unmap(read.Get(), 0);
    check(frame->WritePixels(h, w * 4, UINT(pixels.size()), pixels.data()));
    check(frame->Commit());
    check(en->Commit());
}
} // namespace dot
