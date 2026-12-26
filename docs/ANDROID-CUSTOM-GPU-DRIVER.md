# Android: optional custom Vulkan driver (MaliSX2)

Status: experimental, opt-in. Tested on one phone (Galaxy A17, Mali-G57 MC2, Android 17).

## What it does
`libgt4gs.so` can load a custom Vulkan driver through libadrenotools (taken from ARMSX2's vendored copy,
BSD-2-Clause). With no driver file present nothing changes: the system driver is used.

## How to use
1. Get `libvulkan_malisx2.so` from a MaliSX2 driver pack (bmdhacks/malisx2, MIT).
2. Put exactly one `.so` in `<data root>/armsx2gs/gpu_driver/`, where the data root is
   `/storage/emulated/0/Android/data/io.github.moesuito.gt4recomp/files/`.
3. Start the game. The first start copies the driver and the hook libraries into the app's internal
   `code_cache` (shared storage is mounted no-exec, and the loader falls back silently there).
4. Check `game.log`: `driver is malisx2` and `fbfetch=yes(in-tile)` mean it is active.
   `Mali GPU not running malisx2` means the system driver is still in use.
Delete the file to go back to the system driver.

## Measured (single device, not a controlled benchmark)
Car selection screen, 2x: 5.7 FPS (~171 ms/frame) on the system driver, about 37 FPS (~26 ms) with MaliSX2.
On track at 2x without the 30 FPS cap: about 55 FPS. Hypothesis: the gain comes from in-tile framebuffer fetch.

## Limits
- GPU usage is not shown by the overlay (`n/a`), so no GPU-load comparison yet.
- MaliSX2 needs the Arm kbase kernel driver, so other GPUs (Adreno, PowerVR) are not covered.
- The hook libraries are built in CI from ARMSX2's vendored libadrenotools and embedded in `libgt4gs.so`.

## Test knob
`[GT4GS] FramesInFlight = N` in armsx2-gs.ini (default 2, 1..8) sets how many frames the game may run ahead of the GS thread. Experiment for the 1x car-selection gap vs original ARMSX2.
