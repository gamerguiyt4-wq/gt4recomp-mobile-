# Android: optional custom Vulkan driver (GSdx renderer only)

Status: experimental, opt-in. Tested on one phone (Galaxy A17, MediaTek MT6789, Mali-G57 MC2, Android 17).

## What it does
`libgt4gs.so` can load a custom Vulkan driver through libadrenotools. With no driver file present nothing changes.

## Use
1. Take `libvulkan_malisx2.so` out of a MaliSX2 driver pack (bmdhacks/malisx2, MIT).
2. Put exactly one `.so` in `Android/data/io.github.moesuito.gt4recomp/files/armsx2gs/gpu_driver/`.
3. Start the game. The driver and hook libraries are copied to the app's internal `code_cache`, because shared storage
   is mounted no-exec and the loader falls back to the system driver without saying so.
4. `game.log` shows `driver is malisx2` when it is active. Delete the file to go back to the system driver.

## Build
libadrenotools is used from ARMSX2's copy (`platforms/android/app/src/main/cpp/3rdparty/adrenotools` in
`moesuito/armsx2`, commit e509b17e); upstream `bylaws/libadrenotools` did not load the driver in the one build tried
before the no-exec fix, and was not retried after it.

1. Configure with `-DGT4GS_ADRENOTOOLS_DIR=<that folder>` and build `main_hook hook_impl file_redirect_hook gsl_alloc_hook`.
2. `python3 android/tools/embed_adrenotools_hooks.py <folder with the four .so> hooks.cpp`
3. Reconfigure with `-DGT4GS_HOOKS_CPP=<hooks.cpp>` and build `gt4gs`.

Without these two options the build is unchanged and the log says the loader is not built in.

## Measured (one device, not a controlled benchmark)
Car selection screen, 2x: about 6-12 FPS on the system driver, about 38 FPS with MaliSX2. On track both gave about
58-60 FPS. MaliSX2 reports in-tile framebuffer fetch, which the system driver lacks (likely cause, not proven).

## HUD
When the system hides the GPU busy share (as on this Mali), the HUD now shows GPU timestamp time per wall time.
