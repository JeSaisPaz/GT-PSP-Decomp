/*
 * Gran Turismo PSP (EU UCES01245 v2.00) - display unit conversion helpers (R7).
 *
 * EBOOT strings (names ending in their EBOOT address) are referenced rather than
 * copied so string pointers escaping the function match the original image.
 */
#ifndef GT_R7_UNITS_H
#define GT_R7_UNITS_H

#include "../include/gt_types.h"

/* Unit settings object read by the conversion helpers (0x18 bytes used). */
typedef struct R7UnitSettings {
    u32 speed_unit;       /* +0x00: 0 = km/h, 1 = mph */
    u32 pad_04;           /* +0x04 */
    u32 torque_unit;      /* +0x08: 0 Nm, 1 ft-lb, 2 kgfm */
    u32 engine_unit;      /* +0x0C: 0 rpm, 1 tr/min, 2 G/min, 3 U/min */
    u32 fuel_unit;        /* +0x10: 0 km/L, 1/2 MPG, 3 l/100km, 4 l/100 km */
    u32 temperature_unit; /* +0x14: 0 K, 1 deg.C, 2 deg.F */
} R7UnitSettings;
_Static_assert(sizeof(R7UnitSettings) == 0x18, "R7UnitSettings size");

static __inline__ __attribute__((unused)) float r7u_f32(u32 bits)
{
    float f;
    __builtin_memcpy(&f, &bits, 4);
    return f;
}

/* EBOOT string/data addresses referenced by these helpers. */
extern const char r7u_str_nm_004b1690[];
extern const char r7u_str_ttt_004b1694[];
extern const char r7u_str_kgfm_004b1698[];
extern const char r7u_str_ftlb_004b16a0[];
extern const char r7u_str_umin_004b16a8[];
extern const char r7u_str_rpm_004b16b0[];
extern const char r7u_str_trmin_004b16b4[];
extern const char r7u_str_gmin_004b16bc[];
extern const char r7u_str_l100km_sp_004b16c4[];
extern const char r7u_str_ggg_004b16d0[];
extern const char r7u_str_kml_004b16d4[];
extern const char r7u_str_mpg_004b16dc[];
extern const char r7u_str_l100km_004b16e0[];
extern const char r7u_str_degf_004b16e8[];
extern const char r7u_str_kelvin_004b16f0[];
extern const char r7u_str_degc_004b16f4[];
extern const char r7u_str_miles_004b16fc[];
extern const char r7u_str_ddd_004b1704[];
extern const char r7u_str_km_004b1708[];
extern const char r7u_str_ft_004b170c[];
extern const char r7u_str_m_004b1710[];

const char *r7u_torque_label_00344cb8(const R7UnitSettings *s);
const char *r7u_engine_label_00344cfc(const R7UnitSettings *s);
const char *r7u_fuel_label_00344d68(const R7UnitSettings *s);
const char *r7u_temperature_label_00344dcc(const R7UnitSettings *s);
const char *r7u_distance_km_label_00344e10(const R7UnitSettings *s);
const char *r7u_distance_name_00344e44(const R7UnitSettings *s);
const char *r7u_distance_mile_label_00344e78(const R7UnitSettings *s);
float r7u_speed_to_unit_00344eac(float speed_mps, const R7UnitSettings *s);
float r7u_fuel_convert_00344fa0(float value, const R7UnitSettings *s);
s32 r7u_fuel_display_00345014(float distance, float fuel_amount, const R7UnitSettings *s);
float r7u_speed_unit_scale_00345150(float speed_mps, const R7UnitSettings *s);

#endif
