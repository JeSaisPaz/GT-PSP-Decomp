/* Results of shim_caller_run (native_shim_tests). */
#ifndef GT_NATIVE_SHIM_CALLER_H
#define GT_NATIVE_SHIM_CALLER_H

#include "gt_types.h"

#ifdef __cplusplus
extern "C" {
#endif

struct ShimCallerResults {
    u32 time_low;
    s64 time_wide;
    s32 fd;
    s64 size;
    s64 seek;
    s32 nread;
    s32 close;
    s32 missing;
    char text[64];
};

void shim_caller_run(char *guest_scratch, struct ShimCallerResults *out);

#ifdef __cplusplus
}
#endif

#endif
