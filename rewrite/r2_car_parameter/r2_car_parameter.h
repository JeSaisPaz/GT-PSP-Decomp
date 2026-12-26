/* GT PSP EBOOT CarParameter engine functions (Range 2). */
#ifndef R2_CAR_PARAMETER_H
#define R2_CAR_PARAMETER_H

#include "../include/types/car_parameter.h"

static __inline__ __attribute__((unused)) u32 r2_bswap32(u32 v)
{
    return car_parameter_bswap32(v);
}
static __inline__ __attribute__((unused)) u16 r2_bswap16(u16 v)
{
    return car_parameter_bswap16(v);
}

extern void *r2_guest_alloc_0035e344(u32 size); /* 0x0035e344 */
extern void r2_guest_free_00360654(void *p); /* 0x00360654 */
extern void r2_guest_memset_00332018(void *p, u32 value, u32 len); /* 0x00332018 */
extern void r2_car_record_init_0012b820(void *obj); /* 0x0012b820 */
extern u64 r2_car_record_key_0012e558(const void *record); /* 0x0012e558 */
extern u32 r2_car_record_apply_0012bce0(void *obj, u32 arg, u32 lo, u32 hi); /* 0x0012bce0 */
extern u64 r2_car_record_lookup_0012b95c(void *table, u32 kind, u32 arg); /* 0x0012b95c */
extern u32 r2_has_tire_state_000a179c(GtCarParameterData *data, u32 arg); /* 0x000a179c */
extern void r2_release_tire_state_000a1748(GtCarParameterData *data); /* 0x000a1748 */
extern void r2_record_init_0012a51c(GtCarParameterBlock *record, void *spec); /* 0x0012a51c */
extern u32 r2_selected_a_00132184(GtCarParameterBlock *record); /* 0x00132184 */
extern u32 r2_selected_b_00131c2c(GtCarParameterBlock *record, u32 arg); /* 0x00131c2c */
extern u32 r2_selected_c_00131ccc(GtCarParameterBlock *record, u32 arg); /* 0x00131ccc */
extern u32 r2_selected_d_00132268(GtCarParameterBlock *record); /* 0x00132268 */
extern void r2_record_describe_0012ca9c(u32 lo, u32 hi, u32 a2, u32 a3); /* 0x0012ca9c */
extern u32 r2_quicktune_refresh_0012ad70(GtCarParameterBlock *record); /* 0x0012ad70 */
extern void r2_record_apply4_001308d0(GtCarParameterBlock *record, u32 kind, u32 lo, u32 hi); /* 0x001308d0 */

void car_parameter_end_info(GtCarParameterHandle *h);
s32 car_parameter_selected_block(const GtCarParameterHandle *h);
void car_parameter_set_selected_block(GtCarParameterHandle *h, u32 value);
void car_parameter_set_obtain_id(GtCarParameterHandle *h, u32 value);
void car_parameter_create_part_change(GtCarParameterData *data, u32 arg);
u32 car_parameter_is_vacant(const GtCarParameterHandle *h);
void car_parameter_setup_selected_record(GtCarParameterHandle *h, void *spec);
u32 car_parameter_selected_apply_a(GtCarParameterHandle *h);
u32 car_parameter_selected_apply_b(GtCarParameterHandle *h, u32 arg);
u32 car_parameter_selected_apply_c(GtCarParameterHandle *h, u32 arg);
u32 car_parameter_selected_apply_d(GtCarParameterHandle *h);
void car_parameter_record_describe(GtCarParameterHandle *h, u32 a2, u32 a3);
s32 car_parameter_quicktune_power(const GtCarParameterHandle *h);
void car_parameter_set_quicktune_power(GtCarParameterHandle *h, u32 value_word);
u32 car_parameter_quicktune_weight(const GtCarParameterHandle *h);
void car_parameter_set_quicktune_weight(GtCarParameterHandle *h, u32 value_word);
u32 car_parameter_quicktune_maxspeed(const GtCarParameterHandle *h);
void car_parameter_set_quicktune_maxspeed(GtCarParameterHandle *h, u32 value_word);
u32 car_parameter_quicktune_chassis_performance(const GtCarParameterHandle *h);
void car_parameter_set_quicktune_chassis_performance(GtCarParameterHandle *h, u32 value_word);
u32 car_parameter_set_front_tire_category(GtCarParameterHandle *h, u32 value);
u32 car_parameter_set_rear_tire_category(GtCarParameterHandle *h, u32 value);
GtCarParameterBlock *car_parameter_selected_record(GtCarParameterHandle *h);
u32 car_parameter_quality_flag(const GtCarParameterHandle *h);
u32 car_parameter_obtain_id(const GtCarParameterHandle *h);
u32 car_parameter_pp_scratch(const GtCarParameterHandle *h);

#endif
