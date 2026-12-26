#ifndef R8U_T31PROBE_H
#define R8U_T31PROBE_H

/* Adapted in part from amt911/gran-turismo-decomp, MIT by permission (see THIRD_PARTY.md) */

#include "../include/gt_types.h"

typedef struct R8uV004281fc_0 R8uV004281fc_0;
typedef struct R8uV004281fc_1 R8uV004281fc_1;
typedef struct R8uV004281fc_2 R8uV004281fc_2;
struct R8uV004281fc_0 {
    u8 pad_0[4];
    u32 f_4;
    u32 f_8;
} __attribute__((packed, aligned(4)));
struct R8uV004281fc_1 {
    u8 pad_0[4];
    u32 f_4;
} __attribute__((packed, aligned(4)));
struct R8uV004281fc_2 {
    u8 pad_0[4];
    void * f_4;
} __attribute__((packed, aligned(4)));
typedef struct R8uV0042a514_0 R8uV0042a514_0;
struct R8uV0042a514_0 {
    u32 f_0;
} __attribute__((packed, aligned(4)));

void * r8u_fn_004281fc(R8uV004281fc_2 * value, R8uV004281fc_1 * value2, R8uV004281fc_0 * value3);
void r8u_fn_0042a514(R8uV0042a514_0 * self, R8uV0042a514_0 * other, R8uV0042a514_0 * third);

#endif
