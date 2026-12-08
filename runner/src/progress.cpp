#include "progress.h"

#include <algorithm>
#include <atomic>
#include <mutex>

namespace {

std::mutex g_mutex;
double g_outer_begin = 0, g_outer_end = 1;  // nds_progress_stage's
double g_begin = 0, g_end = 1;              // the part reported in
std::atomic<double> g_value{0};

}  // namespace

void nds_progress_stage(double begin, double end) {
    std::lock_guard<std::mutex> lock(g_mutex);
    g_begin = std::clamp(begin, 0.0, 1.0);
    g_end = std::clamp(end, g_begin, 1.0);
    g_outer_begin = g_begin;
    g_outer_end = g_end;
    g_value.store(g_begin);
}

void nds_progress_part(double from, double to) {
    std::lock_guard<std::mutex> lock(g_mutex);
    const double span = g_outer_end - g_outer_begin;
    g_begin = g_outer_begin + span * std::clamp(from, 0.0, 1.0);
    g_end = g_outer_begin + span * std::clamp(to, from, 1.0);
    g_value.store(g_begin);
}

void nds_progress_step(size_t done, size_t total) {
    std::lock_guard<std::mutex> lock(g_mutex);
    const double f = total ? std::min(1.0, double(done) / double(total)) : 1.0;
    g_value.store(g_begin + (g_end - g_begin) * f);
}

double nds_progress_value() { return g_value.load(); }

void nds_progress_reset() {
    std::lock_guard<std::mutex> lock(g_mutex);
    g_outer_begin = g_begin = 0;
    g_outer_end = g_end = 1;
    g_value.store(0);
}
