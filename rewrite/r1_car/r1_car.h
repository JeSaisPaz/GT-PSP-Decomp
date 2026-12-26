/* Gran Turismo PSP EBOOT - Range 1 car/race-operator parameter rewrites. */
#ifndef GT_R1_CAR_H
#define GT_R1_CAR_H
#include "../r1_core/r1_common.h"
/* Object whose member at +0x14 is forwarded to the initialiser. */
typedef struct MRaceSpecInit {
    u8 pad_00[0x14];
    GT_PTR32(GtObjectPrefix) member_14;
} MRaceSpecInit;

#ifdef GT_R1_32BIT_LAYOUT
_Static_assert(sizeof(MRaceSpecInit) == 0x18, "MRaceSpecInit size");
_Static_assert(offsetof(MRaceSpecInit, member_14) == 0x14, "member_14");
#endif


/* Reference slot containing the car report global pointer (0x00020774). */
typedef struct R1CarReportSlot {
    GT_PTR32(const void) value;      /* +0x00 */
} R1CarReportSlot;

#ifdef GT_R1_32BIT_LAYOUT
_Static_assert(sizeof(R1CarReportSlot) == 4, "R1CarReportSlot size");
#endif

/* Wrapper helpers (batch 2). */
void fn_str_computequicktuneperformance_0004b808(GtObjectPrefix *object);
u32 fn_str_mracefadeacto_callee_14ac(GtObjectPrefix *self, void *argument);
void *mraceoperator_getmem_callee(GtObjectPrefix *self);
extern u64 car_target_00034da8(GtObjectPrefix *object, u32 a1, u32 a2, u32 a3);
u64 car_mracespec_initialize_00034e28(MRaceSpecInit *self, u32 a1, u32 a2, u32 a3);
extern u64 car_target_00034e4c(GtObjectPrefix *object, u32 a1, u32 a2, u32 a3);
u64 car_mracespec_initialize_00034e68(MRaceSpecInit *self, u32 a1, u32 a2, u32 a3);

#endif
