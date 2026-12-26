/* GT PSP EBOOT (EU UCES01245 v2.00) - p2r9 small systematic-error tail batch B. */
/* Adapted in part from amt911/gran-turismo-decomp, MIT by permission (see THIRD_PARTY.md). */
#ifndef GT_P2R9_SMALL_B_H
#define GT_P2R9_SMALL_B_H

#include "../include/gt_types.h"
#include "../include/gt_fpu.h"

/* Allegrex clz with the MIPS zero behavior: clz(0) = 32. */
static __inline__ __attribute__((unused)) u32 p2r9b_clz32(u32 x)
{
    return x ? (u32)__builtin_clz(x) : 32u;
}

/* ---- EBOOT globals (address-suffixed externs, resolved to the EBOOT copy) ---- */

/* GU display-list state block at 0x00568e00; list descriptor fields. */
extern GT_PTR32(void) gen_ptr_00568e54;   /* state+0x54: list start pointer */
extern u32   gen_data_00568e58;  /* state+0x58: list size in bytes */
extern GT_PTR32(void) gen_ptr_00568e5c;   /* state+0x5c: list write cursor */
extern GT_PTR32(void) gen_ptr_00568e60;   /* state+0x60: list end pointer */
extern u32   gen_data_00568e64;  /* state+0x64: cache writeback enabled flag */
extern GT_PTR32(void) gen_ptr_005690d0;   /* state+0x2d0: active-list reset word */

/* sceKernelDcacheWritebackAll (0x00476ad8); empty no-op on the host build. */
extern void gen_callee_00476ad8(void);

/* ---- function prototypes (one per written file) ---- */
void p2r9_small_b_00351924(u32 object, u32 first_count, u32 second_count);
void p2r9_small_b_0035508c(void *list, u32 size);
void p2r9_small_b_0038ea3c(float *hole, const float *item);

#endif
