// SPDX-FileCopyrightText: © 2026 Tenstorrent USA, Inc.
//
// SPDX-License-Identifier: Apache-2.0

#if defined(COMPILE_FOR_TRISC)

#if COMPILE_FOR_TRISC == 0
#include "tt_metal/impl/dispatch/kernels/cq_realtime_profiler_dispatch_subordinate.hpp"
#endif
#if COMPILE_FOR_TRISC == 1 && defined(DISPATCH_TELEMETRY_DISABLED) && !DISPATCH_TELEMETRY_DISABLED
#include "api/compute/compute_kernel_api.h"
#include "tt_metal/impl/dispatch/kernels/cq_telemetry_dispatch_subordinate.hpp"
#endif

void kernel_main() {
#if COMPILE_FOR_TRISC == 0
    dispatch_subordinate_realtime_profiler();
#elif COMPILE_FOR_TRISC == 1 && defined(DISPATCH_TELEMETRY_DISABLED) && !DISPATCH_TELEMETRY_DISABLED
    cq_dispatch::SubordinateTelemetry<
        FIRST_STREAM_INDEX,
        TOTAL_SUB_DEVICES,
        NUM_WORKER_CORES,
        DISPATCH_TELEMETRY_ADDR,
        DISPATCH_TELEMETRY_CONTROL_ADDR>
        telemetry;
    auto control =
        reinterpret_cast<volatile tt_l1_ptr tt::tt_metal::dispatch_telemetry_types::DispatchTelemetryControl*>(
            DISPATCH_TELEMETRY_CONTROL_ADDR);
    telemetry.initialize();
    while (control->compute_terminate == 0) {
        telemetry.sample();
    }
#endif
}

#endif
