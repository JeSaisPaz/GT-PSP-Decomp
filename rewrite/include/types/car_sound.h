/* Shared car/engine sound layout types (EU UCES01245 v2.00, guest 32-bit layout).
 * Consolidated from verified offsets in rewrite/c2r3_small1, c2r3_small2, and r6_scene. */
#ifndef GT_TYPES_CAR_SOUND_H
#define GT_TYPES_CAR_SOUND_H

#include "../gt_types.h"

/* Sound channel handle/state slot (0x002cc7b8..0x0030cfff). */
typedef struct GtCarSoundChannel {
    u8 pad_000[0x10];
    s32 state_10; /* +0x10 */
} GtCarSoundChannel;
_Static_assert(offsetof(GtCarSoundChannel, state_10) == 0x10, "GtCarSoundChannel state_10");

/* Sound owner flags view (c2r3_small1 / c2r3_small2). */
typedef struct GtCarSoundOwner {
    u8 pad_000[0x13c];
    u32 flags_13c; /* +0x13c */
} GtCarSoundOwner;
_Static_assert(offsetof(GtCarSoundOwner, flags_13c) == 0x13c, "GtCarSoundOwner flags_13c");

#endif /* GT_TYPES_CAR_SOUND_H */
