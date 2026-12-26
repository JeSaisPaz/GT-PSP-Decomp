/*
 * Shared CarParameter class types (guest 32-bit layout, 0x0a1450-0x0a3b3c).
 * Owner: Garage. All rewrites that touch MCarParameter include this header.
 */
#ifndef GT_TYPES_CAR_PARAMETER_H
#define GT_TYPES_CAR_PARAMETER_H

#include "../gt_types.h"

typedef struct CarParameterBlock {
    u32 car_code_low;                  /* +0x000 */
    u32 car_code_high;                 /* +0x004 */
    u8  unk_008[8];                    /* +0x008..+0x00f */
    s8  colour;                        /* +0x010 */
    u8  unk_011[0x122 - 0x011];        /* +0x011..+0x121 */
    u8  quicktune_maxspeed;            /* +0x122 */
    u8  unk_123[0x126 - 0x123];        /* +0x123..+0x125 */
    u8  quicktune_flag_126;            /* +0x126 */
    u8  unk_127[0x14e - 0x127];        /* +0x127..+0x14d */
    u8  quicktune_tcs;                 /* +0x14e */
    u8  unk_14f[0x158 - 0x14f];        /* +0x14f..+0x157 */
    u16 quicktune_weight;              /* +0x158 */
    s16 quicktune_power;               /* +0x15a */
    u8  unk_15c[0x160 - 0x15c];        /* +0x15c..+0x15f */
    u8  quicktune_chassis_performance; /* +0x160 */
    u8  f_161;                         /* +0x161 suspension/gear key? */
    u8  f_162;                         /* +0x162 */
    u8  f_163;                         /* +0x163 */
    u8  unk_164[0x180 - 0x164];        /* +0x164..+0x17f */
} CarParameterBlock;
typedef CarParameterBlock GtCarParameterBlock;

typedef struct CarParameterSpecCurveEntry {
    float power;                       /* +0x00 */
    float torque;                      /* +0x04 */
    u16 power_half;                    /* +0x08 */
    u16 torque_half;                   /* +0x0a */
    u8  unk_04[4];                     /* +0x0c..+0x0f */
} CarParameterSpecCurveEntry;
_Static_assert(sizeof(CarParameterSpecCurveEntry) == 0x10, "CarParameterSpecCurveEntry size");

typedef struct CarParameterSpecRatios {
    s32 count;                         /* +0x00 */
    u16 points_x[10];                  /* +0x04..+0x17 */
    u16 points_y[10];                  /* +0x18..+0x2b */
    u8  pad_2c[4];                     /* +0x2c..+0x2f */
    float values_a[9];                 /* +0x30..+0x53 */
    float values_b[10];                /* +0x54..+0x7b */
    float pp;                          /* +0x7c */
} CarParameterSpecRatios;
_Static_assert(offsetof(CarParameterSpecRatios, points_x) == 0x04, "CarParameterSpecRatios points_x");
_Static_assert(offsetof(CarParameterSpecRatios, points_y) == 0x18, "CarParameterSpecRatios points_y");
_Static_assert(offsetof(CarParameterSpecRatios, values_a) == 0x30, "CarParameterSpecRatios values_a");
_Static_assert(offsetof(CarParameterSpecRatios, values_b) == 0x54, "CarParameterSpecRatios values_b");
_Static_assert(offsetof(CarParameterSpecRatios, pp) == 0x7c, "CarParameterSpecRatios pp");
_Static_assert(sizeof(CarParameterSpecRatios) == 0x80, "CarParameterSpecRatios size");

typedef struct CarParameterRatioRow {
    float value_a;                     /* +0x00 */
    float ratio_a;                     /* +0x04 */
    float value_b;                     /* +0x08 */
    float ratio_b;                     /* +0x0c */
} CarParameterRatioRow;
_Static_assert(sizeof(CarParameterRatioRow) == 0x10, "CarParameterRatioRow size");

typedef struct CarParameterRatioOutput {
    s32 count_scaled;                  /* +0x00 */
    CarParameterRatioRow rows[10];     /* +0x04 */
} CarParameterRatioOutput;
_Static_assert(offsetof(CarParameterRatioOutput, rows) == 0x04, "CarParameterRatioOutput rows");

typedef struct CarParameterCurveOutput {
    s32 count;                         /* +0x00 */
    s16 value[12];                     /* +0x04 */
    u16 ratio_a[12];                   /* +0x1c */
    u16 ratio_b[12];                   /* +0x34 */
} CarParameterCurveOutput;
_Static_assert(offsetof(CarParameterCurveOutput, value) == 0x04, "CarParameterCurveOutput value");
_Static_assert(offsetof(CarParameterCurveOutput, ratio_a) == 0x1c, "CarParameterCurveOutput ratio_a");
_Static_assert(offsetof(CarParameterCurveOutput, ratio_b) == 0x34, "CarParameterCurveOutput ratio_b");

typedef struct CarParameterSpec {
    u8  unk_0000[0x690];
    u8  quicktune_area[0x1a70 - 0x690];
    s16 weight;                        /* +0x1a70 */
    u8  unk_1a72[0x1b30 - 0x1a72];
    CarParameterSpecCurveEntry curves[16]; /* +0x1b30..+0x1c2f */
    CarParameterSpecRatios ratios;     /* +0x1c30..+0x1caf */
} CarParameterSpec;
typedef CarParameterSpec GtCarParameterSpec;
_Static_assert(offsetof(CarParameterSpec, weight) == 0x1a70, "CarParameterSpec weight");
_Static_assert(offsetof(CarParameterSpec, curves) == 0x1b30, "CarParameterSpec curves");
_Static_assert(offsetof(CarParameterSpec, ratios) == 0x1c30, "CarParameterSpec ratios");
_Static_assert(offsetof(CarParameterSpec, ratios.pp) == 0x1cac, "CarParameterSpec pp");
_Static_assert(sizeof(CarParameterSpec) == 0x1cb0, "CarParameterSpec size");

typedef struct CarParameterData {
    GT_PTR32(const void) vtbl;                  /* +0x000 */
    u32 code_tag;                      /* +0x004 */
    s8  selected_block;                /* +0x008 */
    u8  unk_009;                       /* +0x009 */
    u8  unk_00a;                       /* +0x00a */
    u8  unk_00b;                       /* +0x00b */
    u32 unk_00c;                       /* +0x00c */
    u32 unk_010;                       /* +0x010 */
    u32 unk_014;                       /* +0x014 */
    u32 unk_018;                       /* +0x018 */
    u32 unk_01c;                       /* +0x01c */
    u32 unk_020;                       /* +0x020 */
    u32 unk_024;                       /* +0x024 */
    u32 unk_028;                       /* +0x028 */
    s8  target;                        /* +0x02c */
    s8  team_id;                       /* +0x02d */
    s8  race_class_id;                 /* +0x02e */
    u8  unk_02f;
    u32 quality_flag;                  /* +0x030 (big-endian) */
    u8  unk_034[4];
    CarParameterBlock blocks[3];       /* +0x038..+0x4b7 */
    u16 obtain_id;                     /* +0x4b8 (big-endian) */
    u16 power_scratch;                 /* +0x4ba (big-endian) */
    u16 pp_scratch;                    /* +0x4bc (big-endian) */
    u16 tuner_id;                      /* +0x4be (big-endian) */
    GT_PTR32(void) part_change;                 /* +0x4c0 */
    GT_PTR32(void) settings;                    /* +0x4c4 */
    GT_PTR32(CarParameterSpec) spec;            /* +0x4c8 */
    u8  spec_permanent;                /* +0x4cc */
    u8  pad_4cd_4cf[3];
    u32 target_local_flag;             /* +0x4d0 */
    u32 pad_4d4;
} CarParameterData;

typedef struct CarParameterData CarParameterData;
typedef struct CarParameterData GtCarParameterData;

typedef struct CarParameterOwner CarParameterOwner;
typedef void (*GtFn_CarParameterOwnerVtbl_release)(CarParameterOwner *, CarParameterData *);
typedef struct CarParameterOwnerVtbl {
    GT_FNPTR32(GtFn_CarParameterOwnerVtbl_release) release; /* +0x00 */
} CarParameterOwnerVtbl;
struct CarParameterOwner {
    GT_PTR32(const CarParameterOwnerVtbl) vtbl; /* +0x00 */
};

typedef struct CarParameterHandle {
    GT_PTR32(CarParameterData) data;            /* +0x00 */
    GT_PTR32(CarParameterOwner) owner;          /* +0x04: class/owner descriptor */
} CarParameterHandle;
typedef CarParameterHandle GtCarParameterHandle;
typedef CarParameterHandle CarParameter;

_Static_assert(sizeof(CarParameterBlock) == 0x180, "CarParameterBlock size");
_Static_assert(offsetof(CarParameterBlock, colour) == 0x10, "CarParameterBlock colour");
_Static_assert(offsetof(CarParameterBlock, quicktune_maxspeed) == 0x122, "CarParameterBlock maxspeed");
_Static_assert(offsetof(CarParameterBlock, quicktune_flag_126) == 0x126, "CarParameterBlock flag 126");
_Static_assert(offsetof(CarParameterBlock, quicktune_tcs) == 0x14e, "CarParameterBlock tcs");
_Static_assert(offsetof(CarParameterBlock, quicktune_weight) == 0x158, "CarParameterBlock weight");
_Static_assert(offsetof(CarParameterBlock, quicktune_power) == 0x15a, "CarParameterBlock power");
_Static_assert(offsetof(CarParameterBlock, quicktune_chassis_performance) == 0x160, "CarParameterBlock chassis");
_Static_assert(offsetof(CarParameterBlock, f_161) == 0x161, "CarParameterBlock f_161");
_Static_assert(offsetof(CarParameterBlock, f_163) == 0x163, "CarParameterBlock f_163");
_Static_assert(sizeof(CarParameterSpec) == 0x1cb0, "CarParameterSpec size");
_Static_assert(offsetof(CarParameterSpec, weight) == 0x1a70, "CarParameterSpec weight");
_Static_assert(offsetof(CarParameterSpecCurveEntry, power) == 0x00, "CarParameterSpecCurveEntry power");
_Static_assert(offsetof(CarParameterSpecCurveEntry, torque) == 0x04, "CarParameterSpecCurveEntry torque");
_Static_assert(offsetof(CarParameterSpec, curves[1]) == 0x1b40, "CarParameterSpec curves[1]");
#if GT_GUEST_LAYOUT
_Static_assert(offsetof(CarParameterData, selected_block) == 0x08, "CarParameterData selected_block");
_Static_assert(offsetof(CarParameterData, target) == 0x2c, "CarParameterData target");
_Static_assert(offsetof(CarParameterData, team_id) == 0x2d, "CarParameterData team_id");
_Static_assert(offsetof(CarParameterData, race_class_id) == 0x2e, "CarParameterData race_class_id");
_Static_assert(sizeof(CarParameterHandle) == 8, "CarParameterHandle size");
_Static_assert(offsetof(CarParameterData, unk_010) == 0x10, "CarParameterData unk_010");
_Static_assert(offsetof(CarParameterData, unk_028) == 0x28, "CarParameterData unk_028");
_Static_assert(offsetof(CarParameterData, blocks) == 0x38, "CarParameterData blocks");
_Static_assert(offsetof(CarParameterData, obtain_id) == 0x4b8, "CarParameterData obtain_id");
_Static_assert(offsetof(CarParameterData, part_change) == 0x4c0, "CarParameterData part_change");
_Static_assert(offsetof(CarParameterData, settings) == 0x4c4, "CarParameterData settings");
_Static_assert(offsetof(CarParameterData, spec) == 0x4c8, "CarParameterData spec");
_Static_assert(sizeof(CarParameterData) == 0x4d8, "CarParameterData size");
#endif

static __inline__ __attribute__((unused)) u32 car_parameter_bswap32(u32 v)
{
    return (v << 24) | ((v >> 8) & 0xFF00u) | ((v << 8) & 0xFF0000u) | (v >> 24);
}
static __inline__ __attribute__((unused)) u16 car_parameter_bswap16(u16 v)
{
    return (u16)((v >> 8) | (v << 8));
}

#endif /* GT_TYPES_CAR_PARAMETER_H */
