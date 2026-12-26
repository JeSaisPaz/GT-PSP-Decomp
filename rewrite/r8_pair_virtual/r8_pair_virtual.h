#ifndef R8_PAIR_VIRTUAL_H
#define R8_PAIR_VIRTUAL_H

#include "../include/gt_types.h"

typedef struct R8PvPair { u32 first, second; } R8PvPair;
typedef struct R8PvSelf R8PvSelf;
typedef u64 (*R8PvSlotFn)(R8PvSelf *self, const R8PvPair *a, const R8PvPair *b, u32 a3,
                          u32 t0, u32 t1, u32 t2, const void *t3);
typedef u64 (*GtFn_R8PvVtbl_slot0)(R8PvSelf *, const R8PvPair *, const R8PvPair *, u32, u32, u32, u32, const void *);
typedef u64 (*GtFn_R8PvVtbl_slot1)(R8PvSelf *, const R8PvPair *, const R8PvPair *, u32, u32, u32, u32, const void *);
typedef u64 (*GtFn_R8PvVtbl_slot2)(R8PvSelf *, const R8PvPair *, const R8PvPair *, u32, u32, u32, u32, const void *);
typedef u64 (*GtFn_R8PvVtbl_slot3)(R8PvSelf *, const R8PvPair *, const R8PvPair *, u32, u32, u32, u32, const void *);
typedef u64 (*GtFn_R8PvVtbl_slot4)(R8PvSelf *, const R8PvPair *, const R8PvPair *, u32, u32, u32, u32, const void *);
typedef u64 (*GtFn_R8PvVtbl_slot5)(R8PvSelf *, const R8PvPair *, const R8PvPair *, u32, u32, u32, u32, const void *);
typedef u64 (*GtFn_R8PvVtbl_slot6)(R8PvSelf *, const R8PvPair *, const R8PvPair *, u32, u32, u32, u32, const void *);
typedef u64 (*GtFn_R8PvVtbl_slot7)(R8PvSelf *, const R8PvPair *, const R8PvPair *, u32, u32, u32, u32, const void *);
typedef u64 (*GtFn_R8PvVtbl_slot8)(R8PvSelf *, const R8PvPair *, const R8PvPair *, u32, u32, u32, u32, const void *);
typedef u64 (*GtFn_R8PvVtbl_slot9)(R8PvSelf *, const R8PvPair *, const R8PvPair *, u32, u32, u32, u32, const void *);
typedef u64 (*GtFn_R8PvVtbl_slot10)(R8PvSelf *, const R8PvPair *, const R8PvPair *, u32, u32, u32, u32, const void *);
typedef u64 (*GtFn_R8PvVtbl_slot11)(R8PvSelf *, const R8PvPair *, const R8PvPair *, u32, u32, u32, u32, const void *);
typedef u64 (*GtFn_R8PvVtbl_slot12)(R8PvSelf *, const R8PvPair *, const R8PvPair *, u32, u32, u32, u32, const void *);
typedef struct R8PvVtbl {
    GT_FNPTR32(GtFn_R8PvVtbl_slot0) slot0;
    GT_FNPTR32(GtFn_R8PvVtbl_slot1) slot1;
    GT_FNPTR32(GtFn_R8PvVtbl_slot2) slot2;
    GT_FNPTR32(GtFn_R8PvVtbl_slot3) slot3;
    GT_FNPTR32(GtFn_R8PvVtbl_slot4) slot4;
    GT_FNPTR32(GtFn_R8PvVtbl_slot5) slot5;
    GT_FNPTR32(GtFn_R8PvVtbl_slot6) slot6;
    GT_FNPTR32(GtFn_R8PvVtbl_slot7) slot7;
    GT_FNPTR32(GtFn_R8PvVtbl_slot8) slot8;
    GT_FNPTR32(GtFn_R8PvVtbl_slot9) slot9;
    GT_FNPTR32(GtFn_R8PvVtbl_slot10) slot10;
    GT_FNPTR32(GtFn_R8PvVtbl_slot11) slot11;
    GT_FNPTR32(GtFn_R8PvVtbl_slot12) slot12;
} R8PvVtbl;
struct R8PvSelf { GT_PTR32(const R8PvVtbl) vtbl; };
_Static_assert(sizeof(R8PvPair) == 8, "R8PvPair size");
#ifdef __mips__
_Static_assert(sizeof(R8PvSelf) == 4, "R8PvSelf size");
_Static_assert(sizeof(R8PvVtbl) == 52, "R8PvVtbl size");
#endif

u64 r8_pair_virtual_00455774(R8PvSelf *self, const R8PvPair *a, const R8PvPair *b, u32 a3, u32 t0, u32 t1, u32 unused2, u32 unused3);
u64 r8_pair_virtual_004557cc(R8PvSelf *self, const R8PvPair *a, const R8PvPair *b, u32 a3, u32 t0, u32 t1, u32 unused2, u32 unused3);
u64 r8_pair_virtual_00455824(R8PvSelf *self, const R8PvPair *a, const R8PvPair *b, u32 a3, u32 t0, u32 t1, u32 unused2, u32 unused3);
u64 r8_pair_virtual_0045587c(R8PvSelf *self, const R8PvPair *a, const R8PvPair *b, u32 a3, u32 t0, u32 t1, u32 unused2, u32 unused3);
u64 r8_pair_virtual_004558d4(R8PvSelf *self, const R8PvPair *a, const R8PvPair *b, u32 a3, u32 t0, u32 t1, u32 unused2, u32 unused3);
u64 r8_pair_virtual_0045592c(R8PvSelf *self, const R8PvPair *a, const R8PvPair *b, u32 a3, u32 t0, u32 t1, u32 unused2, u32 unused3);
u64 r8_pair_virtual_00455984(R8PvSelf *self, const R8PvPair *a, const R8PvPair *b, u32 a3, u32 t0, u32 t1, u32 unused2, u32 unused3);
u64 r8_pair_virtual_004559dc(R8PvSelf *self, const R8PvPair *a, const R8PvPair *b, u32 a3, u32 t0, u32 t1, u32 unused2, u32 unused3);
u64 r8_pair_virtual_00455a34(R8PvSelf *self, const R8PvPair *a, const R8PvPair *b, u32 a3, u32 t0, u32 t1, u32 unused2, u32 unused3);
u64 r8_pair_virtual_00455a8c(R8PvSelf *self, const R8PvPair *a, const R8PvPair *b, u32 a3, u32 t0, u32 t1, u32 unused2, u32 unused3);
u64 r8_pair_virtual_00455ae4(R8PvSelf *self, const R8PvPair *a, const R8PvPair *b, u32 a3, u32 t0, u32 t1, u32 unused2, u32 unused3);
u64 r8_pair_virtual_00456378(R8PvSelf *self, const R8PvPair *a, const R8PvPair *b, u32 a3, u32 t0, u32 t1, u32 unused2, u32 unused3);
u64 r8_pair_virtual_004563d0(R8PvSelf *self, const R8PvPair *a, const R8PvPair *b, u32 a3, u32 t0, u32 t1, u32 unused2, u32 unused3);
u64 r8_pair_virtual_00456428(R8PvSelf *self, const R8PvPair *a, const R8PvPair *b, u32 a3, u32 t0, u32 t1, u32 unused2, u32 unused3);
u64 r8_pair_virtual_00456480(R8PvSelf *self, const R8PvPair *a, const R8PvPair *b, u32 a3, u32 t0, u32 t1, u32 unused2, u32 unused3);
u64 r8_pair_virtual_004564d8(R8PvSelf *self, const R8PvPair *a, const R8PvPair *b, u32 a3, u32 t0, u32 t1, u32 unused2, u32 unused3);

#endif
