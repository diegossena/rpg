#include "window.h"
#ifdef PLATFORM_WINDOWS

#include <windows.h>
#include <d3d11.h>

HWND _window_id;
ID3D11Device* _d3d_device;
IDXGISwapChain* _d3d_swapchain;
ID3D11DeviceContext* _d3d_device_context;
ID3D11RenderTargetView* _d3d_render_target_view;
ID3D11Buffer* _d3d_buffer;

LRESULT _window_procedure(HWND window_id, UINT message, WPARAM wParam, LPARAM lParam) {
  switch (message) {
    case WM_KEYDOWN:
      if (window_focus) {
        if (wParam != 91 && !keyboard_pressed(wParam)) {
          const u8 byte_index = wParam / 8;
          const u8 bit_index = wParam % 8;
          _keyboard_state[byte_index] |= (1 << bit_index);
          if (!_keyboard_count++) {
            SetTimer(window_id, 0, USER_TIMER_MINIMUM, (TIMERPROC)window_onkeypress);
          }
          window_onkeydown(wParam);
        }
      }
      return 0;
    case WM_KEYUP:
      if (window_focus) {
        const u8 byte_index = wParam / 8;
        const u8 bit_index = wParam % 8;
        _keyboard_state[byte_index] &= ~(1 << bit_index);
        if (!--_keyboard_count) {
          KillTimer(window_id, 0);
        }
      }
      return 0;
    case WM_SETFOCUS:
      window_focus = true;
      return 0;
    case WM_KILLFOCUS:
      window_focus = false;
      _keyboard_count = 0;
      KillTimer(window_id, 0);
      return 0;
    case WM_DESTROY:
      PostQuitMessage(0);
      return 0;
  }
  return DefWindowProcA(window_id, message, wParam, lParam);
}
void window_reserve(u64 vertices_size, u64 indexes_size) {
  if (_d3d_buffer) {
    _d3d_buffer->lpVtbl->Release(_d3d_buffer);
    _d3d_buffer = 0;
  }
  if (vertices_size) {
    const u64 vertices_buffer_size = vertices_size * sizeof(vertex_t);
    const u64 indexes_buffer_size = indexes_size * sizeof(u32);
    // d3d_buffer
    const D3D11_BUFFER_DESC buffer_desc = {
      .Usage = D3D11_USAGE_DYNAMIC,
      .CPUAccessFlags = D3D11_CPU_ACCESS_WRITE,
      .BindFlags = D3D11_BIND_VERTEX_BUFFER | D3D11_BIND_INDEX_BUFFER,
      .ByteWidth = vertices_buffer_size + indexes_buffer_size
    };
    const u32 offset = 0;
    // d3d_vertices_buffer
    HRESULT result = _d3d_device->lpVtbl->CreateBuffer(
      _d3d_device, &buffer_desc, 0, &_d3d_buffer
    );
    if (FAILED(result)) {
      error(result, "vertices_reserve CreateBuffer");
    }
    const u32 stride = sizeof(vertex_t);
    _d3d_device_context->lpVtbl->IASetVertexBuffers(
      _d3d_device_context, 0, 1, &_d3d_buffer, &stride,
      &offset
    );
    _d3d_device_context->lpVtbl->IASetIndexBuffer(
      _d3d_device_context, _d3d_buffer, DXGI_FORMAT_R32_UINT,
      vertices_buffer_size
    );
  }
  vertices_capacity = vertices_size;
  indexes_capacity = indexes_size;
}
inline void window_close() { DestroyWindow(_window_id); }
void window_startup(const char* title, const char* atlas_path) {
  SetProcessDPIAware();
  // window_class_register
  WNDCLASSEXA window_class = {
    .cbSize = sizeof(WNDCLASSEXA),
    .style = CS_HREDRAW | CS_VREDRAW | CS_DBLCLKS,
    .lpfnWndProc = _window_procedure,
    .hInstance = GetModuleHandleA(0),
    .hCursor = LoadCursorA(0, IDC_ARROW),
    .lpszClassName = title,
  };
  i32 result = RegisterClassExA(&window_class);
  if (!result) {
    error(result, "RegisterClassExA");
  }
  u32 window_style = WS_VISIBLE | WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX;
  u32 window_ex_style = WS_EX_APPWINDOW;
  // CreateWindowExA
  RECT rect = { 0, 0, WINDOW_WIDTH, WINDOW_HEIGHT };
  AdjustWindowRectEx(&rect, window_style, false, window_ex_style);
  _window_id = CreateWindowExA(
    window_ex_style, window_class.lpszClassName, title, window_style,
    0, 0, rect.right - rect.left, rect.bottom - rect.top,
    0, // handle to parent or owner window
    0, // handle to menu, or child-window identifier
    window_class.hInstance,
    0 // pointer to window-creation data
  );
  if (!_window_id) {
    error(ERR_INVALID_FUNCTION, "CreateWindowExA");
    exit(ERR_INVALID_FUNCTION);
  }
  // dx11_startup
  { // D3D11CreateDeviceAndSwapChain
    const DXGI_SWAP_CHAIN_DESC swapchain_desc = {
      .BufferCount = 1,                                // one back buffer
      .BufferDesc.Format = DXGI_FORMAT_R8G8B8A8_UNORM, // use 32-bit color
      .BufferDesc.Width = WINDOW_WIDTH,                // set the back buffer width
      .BufferDesc.Height = WINDOW_HEIGHT,              // set the back buffer height
      .BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT,  // how swap chain is to be used
      .OutputWindow = _window_id,                      // the window to be used
      .SampleDesc.Count = 1,                           // how many multisamples
      .Windowed = true,                                // windowed/full-screen mode
      .Flags = 0
    };
    result = D3D11CreateDeviceAndSwapChain(
      0,
      D3D_DRIVER_TYPE_HARDWARE,
      0, 0, 0, 0,
      D3D11_SDK_VERSION,
      &swapchain_desc,
      &_d3d_swapchain,
      &_d3d_device,
      0,
      &_d3d_device_context
    );
    if (FAILED(result)) {
      error(result, "D3D11CreateDeviceAndSwapChain");
      exit(result);
    }
  }
  _d3d_device_context->lpVtbl->IASetPrimitiveTopology(_d3d_device_context, D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
  { // ID3D11RenderTargetView
    ID3D11Texture2D* rtv_texture;
    HRESULT result = _d3d_swapchain->lpVtbl->GetBuffer(
      _d3d_swapchain, 0, &IID_ID3D11Texture2D,
      (void**)&rtv_texture
    );
    if (FAILED(result)) {
      error(result, "_dx11_resize IDXGISwapChain_GetBuffer");
    }
    result = _d3d_device->lpVtbl->CreateRenderTargetView(
      _d3d_device, (ID3D11Resource*)rtv_texture, 0, &_d3d_render_target_view
    );
    rtv_texture->lpVtbl->Release(rtv_texture);
    if (FAILED(result)) {
      error(result, "_dx11_resize CreateRenderTargetView");
    }
    _d3d_device_context->lpVtbl->OMSetRenderTargets(
      _d3d_device_context, 1, &_d3d_render_target_view, 0
    );
    const D3D11_VIEWPORT viewport = {
      .TopLeftX = 0.f,
      .TopLeftY = 0.f,
      .Width = (f32)WINDOW_WIDTH,
      .Height = (f32)WINDOW_HEIGHT,
      .MinDepth = 0.f,
      .MaxDepth = 1.f,
    };
    _d3d_device_context->lpVtbl->RSSetViewports(
      _d3d_device_context, 1, &viewport
    );
  }
  { // CreatePixelShader
    file_t* file = fs_open("share/ps.cso", "rb");
    if (!file) {
      error(ERR_FILE_NOT_FOUND, "CreatePixelShader fs_open");
      exit(ERR_FILE_NOT_FOUND);
    }
    i32 file_size = fs_size(file);
    u8* file_bytes = memory_alloc(file_size);
    result = fs_read(file, file_bytes, file_size);
    if (result == 0) {
      error(ERR_FILE_NOT_FOUND, "CreatePixelShader fs_read");
      exit(ERR_FILE_NOT_FOUND);
    }
    ID3D11PixelShader* pixel_shader;
    result = _d3d_device->lpVtbl->CreatePixelShader(
      _d3d_device,
      file_bytes,
      file_size,
      0,
      &pixel_shader
    );
    if (FAILED(result)) {
      error(result, "CreatePixelShader");
      exit(result);
    }
    _d3d_device_context->lpVtbl->PSSetShader(_d3d_device_context, pixel_shader, null, 0);
    pixel_shader->lpVtbl->Release(pixel_shader);
    memory_free(file_bytes);
  }
  { // ID3D11VertexShader
    ID3D11VertexShader* vertex_shader;
    file_t* file = fs_open("share/vs.cso", "rb");
    i32 file_size = fs_size(file);
    u8* file_bytes = memory_alloc(file_size);
    result = fs_read(file, file_bytes, file_size);
    if (result == 0) {
      error(ERR_FILE_NOT_FOUND, "ID3D11VertexShader fs_read");
      exit(ERR_FILE_NOT_FOUND);
    }
    result = _d3d_device->lpVtbl->CreateVertexShader(
      _d3d_device,
      file_bytes,
      file_size,
      0,
      &vertex_shader
    );
    if (FAILED(result)) {
      error(result, "CreateVertexShader");
    }
    _d3d_device_context->lpVtbl->VSSetShader(_d3d_device_context, vertex_shader, NULL, 0);
    vertex_shader->lpVtbl->Release(vertex_shader);
    // ID3D11InputLayout
    const D3D11_INPUT_ELEMENT_DESC texture_layout [] = {
      { "POSITION", 0, DXGI_FORMAT_R32G32_FLOAT,       0,               0, D3D11_INPUT_PER_VERTEX_DATA, 0 },
      { "TEXCOORD", 0, DXGI_FORMAT_R32G32B32A32_FLOAT, 0, sizeof(f32) * 2, D3D11_INPUT_PER_VERTEX_DATA, 0 }
    };
    ID3D11InputLayout* _d3d_input_layout;
    result = _d3d_device->lpVtbl->CreateInputLayout(
      _d3d_device,
      texture_layout,
      sizeof(texture_layout) / sizeof(D3D11_INPUT_ELEMENT_DESC),
      file_bytes,
      file_size,
      &_d3d_input_layout
    );
    memory_free(file_bytes);
    if (FAILED(result)) {
      error(result, "CreateInputLayout");
      exit(result);
    }
    _d3d_device_context->lpVtbl->IASetInputLayout(_d3d_device_context, _d3d_input_layout);
    _d3d_input_layout->lpVtbl->Release(_d3d_input_layout);
  }
  { // ID3D11SamplerState
    const D3D11_SAMPLER_DESC sampler_desc = {
      .Filter = D3D11_FILTER_MIN_MAG_MIP_POINT,
      .AddressU = D3D11_TEXTURE_ADDRESS_CLAMP,
      .AddressV = D3D11_TEXTURE_ADDRESS_CLAMP,
      .AddressW = D3D11_TEXTURE_ADDRESS_CLAMP,
      .ComparisonFunc = D3D11_COMPARISON_NEVER,
      .MaxLOD = D3D11_FLOAT32_MAX
    };
    ID3D11SamplerState* sampler;
    result = _d3d_device->lpVtbl->CreateSamplerState(
      _d3d_device, &sampler_desc, &sampler
    );
    if (FAILED(result)) {
      error(result, "CreateSamplerState");
    }
    _d3d_device_context->lpVtbl->PSSetSamplers(_d3d_device_context, 0, 1, &sampler);
    sampler->lpVtbl->Release(sampler);
  }
  { // ID3D11BlendState
    const D3D11_BLEND_DESC blend_desc = {
      .RenderTarget[0] = {
        .BlendEnable = true,
        .SrcBlend = D3D11_BLEND_SRC_ALPHA,
        .DestBlend = D3D11_BLEND_INV_SRC_ALPHA,
        .BlendOp = D3D11_BLEND_OP_ADD,
        .SrcBlendAlpha = D3D11_BLEND_ONE,
        .DestBlendAlpha = D3D11_BLEND_ZERO,
        .BlendOpAlpha = D3D11_BLEND_OP_ADD,
        .RenderTargetWriteMask = D3D11_COLOR_WRITE_ENABLE_ALL
      }
    };
    ID3D11BlendState* blend_state;
    _d3d_device->lpVtbl->CreateBlendState(
      _d3d_device, &blend_desc, &blend_state
    );
    const f32 blend_factor[4] = { 0.f, 0.f, 0.f, 0.f };
    _d3d_device_context->lpVtbl->OMSetBlendState(
      _d3d_device_context, blend_state, blend_factor, 0xffffffff
    );
    blend_state->lpVtbl->Release(blend_state);
  }
  { // atlas_load
    file_t* file = fs_open(atlas_path, "rb");
    i32 file_size = fs_size(file);
    u8* file_bytes = memory_alloc(file_size);
    result = fs_read(file, file_bytes, file_size);
    if (result == 0) {
      error(ERR_FILE_NOT_FOUND, "atlas_load fs_read");
      exit(ERR_FILE_NOT_FOUND);
    }
    // CreateTexture2D
    const D3D11_TEXTURE2D_DESC texture_desc = {
      .Width = ATLAS_WIDTH,
      .Height = ATLAS_HEIGHT,
      .MipLevels = 1,
      .ArraySize = 1,
      .Format = DXGI_FORMAT_R8G8B8A8_UNORM,
      .SampleDesc.Count = 1,
      .Usage = D3D11_USAGE_IMMUTABLE,
      .BindFlags = D3D11_BIND_SHADER_RESOURCE,
    };
    const D3D11_SUBRESOURCE_DATA subresource_data = {
      .pSysMem = file_bytes,
      .SysMemPitch = ATLAS_WIDTH * 4
    };
    ID3D11Texture2D* texture;
    result = _d3d_device->lpVtbl->CreateTexture2D(
      _d3d_device, &texture_desc, &subresource_data, &texture
    );
    if (FAILED(result)) {
      error(result, "CreateTexture2D");
      exit(result);
    }
    // CreateShaderResourceView
    const D3D11_SHADER_RESOURCE_VIEW_DESC srv_desc = {
      .Format = texture_desc.Format,
      .ViewDimension = D3D11_SRV_DIMENSION_TEXTURE2D,
      .Texture2D.MipLevels = 1
    };
    ID3D11ShaderResourceView* resource_view;
    result = _d3d_device->lpVtbl->CreateShaderResourceView(
      _d3d_device, (ID3D11Resource*)texture, &srv_desc, &resource_view
    );
    if (FAILED(result)) {
      error(result, "CreateShaderResourceView");
      exit(result);
    }
    // PSSetShaderResources
    _d3d_device_context->lpVtbl->PSSetShaderResources(_d3d_device_context, 0, 1, &resource_view);
    resource_view->lpVtbl->Release(resource_view);
    memory_free(file_bytes);
  }
  time_startup();
}
void _window_render() {
  const f64 target_frame_seconds = 1. / 60.;
  f64 timer = time_absolute();
  do {
    const f64 now = time_absolute();
    const f64 next_frame = now + target_frame_seconds;
    window_deltatime = now - timer;
    timer = now;
    if (!window_focus) {
      Sleep(target_frame_seconds * 1000U);
      continue;
    }
    _d3d_device_context->lpVtbl->ClearRenderTargetView(
      _d3d_device_context, _d3d_render_target_view, (FLOAT*)&window_bg_color
    );
    if (_d3d_buffer) {
      D3D11_MAPPED_SUBRESOURCE subresource;
      _d3d_device_context->lpVtbl->Map(
        _d3d_device_context, (ID3D11Resource*)_d3d_buffer, 0,
        D3D11_MAP_WRITE_NO_OVERWRITE, 0, &subresource
      );
      _vertices_virtual = subresource.pData;
      _indexes_virtual = subresource.pData + vertices_capacity * sizeof(vertex_t);
      _vertices_length = 0;
      _indexes_length = 0;
      window_onrender();
      _d3d_device_context->lpVtbl->Unmap(
        _d3d_device_context, (ID3D11Resource*)_d3d_buffer, 0
      );
#ifdef DEBUG
      if (_vertices_length > vertices_capacity) {
        console_fwrite("Issue: _vertices_length %d vertices_capacity %d\n",
          _vertices_length, vertices_capacity
        );
      }
      if (_indexes_length > indexes_capacity) {
        console_fwrite("Issue: _indexes_length %d indexes_capacity %d\n",
          _indexes_length, indexes_capacity
        );
      }
#endif
      _d3d_device_context->lpVtbl->DrawIndexed(_d3d_device_context, _indexes_length, 0, 0);
    }
    _d3d_swapchain->lpVtbl->Present(_d3d_swapchain, 1, 0);
    // timer
    if (next_frame > time_absolute()) {
      timeBeginPeriod(1);
      Sleep((next_frame - time_absolute()) * 1000U - 1U);
      timeEndPeriod(1);
      while (next_frame > time_absolute())
        _mm_pause();
    }
  } while (_window_id);
  if (_d3d_buffer) {
    _d3d_buffer->lpVtbl->Release(_d3d_buffer);
  }
  _d3d_render_target_view->lpVtbl->Release(_d3d_render_target_view);
  _d3d_device_context->lpVtbl->Release(_d3d_device_context);
  _d3d_device->lpVtbl->Release(_d3d_device);
  _d3d_swapchain->lpVtbl->Release(_d3d_swapchain);
}
void window_run() {
  thread_t* render_thread_id = thread_new(_window_render, 0);
  MSG msg;
  do {
    MsgWaitForMultipleObjectsEx(
      0,
      0,
      INFINITE,
      QS_ALLINPUT,
      MWMO_INPUTAVAILABLE
    );
    while (PeekMessageA(&msg, 0, 0, 0, PM_REMOVE)) {
      TranslateMessage(&msg);
      DispatchMessageA(&msg);
      if (msg.message == WM_QUIT) {
        _window_id = 0;
        thread_wait(render_thread_id);
        thread_free(render_thread_id);
        return;
      }
    }
  } while (true);
}

#endif