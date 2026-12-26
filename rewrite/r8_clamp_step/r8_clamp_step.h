#ifndef R8_CLAMP_STEP_H
#define R8_CLAMP_STEP_H

#include "../include/gt_types.h"

typedef struct R8ClampLimits {
    u32 add_lo;
    u32 add_hi;
    u32 lower;
    u32 upper;
} R8ClampLimits;

_Static_assert(sizeof(R8ClampLimits) == 16, "R8ClampLimits size");
u32 r8_clamp_step_0043beb8(const R8ClampLimits *limits, u32 *p);
u32 r8_clamp_step_0043c15c(const R8ClampLimits *limits, u32 *p);
u32 r8_clamp_step_0043c22c(const R8ClampLimits *limits, u32 *p);
u32 r8_clamp_step_0043c294(const R8ClampLimits *limits, u32 *p);
u32 r8_clamp_step_0043c2fc(const R8ClampLimits *limits, u32 *p);
u32 r8_clamp_step_0043c364(const R8ClampLimits *limits, u32 *p);
u32 r8_clamp_step_0043c45c(const R8ClampLimits *limits, u32 *p);
u32 r8_clamp_step_0043c5d4(const R8ClampLimits *limits, u32 *p);
u32 r8_clamp_step_0043c63c(const R8ClampLimits *limits, u32 *p);
u32 r8_clamp_step_0043c7b4(const R8ClampLimits *limits, u32 *p);
u32 r8_clamp_step_0043c89c(const R8ClampLimits *limits, u32 *p);
u32 r8_clamp_step_0043cdec(const R8ClampLimits *limits, u32 *p);
u32 r8_clamp_step_0043ce54(const R8ClampLimits *limits, u32 *p);
u32 r8_clamp_step_0043cf3c(const R8ClampLimits *limits, u32 *p);
u32 r8_clamp_step_0043d00c(const R8ClampLimits *limits, u32 *p);
u32 r8_clamp_step_0043d074(const R8ClampLimits *limits, u32 *p);
u32 r8_clamp_step_0043d0dc(const R8ClampLimits *limits, u32 *p);
u32 r8_clamp_step_0043d1d4(const R8ClampLimits *limits, u32 *p);
u32 r8_clamp_step_0043d23c(const R8ClampLimits *limits, u32 *p);
u32 r8_clamp_step_0043d2a4(const R8ClampLimits *limits, u32 *p);
u32 r8_clamp_step_0043d444(const R8ClampLimits *limits, u32 *p);
u32 r8_clamp_step_0043d4ac(const R8ClampLimits *limits, u32 *p);
u32 r8_clamp_step_0043d76c(const R8ClampLimits *limits, u32 *p);
u32 r8_clamp_step_0043d7d4(const R8ClampLimits *limits, u32 *p);
u32 r8_clamp_step_0043d83c(const R8ClampLimits *limits, u32 *p);
u32 r8_clamp_step_0043d99c(const R8ClampLimits *limits, u32 *p);
u32 r8_clamp_step_0043dafc(const R8ClampLimits *limits, u32 *p);
u32 r8_clamp_step_00441d0c(const R8ClampLimits *limits, u32 *p);

u32 r8_clamp_step_0043c1c4(const R8ClampLimits *limits, u32 *p);
u32 r8_clamp_step_0043cfa4(const R8ClampLimits *limits, u32 *p);
u32 r8_clamp_step_0043d30c(const R8ClampLimits *limits, u32 *p);
u32 r8_clamp_step_0043d374(const R8ClampLimits *limits, u32 *p);
u32 r8_clamp_step_0043d3dc(const R8ClampLimits *limits, u32 *p);
u32 r8_clamp_step_0043d5a4(const R8ClampLimits *limits, u32 *p);
u32 r8_clamp_step_0043d60c(const R8ClampLimits *limits, u32 *p);
u32 r8_clamp_step_0043d674(const R8ClampLimits *limits, u32 *p);
u32 r8_clamp_step_0043d934(const R8ClampLimits *limits, u32 *p);
u32 r8_clamp_step_0043da04(const R8ClampLimits *limits, u32 *p);
#endif
