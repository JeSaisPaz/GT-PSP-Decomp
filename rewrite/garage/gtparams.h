/*
 * MCarParameter / MCarDriverParameter engine and class glue declarations.
 * Adapted in part from amt911/gran-turismo-decomp, MIT by permission (see THIRD_PARTY.md)
 */
#ifndef GT_PARAMS_H
#define GT_PARAMS_H

#include "gtgarage.h"

/* EBOOT helpers used by the parameter engine (addressed prototypes). */
extern void FUN_00272acc(void *obj);
extern s32 FUN_0036041c(u8 *guard);
extern void FUN_00360494(u8 *guard);
extern void FUN_00093b8c(CarDriverParameterHandle *handle);
extern void FUN_00093c94(CarDriverParameterHandle *handle);
extern void FUN_00093d9c(CarDriverParameterHandle *handle, const CarDriverParameterHandle *src);
extern void FUN_000a257c(CarParameterHandle *handle);
extern void FUN_000a1cd8(CarParameterHandle *handle);
extern const char s_MCarParameter_004993bc[];
extern void FUN_00147efc(CarDriverParameterState *state);          /* 0x00147efc */
extern u32 FUN_00092d94(CarDriverParameterProfile *profile);      /* 0x00092d94 */
extern u32  FUN_00092d7c(CarDriverParameterProfileTail *tail);     /* 0x00092d7c */
extern CarDriverParameterProfile *FUN_00092e38(CarDriverParameterProfile *dst,
                                               const CarDriverParameterProfile *src);
extern void FUN_00092efc(CarDriverParameterHandle *dst, const CarDriverParameterHandle *src);
extern CarDriverParameterHandle *FUN_00093470(CarDriverParameterHandle *dst_ref,
                                              CarDriverParameterHandle *src_ref);
extern void FUN_00093190(CarDriverParameter *self, u32 key, u32 a2, u32 a3);
extern const u8 *FUN_000932bc(CarDriverParameterHandle *self, const CarDriverParameterRecord *src);
extern void FUN_0012db74(CarDriverParameterQuery *query);
extern u32  FUN_0012dd70(CarDriverParameterQuery *query, u32 a, u32 b, u32 c);
extern u8   FUN_0012d7a8(const CarDriverParameterQuery *query);
extern u8   FUN_0012d7cc(const CarDriverParameterQuery *query);
extern u8   FUN_0012d79c(const CarDriverParameterQuery *query);
extern void FUN_0012dc38(CarDriverParameterQuery *query);
extern void FUN_00147f50(CarDriverParameterState *state);
extern u32  FUN_000937d4(const CarDriverParameter *self);

/* CarDriverParameter engine accessors and methods. */
u32 CarDriverParameter__manual(const CarDriverParameter *self);
CarDriverParameterData *CarDriverParameter__set_manual(CarDriverParameter *self, u32 value_word);
CarDriverParameterData *CarDriverParameter__set_assist_tcs(CarDriverParameter *self, u32 value_word);
u32 CarDriverParameter__assist_asm(const CarDriverParameter *self);
CarDriverParameterData *CarDriverParameter__set_assist_asm(CarDriverParameter *self, u32 value_word);
u32 CarDriverParameter__physics_pro(const CarDriverParameter *self);
CarDriverParameterData *CarDriverParameter__set_physics_pro(CarDriverParameter *self, u32 value_word);
s32 CarDriverParameter__active_steering(const CarDriverParameter *self);
CarDriverParameterData *CarDriverParameter__set_active_steering(CarDriverParameter *self, u32 value_word);
u32 CarDriverParameter__set_ai_grove_level(CarDriverParameter *self, u32 value);
s32 CarDriverParameter__special_identity(const CarDriverParameter *self);
CarDriverParameterData *CarDriverParameter__set_special_identity(CarDriverParameter *self, u8 value);
u32 CarDriverParameter__has_driver_number(const CarDriverParameter *self);
u8 *CarDriverParameter__set_ai_skill(CarDriverParameter *self, u32 first, u32 second);
u32 CarDriverParameter__set_ai_level(CarDriverParameter *self, u32 value);
CarDriverParameterData *CarDriverParameter__set_player(CarDriverParameter *self, u32 value);
CarDriverParameterData *CarDriverParameter__set_type(CarDriverParameter *self, u32 value);
CarDriverParameterData *CarDriverParameter__set_driver_number(CarDriverParameter *self, u32 value);
u32 CarDriverParameter__is_human(const CarDriverParameter *self);
s32 CarDriverParameter__get_controller_port(const CarDriverParameter *self);
u32 CarDriverParameter__type(const CarDriverParameter *self);
u32 CarDriverParameter__set_default(CarDriverParameter *self);

/* MCarDriverParameter class glue / helpers. */
u32 car_driver_parameter_profile_init(CarDriverParameterProfile *profile);
CarDriverParameterProfile *car_driver_parameter_profile_copy(
    CarDriverParameterProfile *dst, const CarDriverParameterProfile *src);
void car_driver_parameter_profile_reset_00092ee0(CarDriverParameterHandle *self);
void car_driver_parameter_data_copy(CarDriverParameterHandle *dst, const CarDriverParameterHandle *src);
void car_driver_parameter_factory_table_init(CarDriverParameterDispatch *self);
CarDriverParameterCreated *car_driver_parameter_create_00092cd8(
    CarDriverParameterDispatch *self, CarDriverParameterHandle *driver, u32 a, u32 b, u32 flag_word);
void car_driver_parameter_dispatch_init(CarDriverParameterDispatch *self);
void car_driver_parameter_apply_ai_query(CarDriverParameter *self, u32 key, u32 a2, u32 a3);
const u8 *car_driver_parameter_record_load(CarDriverParameterHandle *self,
                                           const CarDriverParameterRecord *src);
CarDriverParameterHandle *car_driver_parameter_handle_copy(CarDriverParameterHandle *dst,
                                                           CarDriverParameterHandle *src);
u8 *car_driver_parameter_record_save(CarDriverParameterHandle *self, CarDriverParameterRecord *out);
u32  car_driver_parameter_data_equal(const CarDriverParameterHandle *a,
                                     const CarDriverParameterHandle *b);
void car_driver_parameter_handle_release(CarDriverParameterHandle *self);
void car_driver_parameter_handle_release2(CarDriverParameterHandle *self);
void car_driver_parameter_handle_init_from(CarDriverParameterHandle *handle,
                                           const CarDriverParameterHandle *src);
u32 car_driver_parameter_handle_init_default(CarDriverParameterHandle *handle);
void car_driver_parameter_handle_init_from2(CarDriverParameterHandle *handle,
                                            const CarDriverParameterHandle *src);
u32 car_driver_parameter_handle_init_default2(CarDriverParameterHandle *handle);

/* MCarParameter / MCarDriverParameter script wrapper constructors and setting calls. */
void mcar_driver_parameter_wrapper_new(GtScriptObject *self, const CarDriverParameterHandle *src);
void mcar_driver_parameter_wrapper_new_default(GtScriptObject *self);
void mcar_driver_parameter_wrapper_new_default2(GtScriptObject *self);
void mcar_driver_parameter_wrapper_new_copy(GtScriptObject *self, const CarDriverParameterHandle *src);
void mcar_parameter_begin_setting(GtHValue *out, GT_PTR32(GtHObject) const *holder);
void mcar_parameter_end_setting(GtHValue *out, GT_PTR32(GtHObject) const *holder);

extern void FUN_00053bec(GtScriptObject *self, u32 flag_word);
extern void FUN_00053e1c(GtScriptObject *self, const CarParameterHandle *src, u32 flag_word);
extern u32 FUN_000a3b3c(CarParameterHandle *handle, const CarParameterHandle *src, u32 flag_word);
void mcar_parameter_wrapper_new(GtScriptObject *self, const CarParameterHandle *src, u32 flag_word);
void mcar_parameter_wrapper_new_default(GtScriptObject *self, u32 flag_word);
void mcar_parameter_wrapper_new_default2(GtScriptObject *self, u32 flag_word);
void mcar_parameter_wrapper_new_copy(GtScriptObject *self, const CarParameterHandle *src, u32 flag_word);
u32 mcar_parameter_factory_new(GtHValue *out, u32 flag_word);
u32 mcar_parameter_factory_new2(GtHValue *out, u32 flag_word);
void mcar_parameter_factory_new_from(GtHValue *out, GtCarParameterHandle *h, u32 flag_word);

#endif /* GT_PARAMS_H */
