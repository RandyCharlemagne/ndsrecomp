#pragma once

#include <cstddef>

// Progress of the long step running now (unpacking a ROM, converting it to
// the build's release), for a window to show. Any thread reports, any
// thread reads; reporting with nobody showing it costs nothing.

// The part of the whole (0..1) the work reported next covers.
void nds_progress_stage(double begin, double end);
// A part of the span the last nds_progress_stage set, from..to of it: for
// work that is itself in steps.
void nds_progress_part(double from, double to);
// `done` of `total` within the current stage or part.
void nds_progress_step(size_t done, size_t total);
// The whole, 0..1.
double nds_progress_value();
// Back to 0, the stage the whole.
void nds_progress_reset();
