/*
 * Shared MRaceOperator / RaceOperator class types (guest 32-bit layout,
 * 0x208e4-0x25200). Owner: Race3 (race setup and rules).
 */
#ifndef GT_TYPES_MRACEOPERATOR_H
#define GT_TYPES_MRACEOPERATOR_H

#include "../gt_types.h"
#include "car_parameter.h"
#include "driver_parameter.h"
#include "mraceparameter.h"

/* One participant slot (0x188 bytes). */
typedef struct RaceOperatorSlot {
    u8 unk_00[0x15];                   /* +0x00..0x14 */
    u8 unk_15;                         /* +0x15 (writeback enable / disabled) */
    u8 active;                         /* +0x16 */
    u8 theater;                        /* +0x17 */
    s32 account_point;                 /* +0x18 */
    s32 account_slot_id;               /* +0x1C */
    s32 ride_slot_id;                  /* +0x20 */
    u8 unk_24[4];                      /* +0x24 */
    s32 param_handle_28;               /* +0x28 */
    s32 param_handle_2c;               /* +0x2C */
    u8 unk_30[8];                      /* +0x30 */
    u32 personal_id_low;               /* +0x38 */
    u32 personal_id_high;              /* +0x3C */
    u8 driver_valid[2];                /* +0x40 */
    u8 unk_42[2];                      /* +0x42 */
    s32 driver_slot_id[2];             /* +0x44 */
    s32 field_4c;                      /* +0x4C: 3 when slot id -1, else 1 */
    CarParameterHandle car_parameter;  /* +0x50 */
    CarDriverParameterHandle driver[2];/* +0x58, +0x88 */
    CarDriverParameterHandle other_driver[2]; /* +0xB8, +0xE8 */
    s32 other_slot_id[2];              /* +0x118 */
    CarParameterHandle saved_car_parameter; /* +0x120 */
    u8 unk_128[0x60];                  /* +0x128..+0x187 */
} RaceOperatorSlot;

typedef struct RaceOperatorMemoryAssign {
    u32 word[7];                       /* +0x00..+0x1B, 28 bytes */
} RaceOperatorMemoryAssign;

/* Series course code entry: low/high 32-bit words (getter 0x57CA8 loads the
 * 64-bit value at +0x38 + 8*i). */
typedef struct RaceOperatorCourseCode {
    u32 low;                           /* +0x00 */
    u32 high;                          /* +0x04 */
} RaceOperatorCourseCode;

/* Ref-counted pair stored at RaceOperatorData+0x78: {value, owner}; clear
 * releases it through owner->vtbl slot 0 (0x57C3C8). */
typedef struct RaceOperatorPairOwner RaceOperatorPairOwner;
typedef void (*GtFn_RaceOperatorPairOwnerVtbl_release)(RaceOperatorPairOwner *, void *);
typedef struct RaceOperatorPairOwnerVtbl {
    GT_FNPTR32(GtFn_RaceOperatorPairOwnerVtbl_release) release; /* +0x00 */
} RaceOperatorPairOwnerVtbl;
struct RaceOperatorPairOwner {
    GT_PTR32(const RaceOperatorPairOwnerVtbl) vtbl; /* +0x00 */
};
typedef struct RaceOperatorPair {
    GT_PTR32(void) value;                       /* +0x00 */
    GT_PTR32(RaceOperatorPairOwner) owner;      /* +0x04 */
} RaceOperatorPair;

struct OrganizerHandle;

typedef struct RaceOperatorData {
    GT_PTR32(RaceOperatorSlot) slots;           /* +0x00 */
    s32 slot_count;                    /* +0x04 */
    u32 unk_08;                        /* +0x08 */
    s32 window_max;                    /* +0x0C */
    s32 representative_slot_id;        /* +0x10 */
    u8 expand_memory;                  /* +0x14 */
    u8 replay_flag_15;                 /* +0x15 */
    u8 replay_mode;                    /* +0x16 */
    u8 theater;                        /* +0x17 */
    u8 with_ghost;                     /* +0x18 */
    u8 has_race_build;                 /* +0x19 */
    u8 unk_1a[2];                      /* +0x1A..+0x1B */
    s32 f_1c;                          /* +0x1C: clear sets -1 */
    s32 f_20;                          /* +0x20: clear sets -1 */
    u8 unk_24[4];                      /* +0x24..+0x27 */
    u32 personal_id_low;               /* +0x28 */
    u32 personal_id_high;              /* +0x2C */
    s32 max_series_race;               /* +0x30 */
    s32 current_series_race;           /* +0x34 */
    RaceOperatorCourseCode series_course_code[8]; /* +0x38: up to 8 codes */
    GT_PTR32(RaceOperatorPair) unk_78;          /* +0x78: pair released by clear */
    GT_PTR32(RaceParameterHandle) race_parameter; /* +0x7C */
    GT_PTR32(void) game_condition;              /* +0x80 */
    GT_PTR32(void) gadget_condition;            /* +0x84 */
    GT_PTR32(void) race_build_parameter;        /* +0x88 */
    u8 unk_8c[4];                      /* +0x8C..+0x8F */
    RaceOperatorMemoryAssign memory_assign[6]; /* +0x90..+0x137 */
} RaceOperatorData;

typedef struct GtMutexOpaque {
    u32 words[10];                     /* 40 bytes, 32-bit thread lock */
} GtMutexOpaque;

struct OrganizerData;

typedef struct RaceOperatorHandle {
    GT_PTR32(RaceOperatorData) data;            /* +0x00 */
    GT_PTR32(struct OrganizerHandle) organizer; /* +0x04 */
    GtMutexOpaque lock;                /* +0x08..0x2F */
} RaceOperatorHandle;

typedef struct MRaceOperator {
    u32 base_00[5];                    /* +0x00 */
    GT_PTR32(RaceOperatorHandle) handle;        /* +0x14 */
} MRaceOperator;

_Static_assert(sizeof(RaceOperatorMemoryAssign) == 0x1C, "memory assign block");
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(sizeof(RaceOperatorSlot) == 0x188, "RaceOperatorSlot size");
_Static_assert(sizeof(RaceOperatorData) == 0x138, "RaceOperatorData size");
_Static_assert(offsetof(RaceOperatorSlot, active) == 0x16, "slot active");
_Static_assert(offsetof(RaceOperatorSlot, account_point) == 0x18, "slot account point");
_Static_assert(offsetof(RaceOperatorSlot, personal_id_low) == 0x38, "slot personal id");
_Static_assert(offsetof(RaceOperatorSlot, car_parameter) == 0x50, "slot car parameter");
_Static_assert(offsetof(RaceOperatorSlot, other_slot_id) == 0x118, "slot other ids");
_Static_assert(offsetof(RaceOperatorSlot, saved_car_parameter) == 0x120, "slot saved car");
_Static_assert(offsetof(RaceOperatorData, f_1c) == 0x1c, "operator f_1c");
_Static_assert(offsetof(RaceOperatorData, f_20) == 0x20, "operator f_20");
_Static_assert(offsetof(RaceOperatorData, memory_assign) == 0x90, "operator memory plan");
_Static_assert(sizeof(RaceOperatorCourseCode) == 8, "course code size");
_Static_assert(offsetof(RaceOperatorData, series_course_code) == 0x38, "series course code");
_Static_assert(offsetof(RaceOperatorData, unk_78) == 0x78, "operator pair field");
_Static_assert(sizeof(RaceOperatorPair) == 8, "operator pair size");
_Static_assert(sizeof(RaceOperatorHandle) == 0x30, "RaceOperatorHandle size");
_Static_assert(sizeof(MRaceOperator) == 0x18, "MRaceOperator script object size");
_Static_assert(offsetof(MRaceOperator, handle) == 0x14, "MRaceOperator handle");
#endif

#endif /* GT_TYPES_MRACEOPERATOR_H */
