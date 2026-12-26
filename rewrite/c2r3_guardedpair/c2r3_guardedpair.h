/* GT PSP EBOOT guarded holder-assignment wrappers: prepare, check containment, then assign. */
#ifndef C2R3_GUARDEDPAIR_H
#define C2R3_GUARDEDPAIR_H
#include "../include/gt_types.h"

typedef struct R3PairWord { GT_PTR32(void) object_00; } R3PairWord;

extern u32 pair_matches_00272f20(void *object, void *prepared);
extern void holder_assign_00257ad8(R3PairWord *holder, void *object);
extern void *pair_prepare_0018981c(R3PairWord *self, const R3PairWord *source);
u32 r3gp_0018a058_guarded_pair(R3PairWord *self, const R3PairWord *source);
extern void *pair_prepare_0018f240(R3PairWord *self, const R3PairWord *source);
u32 r3gp_0018f8bc_guarded_pair(R3PairWord *self, const R3PairWord *source);
extern void *pair_prepare_00190494(R3PairWord *self, const R3PairWord *source);
u32 r3gp_001905f4_guarded_pair(R3PairWord *self, const R3PairWord *source);
extern void *pair_prepare_00195680(R3PairWord *self, const R3PairWord *source);
u32 r3gp_00195904_guarded_pair(R3PairWord *self, const R3PairWord *source);
extern void *pair_prepare_0019824c(R3PairWord *self, const R3PairWord *source);
u32 r3gp_001983e8_guarded_pair(R3PairWord *self, const R3PairWord *source);
extern void *pair_prepare_0019e4f0(R3PairWord *self, const R3PairWord *source);
u32 r3gp_0019e898_guarded_pair(R3PairWord *self, const R3PairWord *source);
extern void *pair_prepare_0019eb5c(R3PairWord *self, const R3PairWord *source);
u32 r3gp_0019f1e0_guarded_pair(R3PairWord *self, const R3PairWord *source);
extern void *pair_prepare_001a292c(R3PairWord *self, const R3PairWord *source);
u32 r3gp_001a2bb4_guarded_pair(R3PairWord *self, const R3PairWord *source);
extern void *pair_prepare_001a48f4(R3PairWord *self, const R3PairWord *source);
u32 r3gp_001a766c_guarded_pair(R3PairWord *self, const R3PairWord *source);
extern void *pair_prepare_001b0fd0(R3PairWord *self, const R3PairWord *source);
u32 r3gp_001b13e0_guarded_pair(R3PairWord *self, const R3PairWord *source);
extern void *pair_prepare_001b63e8(R3PairWord *self, const R3PairWord *source);
u32 r3gp_001b7290_guarded_pair(R3PairWord *self, const R3PairWord *source);
extern void *pair_prepare_001ba7fc(R3PairWord *self, const R3PairWord *source);
u32 r3gp_001bad34_guarded_pair(R3PairWord *self, const R3PairWord *source);
extern void *pair_prepare_001c013c(R3PairWord *self, const R3PairWord *source);
u32 r3gp_001c18d0_guarded_pair(R3PairWord *self, const R3PairWord *source);
extern void *pair_prepare_001c88d4(R3PairWord *self, const R3PairWord *source);
u32 r3gp_001c94f4_guarded_pair(R3PairWord *self, const R3PairWord *source);
#endif
