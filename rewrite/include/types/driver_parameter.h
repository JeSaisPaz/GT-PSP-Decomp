/*
 * Shared CarDriverParameter class types (guest 32-bit layout, 0x92cb0-0x93d9c).
 * Owner: Garage3. All rewrites that touch MCarDriverParameter include this header.
 */
#ifndef GT_TYPES_DRIVER_PARAMETER_H
#define GT_TYPES_DRIVER_PARAMETER_H

#include "../gt_types.h"

/* Packed driver state at CarDriverParameterData +0x8c (14 bytes). */
typedef struct CarDriverParameterState {
    s8 unk_08c;                /* +0x00 */
    s8 manual;                 /* +0x01 (data +0x8d) */
    s8 assist_tcs;             /* +0x02 (data +0x8e) */
    s8 assist_asm;             /* +0x03 (data +0x8f) */
    s8 steering_assist_type;   /* +0x04 (data +0x90) */
    u8 unk_091;                /* +0x05 */
    s8 active_steering;        /* +0x06 (data +0x92) */
    s8 active_brake_level;     /* +0x07 (data +0x93) */
    s8 physics_pro;            /* +0x08 (data +0x94) */
    s8 academy_flag;           /* +0x09 (data +0x95) */
    u8 unk_096;                /* +0x0a */
    s8 assist_4was;            /* +0x0b (data +0x97) */
    u8 unk_098;                /* +0x0c */
    u8 rta_unadjustable;       /* +0x0d (data +0x99) */
} CarDriverParameterState;

typedef struct CarDriverParameterData {
    char display_name[0x80];   /* +0x000 */
    char region[8];            /* +0x080 */
    u32 user_number;           /* +0x088: raw u32 */
    CarDriverParameterState state; /* +0x08c..+0x099 */
    u8  unk_09a[2];            /* +0x09a..+0x09b */
    u32 type;                  /* +0x09c: big-endian */
    u32 player_number;         /* +0x0a0: big-endian */
    u32 driver_number;         /* +0x0a4: big-endian, nonzero test in 0x9317c */
    u8  ai_second;             /* +0x0a8 (setAISkill second arg) */
    u8  unk_0a9[2];            /* +0x0a9..+0x0aa */
    u8  ai_first;              /* +0x0ab (setAISkill first arg) */
    u8  unk_0ac;               /* +0x0ac */
    u8  ai_grove_level;        /* +0x0ad */
    u8  unk_0ae;               /* +0x0ae */
    u8  ai_level;              /* +0x0af (setAILevel % + 1) */
    s8  special_near;          /* +0x0b0 */
    s8  special_driver_model_identity; /* +0x0b1 */
    u8  unk_0b2[6];            /* +0x0b2..+0x0b7 */
} CarDriverParameterData;
typedef CarDriverParameterData GtCarDriverParameterData;

/* 0xc0-byte serialized driver slot: 184-byte data record plus 8 trailing bytes. */
typedef struct CarDriverParameterRecord {
    CarDriverParameterData data;  /* +0x00..+0xb7 */
    u8 pad_b8[8];                 /* +0xb8..+0xbf */
} CarDriverParameterRecord;
_Static_assert(sizeof(CarDriverParameterRecord) == 0xc0, "CarDriverParameterRecord size");

typedef struct CarDriverParameterProfileTail {
    u8 tag;                       /* +0x00 */
    u8 f_01;                      /* +0x01 */
    u8 f_02;                      /* +0x02 */
    u8 f_03;                      /* +0x03 */
} CarDriverParameterProfileTail;
_Static_assert(sizeof(CarDriverParameterProfileTail) == 4, "CarDriverParameterProfileTail size");

/* Embedded profile record at handle +0x08 (0x24 bytes; 0x92d7c/0x92d94/0x92e38). */
typedef struct CarDriverParameterProfile {
    u32 f_00;                     /* +0x00 */
    u32 f_04;                     /* +0x04 */
    u8  text_08[0x18];            /* +0x08..+0x1f: controller/name label bytes */
    CarDriverParameterProfileTail tail; /* +0x20..+0x23 */
} CarDriverParameterProfile;
_Static_assert(sizeof(CarDriverParameterProfile) == 0x24, "CarDriverParameterProfile size");
_Static_assert(offsetof(CarDriverParameterProfile, tail) == 0x20, "CarDriverParameterProfile tail");

typedef struct CarDriverParameterDispatch CarDriverParameterDispatch;
typedef struct CarDriverParameterCreated CarDriverParameterCreated;

typedef void (*GtFn_CarDriverParameterOwnerVtbl_release)(void *, void *);
typedef struct CarDriverParameterOwnerVtbl {
    GT_FNPTR32(GtFn_CarDriverParameterOwnerVtbl_release) release; /* +0x00 */
} CarDriverParameterOwnerVtbl;

typedef struct CarDriverParameterOwner {
    GT_PTR32(const CarDriverParameterOwnerVtbl) vtbl; /* +0x00 */
} CarDriverParameterOwner;

typedef struct CarDriverParameterHandle {
    GT_PTR32(CarDriverParameterData) data; /* +0x00 */
    GT_PTR32(CarDriverParameterOwner) owner; /* +0x04: class/owner descriptor */
    CarDriverParameterProfile profile; /* +0x08..+0x2b */
    u8 pad_2c[4];                 /* +0x2c..+0x2f (allocated 0x30 by 0x4b37c) */
} CarDriverParameterHandle;

typedef CarDriverParameterCreated *(*CarDriverParameterFactory)(void *context,
                                                                CarDriverParameterHandle *driver,
                                                                u32 a, u32 b, u8 flag);

struct CarDriverParameterDispatch {
    GT_PTR32(void) context;                    /* +0x00 */
    GT_FNPTR32(CarDriverParameterFactory) handlers[3]; /* +0x04..+0x0f (type 0..2) */
};

struct CarDriverParameterCreated {
    u8 pad_00[0x20];                  /* +0x00: factory object fields */
    CarDriverParameterHandle handle;  /* +0x20 */
};

/* Driver query scratch used by 0x93190 and the 0x12d... helpers (32 bytes). */
typedef struct CarDriverParameterQuery {
    u32 words[8];                     /* +0x00..+0x1f */
} CarDriverParameterQuery;
_Static_assert(sizeof(CarDriverParameterQuery) == 0x20, "CarDriverParameterQuery size");
#if GT_GUEST_LAYOUT
_Static_assert(sizeof(CarDriverParameterDispatch) == 0x10, "CarDriverParameterDispatch size");
#endif
typedef CarDriverParameterHandle GtCarDriverParameterHandle;
typedef CarDriverParameterHandle CarDriverParameter;

_Static_assert(offsetof(CarDriverParameterState, assist_tcs) == 0x02, "state assist_tcs");
_Static_assert(offsetof(CarDriverParameterState, steering_assist_type) == 0x04, "state steering_assist_type");
_Static_assert(offsetof(CarDriverParameterState, active_brake_level) == 0x07, "state active_brake_level");
_Static_assert(offsetof(CarDriverParameterState, academy_flag) == 0x09, "state academy_flag");
_Static_assert(offsetof(CarDriverParameterState, assist_4was) == 0x0b, "state assist_4was");
_Static_assert(offsetof(CarDriverParameterState, rta_unadjustable) == 0x0d, "state rta_unadjustable");
_Static_assert(offsetof(CarDriverParameterData, state) == 0x8c, "data state");
_Static_assert(sizeof(CarDriverParameterData) == 0xb8, "CarDriverParameterData size");
_Static_assert(offsetof(CarDriverParameterData, user_number) == 0x88, "data user_number");
_Static_assert(offsetof(CarDriverParameterData, type) == 0x9c, "data type");
_Static_assert(offsetof(CarDriverParameterData, player_number) == 0xa0, "data player_number");
_Static_assert(offsetof(CarDriverParameterData, driver_number) == 0xa4, "data driver_number");
_Static_assert(offsetof(CarDriverParameterData, ai_level) == 0xaf, "data ai_level");
_Static_assert(offsetof(CarDriverParameterData, special_driver_model_identity) == 0xb1, "data special");
#if GT_GUEST_LAYOUT
_Static_assert(offsetof(CarDriverParameterHandle, profile) == 0x08, "handle profile");
_Static_assert(sizeof(CarDriverParameterHandle) == 0x30, "CarDriverParameterHandle size");
_Static_assert(offsetof(CarDriverParameterCreated, handle) == 0x20, "created handle offset");
#endif

#endif /* GT_TYPES_DRIVER_PARAMETER_H */
