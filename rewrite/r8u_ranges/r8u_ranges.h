#ifndef R8U_RANGES_H
#define R8U_RANGES_H

/* Adapted in part from amt911/gran-turismo-decomp, MIT by permission (see THIRD_PARTY.md) */

#include "../include/gt_types.h"

typedef struct R8uManaged R8uManaged;
typedef struct R8uRefSlot {
    GT_PTR32(R8uManaged) slot;
} R8uRefSlot;
typedef struct R8uPair16 {
    u16 f0;
    u16 f2;
} R8uPair16;
typedef struct R8uElem12 {
    GT_PTR32(R8uManaged) f0;
    u32 f4;
    GT_PTR32(R8uManaged) f8;
} R8uElem12;
typedef struct R8uElem12Mid {
    u32 f0;
    GT_PTR32(R8uManaged) f4;
    u32 f8;
} R8uElem12Mid;
typedef struct R8uObj16 {
    GT_PTR32(R8uManaged) f0;
    u8 pad4[12];
} R8uObj16;
#ifdef __mips__
_Static_assert(sizeof(R8uRefSlot) == 4, "R8uRefSlot size");
_Static_assert(sizeof(R8uPair16) == 4, "R8uPair16 size");
_Static_assert(sizeof(R8uElem12) == 12, "R8uElem12 size");
_Static_assert(sizeof(R8uElem12Mid) == 12, "R8uElem12Mid size");
_Static_assert(sizeof(R8uObj16) == 16, "R8uObj16 size");
#endif

u32 *r8u_range_00427f34(u32 *first, u32 *last, u32 *dest);
u16 *r8u_range_00442fa4(u16 *first, u16 *last, u16 *dest);
u32 *r8u_range_00445904(u32 *first, u32 *last, u32 *dest);
u16 *r8u_range_004459c0(u16 *first, u16 *last, u16 *dest);
u32 *r8u_range_004459fc(u32 *first, u32 *last, u32 *dest);
u16 *r8u_range_00446f2c(u16 *first, u16 *last, u16 *dest);
void r8u_range_004390a4(u32 *first, u32 *last, const u32 *value);
void r8u_range_00446f08(u16 *first, u16 *last, const u16 *value);
R8uPair16 *r8u_range_00446d60(R8uPair16 *first, R8uPair16 *last, R8uPair16 *dest);
void r8u_range_00446df0(R8uPair16 *dest, u32 count, const R8uPair16 *src);
void r8u_range_0044720c(R8uPair16 *dest, u32 count, const R8uPair16 *src);
void r8u_range_00447014(R8uPair16 *first, R8uPair16 *last, const R8uPair16 *value);
void r8u_range_00446e20(u16 *dest, u32 count, const u16 *src);
void r8u_range_0044713c(u16 *dest, u32 count, const u16 *src);
void r8u_range_0044bd44(u16 *dest, u32 count, const u16 *src);
R8uRefSlot *r8u_range_00427234(R8uRefSlot *first, R8uRefSlot *last, R8uRefSlot *dest);
extern void r8u_refcopy_00257a78(R8uRefSlot *dst, R8uRefSlot *src);
R8uRefSlot *r8u_range_00431428(R8uRefSlot *first, R8uRefSlot *last, R8uRefSlot *dest);
R8uRefSlot *r8u_range_00437b54(R8uRefSlot *first, R8uRefSlot *last, R8uRefSlot *dest);
void r8u_range_00427500(R8uElem12 *first, R8uElem12 *last);
extern void r8u_release_002579ec(GT_PTR32(R8uManaged) *slot);
extern void r8u_destroy_00265d68(R8uElem12 *elem);
void r8u_range_00431198(R8uElem12Mid *first, R8uElem12Mid *last);
void r8u_range_004311dc(R8uRefSlot *first, R8uRefSlot *last);
void r8u_range_0044b218(R8uObj16 *first, R8uObj16 *last);
extern void r8u_release_obj_00360654(R8uManaged *obj);
void r8u_range_0044c744(R8uObj16 *first, R8uObj16 *last);
R8uRefSlot *r8u_range_0042ca6c(R8uRefSlot *first, R8uRefSlot *last, R8uRefSlot *dest);
extern void r8u_ref_construct_00384f44(R8uRefSlot *dst, const R8uRefSlot *src);
R8uRefSlot *r8u_range_0042cdac(R8uRefSlot *first, R8uRefSlot *last, R8uRefSlot *dest);
R8uRefSlot *r8u_range_0042ce74(R8uRefSlot *first, R8uRefSlot *last, R8uRefSlot *dest);
void r8u_range_0042cd44(R8uRefSlot *dest, u32 count, const R8uRefSlot *src);
void r8u_range_0042ced8(R8uRefSlot *first, R8uRefSlot *last, const R8uRefSlot *src);
extern void r8u_ref_assign_003815e0(R8uRefSlot *dst, const R8uRefSlot *src);

#endif
