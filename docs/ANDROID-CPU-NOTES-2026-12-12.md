# Android CPU notes from a Galaxy A17 (2026-12-12)

Read-only notes, no game-side code was changed or built. Device: SM-A175F, MediaTek MT6789 (Helio G99: 2 Cortex-A76 class big cores
at up to 2.2 GHz plus 6 little cores), Mali-G57 MC2, Android 17, ARMSX2 GS on Vulkan, rc15 APK with only `libgt4gs.so` rebuilt.
Labels: Confirmed = read in a log or the code; Hypothesis = needs a build and a measurement on the device.

## What the phone logs say (Confirmed)

- After the GS queue change (`EE gs_drain` 7-11 ms to 0.7-4.3 ms) the game runs at about 97% of full speed in the race scene; the
  EE thread is the limit, with the two big cores shared by the EE thread, the GS thread and the VU1 worker.
- Average per frame in the first 30 s of a 2x session (menus and start, not the heaviest scene), thread CPU 11.4 ms in total:
  `ee_dispatch` 4.85 ms, `iop_run` 1.51 ms, `kernel_service` 1.15 ms, `vif_gif` 1.07 ms, `run_due_events` 0.13 ms, `vu0_aot` 0.11 ms,
  `pacing_wait` 4.99 ms (the sleep that shows the headroom in that window). 585 syscalls and 45 thread switches per frame cost
  about 0.2 ms, so they are not the problem.
- In the heaviest race scenes the pacing wait is zero and the frame is 17-21 ms of work, against 16.7 ms.

## Points worth the owner's time (all from the repo's own documents)

1. **`fp4` has no NEON form (Confirmed in `native/fp4.hpp`: only `__SSE4_1__` and a scalar fallback).** The repo says the scalar form
   "costs about a fifth of EE time in races" (`docs/ANDROID-PORT-PLAN.md` line 121; `docs/ANDROID-PERFORMANCE-PLAN.md` ranks it #2,
   "the biggest single CPU win", with a bit-exact integer design in section 2). It is a header compiled into the translated EE units,
   so it needs a rebuild of the game library and the identity fixture; I could not do either. If rc15 already has it, ignore this.
2. **Android is built `-O2` with no LTO, no PGO and no `-mtune`** (`android/native/configure-android.cmd`; `ANDROID-PERFORMANCE-PLAN.md`
   section 1.6 to 1.8 and the table rows 3, 6 and 10 estimate a few % to 10% for ThinLTO and 10-20% for an Android PGO profile,
   both labelled Hypothesis). The Windows builds already use ThinLTO and PGO. On a phone with only two big cores this is the kind of
   gain that could close the last 3% and the heavy-scene dips. Needs the private library to build.
3. **The GS side already gave the measured win** (the queue change: one copy, recycled buffers, no needless wake-ups); nothing else
   in `gt4gs` showed a gain on this phone (GS back thread, ADPF hints, FSR1 and the MaliSX2 driver were all tried or studied).
4. **Car selection at 2x is GPU bound** (about 175 ms/frame, GPU 99%, path 1 about 3.6 MB per frame with 2000+ records), on a GPU that
   reports no framebuffer fetch (`fbfetch=NO(barrier-fallback)`). Row 7 and 9 of the performance plan (barriers, attachment access)
   are the route; I could not profile the GPU here.

## What I could not do

Build or test anything inside `libgt4.so` (the translated game, the runtime and its private pinned library). Items 1 and 2 need that.
