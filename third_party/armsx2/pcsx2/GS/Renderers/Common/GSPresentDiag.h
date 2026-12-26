// Presentation counters for the GT4 Android host's diagnostics. Written by GSRenderer::VSync on the GS thread,
// read by android/armsx2gs/gt4gs_replayer.cpp. Counting only; they change no behavior.
#pragma once

#include "common/Pcsx2Types.h"

#include <atomic>

struct Gt4gsPresentDiag
{
	std::atomic<u64> total{0}, presented{0}, duplicate{0}, manual{0}, cap{0}, blank{0}, throttle{0};
};

extern Gt4gsPresentDiag g_gt4gs_present_diag;
