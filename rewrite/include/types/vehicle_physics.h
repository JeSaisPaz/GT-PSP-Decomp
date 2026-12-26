/* Shared vehicle physics layout types (EU UCES01245 v2.00, guest 32-bit layout).
 * Consolidated from verified offsets in rewrite/r3_leaves/r3_leaves.h. */
#ifndef GT_TYPES_VEHICLE_PHYSICS_H
#define GT_TYPES_VEHICLE_PHYSICS_H

#include "../gt_types.h"

/* Single wheel dynamics block (0x118 bytes; 4 wheels at GtVehiclePhysics + 0x70). */
typedef struct GtWheelPhysicsState {
    float value_00;                /* +0x00 */
    float value_04;                /* +0x04 */
    float value_08;                /* +0x08 */
    float value_0c;                /* +0x0c */
    float value_10;                /* +0x10 */
    u8 pad_14[0xc0];               /* +0x14..+0xd3 */
    float compression_velocity_d4; /* +0xd4 */
    u8 pad_d8[0x11];               /* +0xd8..+0xe8 */
    u8 kind_e9;                    /* +0xe9 */
    u8 pad_ea[0x2e];               /* +0xea..+0x117 */
} GtWheelPhysicsState;
_Static_assert(sizeof(GtWheelPhysicsState) == 0x118, "GtWheelPhysicsState size");
_Static_assert(offsetof(GtWheelPhysicsState, compression_velocity_d4) == 0xd4, "GtWheelPhysicsState compression_velocity_d4");
_Static_assert(offsetof(GtWheelPhysicsState, kind_e9) == 0xe9, "GtWheelPhysicsState kind_e9");

/* Vehicle physics core state (owner +0x08). */
typedef struct GtVehiclePhysics {
    u8 flags_00[0x10];             /* +0x00..+0x0f */
    float pos_10[3];               /* +0x10..+0x1b */
    u8 pad_1c[0x54];               /* +0x1c..+0x6f */
    GtWheelPhysicsState wheels[4]; /* +0x70..+0x4cf */
    u8 block_4d0[0x20];            /* +0x4d0..+0x4ef */
    float aux_4f0[4];              /* +0x4f0..+0x4ff */
    u16 field_500;                 /* +0x500 */
    u16 field_502;                 /* +0x502 */
    u32 pad_504;                   /* +0x504 */
    s16 steer_508;                 /* +0x508 */
    u8 byte_50a;                   /* +0x50a */
    u8 pad_50b;                    /* +0x50b */
    u8 gear_mode_50c;              /* +0x50c */
    u8 pad_50d[3];                 /* +0x50d..+0x50f */
} GtVehiclePhysics;
_Static_assert(offsetof(GtVehiclePhysics, pos_10) == 0x10, "GtVehiclePhysics pos_10");
_Static_assert(offsetof(GtVehiclePhysics, wheels) == 0x70, "GtVehiclePhysics wheels");
_Static_assert(offsetof(GtVehiclePhysics, aux_4f0) == 0x4f0, "GtVehiclePhysics aux_4f0");
_Static_assert(offsetof(GtVehiclePhysics, steer_508) == 0x508, "GtVehiclePhysics steer_508");
_Static_assert(offsetof(GtVehiclePhysics, gear_mode_50c) == 0x50c, "GtVehiclePhysics gear_mode_50c");
_Static_assert(sizeof(GtVehiclePhysics) == 0x510, "GtVehiclePhysics size");

#endif /* GT_TYPES_VEHICLE_PHYSICS_H */
