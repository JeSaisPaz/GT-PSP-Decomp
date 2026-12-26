#ifndef R8_HOT_BATCH_61_H
#define R8_HOT_BATCH_61_H

#include "../include/gt_types.h"

typedef struct R8Counted {
    u32 pad;
    u32 count;
} R8Counted;

typedef struct R8RefPair {
    u32 word0;
    GT_PTR32(R8Counted) ref;
} R8RefPair;

_Static_assert(offsetof(R8Counted, count) == 4, "count offset");

void r8_hb61_copy_refpair_003d72c0(R8RefPair *dst, const R8RefPair *src);

#endif
