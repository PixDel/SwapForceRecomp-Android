// The render thread's wait for the GPU before each frame.
//
// sub_82515D68 (igRenderContext's frame) spins before it presents: it asks the D3D device how many
// frames the GPU hasn't finished (sub_82F5CB30: the device's +16968 minus +16976) until none is left,
// in a loop without a sleep (loc_82515E6C .. bge at 0x82515E84). On the console that's a short wait;
// on the Ayn Thor it was 85 % of the render thread's time (simpleperf, 2026-11-30: 58 % in
// sub_82515D68, 27 % in sub_82F5CB30) on the fastest core.
//
// The wait itself is needed: skipping it (the engine's own way when the byte at +2651 of its render
// context is 0, gpu_frame_wait = false) let the engine reuse buffers the GPU still read: the HUD broke
// up, black blocks and streaks (Thor, 640x384). So the loop stays, but sleeps between its questions
// (GpuFrameWaitSpinHook), and gpu_frame_lead lets the CPU run that many frames ahead (testing).

#include <rex/cvar.h>
#include <rex/logging.h>
#include <rex/ppc/context.h>

#include <atomic>
#include <chrono>
#include <thread>

REXCVAR_DEFINE_BOOL(gpu_frame_wait, true, "Graphics",
                    "Testing: false skips the render thread's wait until the GPU has finished every frame "
                    "(breaks the picture: the engine reuses buffers the GPU still reads)")
    .lifecycle(rex::cvar::Lifecycle::kHotReload);
REXCVAR_DEFINE_INT32(gpu_frame_lead, 0, "Graphics",
                     "Testing: frames the render thread may run ahead of the GPU (0: as the game, none)")
    .range(0, 2)
    .lifecycle(rex::cvar::Lifecycle::kHotReload);
REXCVAR_DEFINE_BOOL(gpu_frame_wait_sleep, true, "Graphics",
                    "The render thread's wait for the GPU sleeps between its questions instead of spinning")
    .lifecycle(rex::cvar::Lifecycle::kHotReload);

// Before 0x82515E64 (cmplwi cr6,r11,0): r11 is the context's "wait for the GPU" byte.
void GpuFrameWaitHook(PPCRegister& r11) {
  if (REXCVAR_GET(gpu_frame_wait) || r11.u32 == 0) return;
  static std::atomic<int> logged{0};
  if (logged.fetch_add(1) < 1) REXLOG_INFO("GPU frame wait: skipped (gpu_frame_wait = false)");
  r11.u64 = 0;
}

// Before 0x82515E80 (cmplwi cr6,r10,1; bge loc_82515E6C): r10 is the number of frames the GPU hasn't
// finished. At least one: the loop asks again; this sleeps a little first.
void GpuFrameWaitSpinHook(PPCRegister& r10) {
  const int32_t lead = REXCVAR_GET(gpu_frame_lead);
  if (lead > 0 && r10.u32 <= uint32_t(lead)) {
    r10.u64 = 0;
    return;
  }
  if (r10.u32 >= 1 && REXCVAR_GET(gpu_frame_wait_sleep)) {
    std::this_thread::sleep_for(std::chrono::microseconds(250));
  }
}
