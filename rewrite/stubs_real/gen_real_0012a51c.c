/* GT PSP EBOOT 0x0012a51c - fills a car's race setup record from its parameter: every fitted part's
 * SpecDB row is read by its 64-bit part code and applied to the setup (optional parts have code -1
 * when not fitted), then the car's own row, the unused gear and torque slots, and the flags. */
#include "stubs_real.h"

/* The car parameter, as far as this function reads it. */
typedef struct CarSetupSource_0012a51c {
    u64 car_0;
    u8 unused_8[16];
    u64 part_18[10]; /* 0x18..0x60 */
    u64 part_68;
    u64 optional_70;
    u64 part_78;
    u64 optional_80[5]; /* 0x80..0xa0 */
    u64 part_a8;
    u64 optional_b0[5]; /* 0xb0..0xd0 */
    u64 part_d8;
    u64 part_e0;
    u8 unused_e8[8];
    u64 optional_f0;
    u64 optional_f8;
    u64 optional_100;
    u8 unused_108[0x46];
    u8 u8_14e;
    u8 unused_14f[7];
    u16 u16_156;
    u16 u16_158;
    u16 u16_15a;
    u8 unused_15c[4];
    u8 u8_160;
    u8 u8_161;
    u8 u8_162;
    u8 u8_163;
} CarSetupSource_0012a51c;
_Static_assert(offsetof(CarSetupSource_0012a51c, optional_100) == 0x100, "optional_100");
_Static_assert(offsetof(CarSetupSource_0012a51c, u8_163) == 0x163, "u8_163");

typedef struct CarSetup_0012a51c {
    u8 unused_0;
    u8 u8_1;
    u8 unused_2[2];
    u8 u8_4;
    u8 unused_5[3];
    u8 u8_8;
    u8 unused_9;
    u8 u8_a;
    u8 u8_b;
    u8 u8_c;
    u8 unused_d[0x17];
    u8 u8_24;
    u8 u8_25;
    u8 u8_26;
    u8 unused_27[0x98];
    u8 torque_count_bf;
    u8 torque_c0[16];
    u8 unused_d0[8];
    u16 torque_d8[16];
    u8 unused_f8[0x10];
    u16 u16_108;
    u16 u16_10a;
    u16 u16_10c;
    u8 unused_10e[5];
    u8 u8_113;
    u8 unused_114[0xe];
    u8 u8_122;
    u8 unused_123[0x15];
    u16 gear_138[12];
    u8 unused_150[5];
    u8 gear_last_155;
    u8 unused_156[4];
    u8 u8_15a;
    u8 unused_15b[0x51];
    u8 u8_1ac;
    u8 u8_1ad;
    u8 u8_1ae;
    u8 unused_1af[0x15];
    u8 u8_1c4;
    u8 unused_1c5[0x4cb];
} CarSetup_0012a51c;
_Static_assert(offsetof(CarSetup_0012a51c, u16_108) == 0x108, "u16_108");
_Static_assert(offsetof(CarSetup_0012a51c, gear_138) == 0x138, "gear_138");
_Static_assert(offsetof(CarSetup_0012a51c, u8_1c4) == 0x1c4, "u8_1c4");
_Static_assert(sizeof(CarSetup_0012a51c) == 0x690, "CarSetup size");

typedef void (*CarPartApply_0012a51c)(void *source, void *setup, void *row);

#define NO_PART (~0ull)

static __inline__ void apply_part(CarSetupSource_0012a51c *source, CarSetup_0012a51c *setup, u8 *row, u64 code,
                                  CarPartApply_0012a51c apply)
{
    FUN_00132584(FUN_001323fc(), code, row);
    apply(source, setup, row);
}

static __inline__ void apply_optional_part(CarSetupSource_0012a51c *source, CarSetup_0012a51c *setup, u8 *row,
                                           u64 code, CarPartApply_0012a51c apply)
{
    if (code != NO_PART)
        apply_part(source, setup, row, code, apply);
}

void gen_real_0012a51c(CarSetupSource_0012a51c *source, CarSetup_0012a51c *setup)
{
    u8 row[0xa0] __attribute__((aligned(16)));
    u8 car_row[0x20] __attribute__((aligned(16)));
    u32 i;

    FUN_00332018(setup, 0, sizeof *setup);
    setup->u16_10a = 1000;
    setup->u16_10c = 100;
    setup->u8_113 = 0;

    apply_part(source, setup, row, source->part_18[0], FUN_001289f0);
    apply_part(source, setup, row, source->part_18[1], FUN_00129bb4);
    apply_part(source, setup, row, source->part_68, FUN_00128a0c);
    apply_part(source, setup, row, source->part_18[2], FUN_00129c20);
    apply_part(source, setup, row, source->part_18[3], FUN_00128b48);
    apply_part(source, setup, row, source->part_18[4], FUN_00128d18);
    apply_part(source, setup, row, source->part_18[5], FUN_00128d74);
    apply_part(source, setup, row, source->part_18[6], FUN_00129898);
    apply_part(source, setup, row, source->part_18[7], FUN_00128dd4);
    apply_part(source, setup, row, source->part_18[8], FUN_0012a2a4);
    apply_part(source, setup, row, source->part_18[9], FUN_0012a12c);
    apply_optional_part(source, setup, row, source->optional_70, FUN_00128e18);
    apply_part(source, setup, row, source->part_78, FUN_00128e74);
    apply_optional_part(source, setup, row, source->optional_80[0], FUN_00128f40);
    apply_optional_part(source, setup, row, source->optional_80[1], FUN_00128f9c);
    apply_optional_part(source, setup, row, source->optional_80[2], FUN_00129108);
    apply_optional_part(source, setup, row, source->optional_80[3], FUN_00129164);
    apply_optional_part(source, setup, row, source->optional_80[4], FUN_001291c0);
    apply_part(source, setup, row, source->part_a8, FUN_0012932c);
    apply_optional_part(source, setup, row, source->optional_b0[0], FUN_001293e0);
    apply_optional_part(source, setup, row, source->optional_b0[1], FUN_0012947c);
    apply_optional_part(source, setup, row, source->optional_b0[2], FUN_00129520);
    apply_optional_part(source, setup, row, source->optional_b0[3], FUN_001295ec);
    apply_optional_part(source, setup, row, source->optional_b0[4], FUN_00129648);
    apply_optional_part(source, setup, row, source->optional_100, FUN_001296a4);
    apply_part(source, setup, row, source->part_d8, FUN_00129794);
    apply_part(source, setup, row, source->part_e0, FUN_00129730);
    FUN_00129700(source, setup);
    /* read only: 0x1321a8 and 0x12a424 below see this row when part f0 is not fitted */
    if (source->optional_f8 != NO_PART)
        FUN_00132584(FUN_001323fc(), source->optional_f8, row);
    apply_optional_part(source, setup, row, source->optional_f0, FUN_0012971c);
    FUN_001321a8(source, row);
    FUN_0012a424(source, setup, row);

    setup->u8_25 = setup->u8_24;
    setup->u8_26 = setup->u8_24 >> 1;
    setup->u8_122 = (u8) FUN_0012ec5c(source);

    FUN_00132584(FUN_001323fc(), source->car_0, car_row);
    setup->u8_1 = car_row[0x17];
    setup->u8_4 = car_row[0x18];

    for (i = setup->gear_last_155 + 1u; ((s32) (__INTPTR_TYPE__) i) < 12; i++)
        setup->gear_138[i] = 0xffff;
    for (i = setup->torque_count_bf; ((s32) (__INTPTR_TYPE__) i) < 16; i++)
    {
        setup->torque_c0[i] = 0xff;
        setup->torque_d8[i] = 0;
    }

    setup->u8_b = (u8) source->u16_15a;
    setup->u8_8 = (u8) source->u16_158;
    setup->u8_c = 0;
    setup->u8_a = source->u8_160 != 0 ? source->u8_160 : 100;
    if (FUN_00131c68(source) != 0)
        setup->u8_c = 1;
    if (FUN_0012e570(source) != 0)
        setup->u8_c = 2;
    if (source->u16_156 != 0)
        setup->u16_108 = source->u16_156;
    setup->u8_15a = FUN_0012ece0(source) != 0;
    setup->u8_1c4 = source->u8_14e != 0 ? (u8) (11 - source->u8_14e) : 0;
    setup->u8_1ac = source->u8_161;
    setup->u8_1ad = source->u8_162;
    setup->u8_1ae = source->u8_163;
}
