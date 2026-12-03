// NativeXRenderer for Skylanders: Swap Force: the game's D3D entry points, for the register mode. Experimental.
//
// Swap Force's D3D library has Giants' device layout (GiantsRecomp-Android src/native_x_renderer_giants.cpp): its
// SetRenderTarget, SetDepthStencilSurface, SetIndices, SetTexture, the shader setters and SetPredication are
// instruction for instruction Giants' (device offsets included), found by runs/giants/gmatch.py (2026-11-30). Its
// Resolve takes its arguments in another order (the texture in r8): hooked for the register mode's notes only (below).

#include "native_x_renderer_swapforce.h"

#include <bit>
#include <cstring>

#include <native_x_renderer/hooks.h>

// SetRenderTarget 0x82F55AF8 (SSA 0x8229A048: 88 %, the device offsets +128), SetDepthStencilSurface 0x82F55E88
// (0x8229A3D8), ClearF 0x82F62D30 (0x822AE4C8), Present 0x82F5D018 (0x822A95C0: the front buffer in r4, its
// fetch constant at +28 as there).
NATIVE_X_RENDERER_HOOK(82F55AF8, SetRenderTarget)
NATIVE_X_RENDERER_HOOK(82F55E88, SetDepthStencilSurface)
NATIVE_X_RENDERER_HOOK(82F62D30, ClearF)
NATIVE_X_RENDERER_HOOK(82F5D018, Present)
// The draw calls, for "HUD off" (hooks/hud_toggle_hook.cpp, NativeXRenderer D163): DrawVertices and
// DrawIndexedVertices, found as SSA's (sub_8229AD58, sub_8229B170): the XDK library's functions that write a
// DRAW_INDX packet (lis -16381 / ori 8705), the same three in the same order as in SSA's library (BeginVertices,
// DrawVertices, DrawIndexedVertices).
NATIVE_X_RENDERER_HOOK(82F651B8, DrawVertices)
NATIVE_X_RENDERER_HOOK(82F655D0, DrawIndexedVertices)

// SetSurfaces 0x82F56160 (no match in Spyro's Adventure): the engine binds its render targets and depth at once,
// from a list {depth, RT0, RT1, RT2, RT3} (stw r28,12832 / r4,12816 / r7,12820 / r5,12824 / r30,12828). The calls
// NativeXRenderer knows take one surface each: each is told as SetRenderTarget(dev, i, surface) or
// SetDepthStencilSurface(dev, surface), with the registers restored for the game. Without it the register mode
// knew none of the scene's surfaces, drew into targets of the output's height and cleared others (the title
// screen's 3D background black, 2026-11-29).
REX_EXTERN(__imp__sub_82F56160);
REX_HOOK_RAW(sub_82F56160) {
  if (::native_x_renderer::detail::g_hooks_active) [[unlikely]] {
    const uint64_t r4 = ctx.r4.u64, r5 = ctx.r5.u64;
    const uint32_t list = ctx.r4.u32;
    if (list) {
      for (uint32_t i = 0; i < 5; ++i) {
        uint32_t surface;
        std::memcpy(&surface, base + list + 4 * i, 4);
        surface = std::byteswap(surface);  // big-endian guest memory
        if (!surface) continue;
        if (i == 0) {
          ctx.r4.u64 = surface;
          ::native_x_renderer::detail::Enter(::native_x_renderer::Call::kSetDepthStencilSurface, ctx, base);
        } else {
          ctx.r4.u64 = i - 1;
          ctx.r5.u64 = surface;
          ::native_x_renderer::detail::Enter(::native_x_renderer::Call::kSetRenderTarget, ctx, base);
        }
      }
    }
    ctx.r4.u64 = r4;
    ctx.r5.u64 = r5;
  }
  __imp__sub_82F56160(ctx, base);
}

// Resolve 0x82F63958 (Giants 0x823DED00): (dev, flags, rect, ?, ?, texture, point, ...), the texture in r8 and the
// destination point in r9 (Giants: r6, r7). The register mode only notes the call (its command buffer range, its
// callers) for the command processor's copy (D170), without the texture (r6 = 0): its fetch constant, noted ahead of
// the GPU, would stand for a later copy to the same address in another format (the picture broke, 2026-12-03).
REX_EXTERN(__imp__sub_82F63958);
REX_HOOK_RAW(sub_82F63958) {
  if (!::native_x_renderer::detail::g_hooks_active) [[likely]] {
    __imp__sub_82F63958(ctx, base);
    return;
  }
  const uint64_t r6 = ctx.r6.u64, r7 = ctx.r7.u64, r8 = ctx.r8.u64, r9 = ctx.r9.u64;
  ctx.r6.u64 = 0;
  ctx.r7.u64 = r9;
  ctx.r8.u64 = 0;
  ctx.r9.u64 = 0;
  ::native_x_renderer::detail::Enter(::native_x_renderer::Call::kResolve, ctx, base);
  ctx.r6.u64 = r6;
  ctx.r7.u64 = r7;
  ctx.r8.u64 = r8;
  ctx.r9.u64 = r9;
  __imp__sub_82F63958(ctx, base);
  ::native_x_renderer::detail::Leave(::native_x_renderer::Call::kResolve, ctx, base);
}

namespace swapforcerecomp {

const native_x_renderer::Profile& NativeXRendererProfile() {
  static const native_x_renderer::Profile profile = [] {
    native_x_renderer::Profile p;
    p.game = "Skylanders: Swap Force";
    p.xdk_version = "unknown (as Giants: Spyro's Adventure's layout, device fields from +12100 on shifted by 128)";
    p.output_width = 1280;
    p.output_height = 720;
    // src/hooks/ultrawide_hook.cpp widens (or for 16:10 heightens) the cameras to the window's aspect (ultrawide_fov):
    // the renderer may fill that output instead of drawing the 16:9 picture between bars (native_x_renderer_fill_screen).
    p.widens_cameras = true;
    // HUD off (D169): the draw that puts the finished scene (1040x620) into the 1280x720 output; the HUD, dialogs and menus come after it into the same target.
    static const uint64_t kSceneComposite[] = {0x1F82D1B2226A5F6Cull};
    p.scene_composite_pixel_shaders = kSceneComposite;
    p.scene_composite_pixel_shader_count = uint32_t(std::size(kSceneComposite));
    // DLSS / FSR 3.1 (NXR D171): the main 3D view is the 1040x620 scene (deferred: G-buffer, lights, then the
    // transparent objects). Its passes all run through the same render graph functions, so the upscale point is the
    // first copy of the view's size after the lighting's first pass (PS 941A9B14), the lit scene's copy before the
    // post effects. With another scene_size there is no upscale point (no DLSS or FSR, SMAA as before).
    static const uint64_t kLighting[] = {0x941A9B1420A608B2ull};
    p.view_width = 1040;
    p.view_height = 620;
    p.upscale_after_pixel_shaders = kLighting;
    p.upscale_after_pixel_shader_count = uint32_t(std::size(kLighting));
    // Its portrait's mask, drawn into the scene before the composite (black there without the HUD).
    static const uint64_t kHud[] = {0x5472A06499DE3D1Eull};
    p.hud_pixel_shaders = kHud;
    p.hud_pixel_shader_count = uint32_t(std::size(kHud));
    native_x_renderer::DeviceLayout& d = p.device;
    // The draw's flush (DrawIndexedVertices 0x823E07F8, SSA 0x8229B170: 95 %) writes the same dirty words.
    d.vs_constants_dirty = 0;
    d.ps_constants_dirty = 8;
    d.fetch_constants_dirty = 24;
    d.fetch_dirty_slot0_bit = 31;
    d.command_buffer_write = 48;
    d.fetch_constants = 1152;
    d.vs_float_constants = 1920;
    d.ps_float_constants = 6016;
    d.bool_loop_constants = 10112;
    d.register_groups = {{
        {10368, 0x2000, 16},
        {10444, 0x2100, 21},
        {10528, 0x2180, 5},
        {10548, 0x2200, 12},
        {10596, 0x2280, 21},
        {10680, 0x2300, 38},
        {10832, 0x2380, 8},
    }};
    d.fence_counter = 11036;
    d.write_back_block = 11024;
    d.flags = 11068;
    d.vertex_declaration = 12808;
    d.index_buffer = 12812;      // SetIndices 0x823D5330: lwz r30,12812(r3)
    d.render_targets = 12816;    // SetRenderTarget: addi r11,r4,3204
    d.depth_stencil = 12832;     // SetDepthStencilSurface: stw r4,12832(r3)
    d.vertex_buffers = 12836;    // SetStreamSource: addi r11,r29,3209
    d.textures = 12920;          // SetTexture 0x823D9448: addi r11,r4,3230
    d.viewport = 13024;          // the float viewport setter 0x823D2B30: stfs f31,13024(r31)
    d.pixel_shader = 13068;      // SetPixelShader 0x823DC628
    d.vertex_shader = 13072;     // SetVertexShader 0x823DC8E0
    d.predication_mask = 13084;  // SetPredication 0x823DB640
    d.tile_count = 13124;        // BeginTiling 0x823DB7B0: stw r4,13124(r3)
    d.tile_rects = 13128;
    d.inline_draw_end = 13844;   // BeginVertices 0x823DFF48
    native_x_renderer::ObjectLayout& o = p.objects;
    o.texture_fetch = 28;  // Present and SetTexture read texture+28 as in Spyro's Adventure
    o.surface_info = 24;
    o.surface_color_depth_info = 28;
    o.surface_size = 36;
    o.surface_width_minus_one = {18, 14};
    o.surface_height_minus_one = {3, 15};
    o.buffer_address = 24;
    o.buffer_size = 28;
    return p;
  }();
  return profile;
}

}  // namespace swapforcerecomp
