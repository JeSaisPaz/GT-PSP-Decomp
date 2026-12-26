#ifndef R8_DESTROY_RANGE_VIRTUAL_H
#define R8_DESTROY_RANGE_VIRTUAL_H

#include "../include/gt_types.h"

typedef void (*GtFn_R8DrvVtbl_destroy)(void *);
typedef struct R8DrvVtbl { GT_FNPTR32(GtFn_R8DrvVtbl_destroy) destroy; } R8DrvVtbl;
typedef struct R8DrvSlot28 { GT_PTR32(const R8DrvVtbl) vtable; u32 words[9]; } R8DrvSlot28;
typedef struct R8DrvSlot30 { GT_PTR32(const R8DrvVtbl) vtable; u32 words[11]; } R8DrvSlot30;
typedef struct R8DrvSlot40 { GT_PTR32(const R8DrvVtbl) vtable; u32 words[15]; } R8DrvSlot40;
typedef struct R8DrvSlot60 { GT_PTR32(const R8DrvVtbl) vtable; u32 words[23]; } R8DrvSlot60;
#ifdef __mips__
_Static_assert(sizeof(R8DrvSlot28) == 40, "R8DrvSlot28 size");
_Static_assert(sizeof(R8DrvSlot30) == 48, "R8DrvSlot30 size");
_Static_assert(sizeof(R8DrvSlot40) == 64, "R8DrvSlot40 size");
_Static_assert(sizeof(R8DrvSlot60) == 96, "R8DrvSlot60 size");
#endif

void r8_destroy_range_virtual_003e18f0(R8DrvSlot30 *first, R8DrvSlot30 *last);
void r8_destroy_range_virtual_003e193c(R8DrvSlot28 *first, R8DrvSlot28 *last);
void r8_destroy_range_virtual_003e1988(R8DrvSlot40 *first, R8DrvSlot40 *last);
void r8_destroy_range_virtual_003e19d4(R8DrvSlot60 *first, R8DrvSlot60 *last);
void r8_destroy_range_virtual_003e1b74(R8DrvSlot40 *first, R8DrvSlot40 *last);
void r8_destroy_range_virtual_003e1bc0(R8DrvSlot30 *first, R8DrvSlot30 *last);
void r8_destroy_range_virtual_003e1c0c(R8DrvSlot28 *first, R8DrvSlot28 *last);
void r8_destroy_range_virtual_003e1c58(R8DrvSlot60 *first, R8DrvSlot60 *last);

#endif
