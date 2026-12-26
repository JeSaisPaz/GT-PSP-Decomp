#ifndef R8_HOT_BATCH_172_H
#define R8_HOT_BATCH_172_H

#include "../include/gt_types.h"

typedef struct R8FloatAt8 {
    u8 pad[8];
    float value;
} R8FloatAt8;

_Static_assert(offsetof(R8FloatAt8, value) == 8, "value offset");

float r8_hb172_abs_float_at8_0044e4cc(const R8FloatAt8 *obj);

#endif
