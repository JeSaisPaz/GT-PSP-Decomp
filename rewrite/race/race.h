/*
 * Gran Turismo PSP (EU UCES01245 v2.00) - race setup and rules, readable rewrite.
 *
 * Adapted in part from amt911/gran-turismo-decomp, MIT by permission (see THIRD_PARTY.md).
 *
 * Race setup/rules subsystem: MCalendar, MRaceParameter, MRaceOperator, MOrganizer
 * and the engine data structures they wrap (race parameter, race operator slots,
 * organizer entries/race display, calendar event ring).
 *
 * Guest-layout structures carry the original 32-bit offsets in comments.  Pointer
 * fields are typed pointers for the dual-target C build; full size/offset asserts
 * are therefore checked on the 32-bit PSP target only (gcc -m64 compiles them with
 * natural pointer width).
 */
#ifndef GT_RACE_H
#define GT_RACE_H

#include "../include/gt_types.h"

extern void *memset(void *dst, int value, size_t len);

/* ------------------------------------------------------------------------------ */
/* Big-endian helpers (the PSP network/Adhoc structs store fields big-endian)      */
/* ------------------------------------------------------------------------------ */
static inline u16 be16_load(u16 raw) { return (u16)((raw >> 8) | (raw << 8)); }
static inline u16 be16_store(u16 v) { return (u16)((v >> 8) | (v << 8)); }
static inline u32 be32_load(u32 raw)
{
    return (raw >> 24) | ((raw >> 8) & 0x0000FF00u) | ((raw << 8) & 0x00FF0000u) | (raw << 24);
}
static inline u32 be32_store(u32 v) { return be32_load(v); }
static inline u64 be64_load_words(u32 lo, u32 hi)
{
    return ((u64)be32_load(hi) << 32) | be32_load(lo);
}

/* Shared class layouts (canonical definitions live in include/types, owned here). */
#include "../include/types/calendar.h"
#include "../include/types/mraceparameter.h"
#include "../include/types/mraceoperator.h"
#include "../include/types/organizer.h"

/* ------------------------------------------------------------------------------ */
/* Adhoc value ABI used by the script-bound natives                                */
/* ------------------------------------------------------------------------------ */
typedef struct GtHObject GtHObject;
typedef struct GtHObjectVtbl GtHObjectVtbl;
typedef struct GtHValue {
    GT_PTR32(GtHObject) object;
} GtHValue;
typedef struct GtAdhocContext {
    GT_PTR32(GtHObject) self;
} GtAdhocContext;

/* HObject vtable slots used here (guest offsets in comments). */
typedef void (*GtFn_GtHObjectVtbl_slots_00)(void);
typedef void (*GtFn_GtHObjectVtbl_to_string)(GtHValue *, GtHObject *);
typedef void (*GtFn_GtHObjectVtbl_slots_10)(void);
typedef float (*GtFn_GtHObjectVtbl_slot_28)(GtHObject *, s32);
typedef void (*GtFn_GtHObjectVtbl_slot_2c)(void);
typedef s32 (*GtFn_GtHObjectVtbl_to_bool)(GtHObject *);
typedef void (*GtFn_GtHObjectVtbl_slots_34)(void);
typedef s32 (*GtFn_GtHObjectVtbl_to_int)(GtHObject *);
typedef void (*GtFn_GtHObjectVtbl_slot_40)(void);
typedef u32 (*GtFn_GtHObjectVtbl_slot_44)(GtHObject *);
typedef u32 (*GtFn_GtHObjectVtbl_slot_48)(GtHObject *);
typedef u32 (*GtFn_GtHObjectVtbl_slot_4c)(GtHObject *);
typedef u64 (*GtFn_GtHObjectVtbl_to_long)(GtHObject *);
typedef float (*GtFn_GtHObjectVtbl_to_float)(GtHObject *);
typedef void (*GtFn_GtHObjectVtbl_slots_58)(void);
typedef s32 (*GtFn_GtHObjectVtbl_array_has)(GtHObject *, void *);
typedef void (*GtFn_GtHObjectVtbl_array_get)(GtHValue *, GtHObject *, void *);
typedef void (*GtFn_GtHObjectVtbl_array_set)(GtHObject *, void *, GtHValue *);
typedef void (*GtFn_GtHObjectVtbl_slots_a4)(void);
typedef u32 (*GtFn_GtHObjectVtbl_binary_size)(GtHObject *);
typedef const void *(*GtFn_GtHObjectVtbl_binary_data)(GtHObject *, u32);
typedef void (*GtFn_GtHObjectVtbl_slots_e0)(void);
typedef void (*GtFn_GtHObjectVtbl_slot_108)(GtHObject *, void *);
struct GtHObjectVtbl {
    GT_FNPTR32(GtFn_GtHObjectVtbl_slots_00) slots_00[3];                              /* +0x00..0x08 */
    GT_FNPTR32(GtFn_GtHObjectVtbl_to_string) to_string;      /* +0x0c */
    GT_FNPTR32(GtFn_GtHObjectVtbl_slots_10) slots_10[6];                              /* +0x10..0x24 */
    GT_FNPTR32(GtFn_GtHObjectVtbl_slot_28) slot_28;           /* +0x28: numeric element getter */
    GT_FNPTR32(GtFn_GtHObjectVtbl_slot_2c) slot_2c;                                  /* +0x2c */
    GT_FNPTR32(GtFn_GtHObjectVtbl_to_bool) to_bool;                        /* +0x30 */
    GT_FNPTR32(GtFn_GtHObjectVtbl_slots_34) slots_34[2];                              /* +0x34..0x38 */
    GT_FNPTR32(GtFn_GtHObjectVtbl_to_int) to_int;                         /* +0x3c */
    GT_FNPTR32(GtFn_GtHObjectVtbl_slot_40) slot_40;                                  /* +0x40 */
    GT_FNPTR32(GtFn_GtHObjectVtbl_slot_44) slot_44;                        /* +0x44 */
    GT_FNPTR32(GtFn_GtHObjectVtbl_slot_48) slot_48;                        /* +0x48 */
    GT_FNPTR32(GtFn_GtHObjectVtbl_slot_4c) slot_4c;                        /* +0x4c */
    GT_FNPTR32(GtFn_GtHObjectVtbl_to_long) to_long;                        /* +0x50 */
    GT_FNPTR32(GtFn_GtHObjectVtbl_to_float) to_float;                     /* +0x54 */
    GT_FNPTR32(GtFn_GtHObjectVtbl_slots_58) slots_58[16];                             /* +0x58..0x94 */
    GT_FNPTR32(GtFn_GtHObjectVtbl_array_has) array_has;           /* +0x98 */
    GT_FNPTR32(GtFn_GtHObjectVtbl_array_get) array_get; /* +0x9c */
    GT_FNPTR32(GtFn_GtHObjectVtbl_array_set) array_set; /* +0xa0 */
    GT_FNPTR32(GtFn_GtHObjectVtbl_slots_a4) slots_a4[13];                             /* +0xa4..0xd4 */
    GT_FNPTR32(GtFn_GtHObjectVtbl_binary_size) binary_size;                    /* +0xd8 */
    GT_FNPTR32(GtFn_GtHObjectVtbl_binary_data) binary_data; /* +0xdc */
    GT_FNPTR32(GtFn_GtHObjectVtbl_slots_e0) slots_e0[10];                             /* +0xe0..0x104 */
    GT_FNPTR32(GtFn_GtHObjectVtbl_slot_108) slot_108;           /* +0x108 */
};
struct GtHObject {
    GT_PTR32(const GtHObjectVtbl) vtbl;                              /* +0x00 */
};
typedef struct RaceStateEntryObject {
    GtHObject base;                    /* +0x00 */
    u32 pad_04;                        /* +0x04 */
    CarParameterHandle car_parameter;  /* +0x08 */
} RaceStateEntryObject;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(RaceStateEntryObject, car_parameter) == 0x08, "entry object car parameter");
#endif
typedef struct GtHValueArray {
    GT_PTR32(const GtHObjectVtbl) vtbl;                              /* +0x00 */
    u32 unk_04;                                             /* +0x04 */
    u32 unk_08;                                             /* +0x08 */
    u32 unk_0c;                                             /* +0x0c */
    u32 unk_10;                                             /* +0x10 */
    GT_PTR32(GtHValue) begin;                                        /* +0x14 */
    GT_PTR32(GtHValue) end;                                          /* +0x18 */
    GT_PTR32(GtHValue) cap;                                          /* +0x1c */
} GtHValueArray;
/* MBlob object reached from script arguments (0x20 bytes; layout from save.h). */
typedef struct GtMBlobData {
    u8 pad_00[0x14];                                        /* +0x00..+0x13 */
    GT_PTR32(const void) data;                                       /* +0x14 */
    u32 size;                                               /* +0x18 */
    u32 owned;                                              /* +0x1c */
} GtMBlobData;
typedef struct GtNetworkGameInfo {
    GT_PTR32(void) field_00;                                         /* +0x00 */
} GtNetworkGameInfo;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GtHObjectVtbl, to_string) == 0x0c, "GtHObjectVtbl to_string");
_Static_assert(offsetof(GtHObjectVtbl, to_int) == 0x3c, "GtHObjectVtbl to_int");
_Static_assert(offsetof(GtHObjectVtbl, slot_44) == 0x44, "GtHObjectVtbl slot_44");
_Static_assert(offsetof(GtHObjectVtbl, slot_48) == 0x48, "GtHObjectVtbl slot_48");
_Static_assert(offsetof(GtHObjectVtbl, to_long) == 0x50, "GtHObjectVtbl to_long");
_Static_assert(offsetof(GtHObjectVtbl, to_float) == 0x54, "GtHObjectVtbl to_float");
_Static_assert(offsetof(GtHObjectVtbl, array_has) == 0x98, "GtHObjectVtbl array_has");
_Static_assert(offsetof(GtHObjectVtbl, binary_size) == 0xd8, "GtHObjectVtbl binary_size");
_Static_assert(offsetof(GtHObjectVtbl, binary_data) == 0xdc, "GtHObjectVtbl binary_data");
_Static_assert(offsetof(GtMBlobData, data) == 0x14, "GtMBlobData data");
_Static_assert(offsetof(GtMBlobData, size) == 0x18, "GtMBlobData size");
_Static_assert(sizeof(GtMBlobData) == 0x20, "GtMBlobData size");
#endif

/* Script-callable method ABI: (result slot, self slot, argc, argv) for instance
 * methods; argv is an array of object pointers. */

/* Adhoc value and holder helpers (typed views of the shared VM/refcount helpers). */
void gt_hvalue_new_int(GtHValue *out, s32 value);
void gt_hvalue_new_bool(GtHValue *out, u8 value);
void gt_hvalue_new_float(GtHValue *out, float value);
void gt_hvalue_assign(GtHValue *dst, GtHObject *object);
u32 gt_hvalue_release(GtHValue *slot);
void gt_hvalue_throw(const char *message);
void gt_assert_fail(const char *message);
void gt_hvalue_init(GtHValue *slot, const GtHValue *src);
void gt_holder_copy_00272aac(GtHValue *dst, const GtHValue *src);
void gt_hstring_new(GtHValue *out, const char *text, void *tag);
void gt_hvalue_from_string(GtHValue *out, const GtHValue *str);
void gt_harray_new(GtHValue *out);
void gt_harray_new_sized(GtHValue *out, u32 size);
void gt_harray_copy_elem_00257a78(GtHValue *dst, const GtHValue *src);
void gt_harray_vector_insert_0038603c(void *vec, void *elem_pos, const GtHValue *elem);
void gt_hobject_to_array(GtHValue *out, GT_PTR32(GtHObject) *argv);
s32 gt_hobject_is_instance(GtHObject *object, void *type);
void *gt_string_class_00267f34(void);
void *gt_guest_alloc_0035e344(u32 size);
void gt_guest_memset_00332018(void *dst, u32 value, u32 len);
void gt_guest_memcpy_00375a88(void *dst, const void *src, u32 len);
void gt_guest_delete_00331254(void *ptr);
void gt_lwmutex_lock(GtMutexOpaque *self);
void gt_lwmutex_unlock(GtMutexOpaque *self);
void *gt_mem_alloc(u32 size, u32 align);
void *gt_malloc(u32 size);
void gt_guest_free(void *ptr);
void gt_guest_delete(void *ptr);
void *gt_guest_strncpy(char *dst, const char *src, u32 len);
void *gt_guest_memcpy(void *dst, const void *src, u32 len);
void *gt_guest_memset(void *dst, u32 value, u32 len);

/* Adhoc `self as Class` casts and their engine accessors. */
void adhoc_as_class_00013fcc(GtHValue *out_slot, const void *source_slot);
void adhoc_as_class_000208e4(GtHValue *out_slot, const void *source_slot);
void adhoc_as_class_000257a8(GtHValue *out_slot, const void *source_slot);
void adhoc_as_class_00043008(GtHValue *out_slot, const void *source_slot);
void adhoc_as_class_001a7370(GtHValue *out_slot, const void *source_slot);
void adhoc_as_class_00165244(GtHValue *out_slot, const void *source_slot);
CalendarData *core_accessors_00013a54(MCalendar *self);
OrganizerHandle *core_accessors_000254d0(MOrganizer *self);
RaceParameterHandle *core_accessors_00042e50(MRaceParameter *self);
RaceState *core_accessors_0005adf8(OrganizerHandle *self);
RaceState *core_accessors_0005a710(OrganizerHandle *self);
void *core_accessors_00113840(OrganizerCamera *self);
void *organizer_find_personal_status_0005a41c(OrganizerHandle *h, u32, u32, u32);

/* Typed engine helpers (address-suffixed, resolved by the harness/build). */
extern s32 organizer_entry_find_by_tag_000f4a14(OrganizerEntryList *list, u32 tag);
extern CarDriverParameterCreated *organizer_entry_lookup_000f4d0c(OrganizerEntryList *list, u32 tag, s32 index);
extern u32 calendar_day_from_text_0031ca54(const void *table, GtHObject *text, u32 fallback);
extern void calendar_event_append_00014168(CalendarData *cal, const CalendarEvent *event);
extern void calendar_event_build_000143d4(CalendarData *cal, u32 today, u32 named, u32 unused_a3,
                                          u32 value_08, u32 unused_high, u8 flag_0c, u32 value_10,
                                          GtHValue *text_cell);
extern s32 gt_string_try_free_0035c804(void *refcount, u32 amount);
extern void gt_string_free_0038142c(void *header, void *tag);
extern GtHValue *gt_string_cell_append_003815e0(GtHValue *cell, const GtHValue *text);
extern s32 race_operator_slot_active_000594cc(RaceOperatorSlot *slot);
extern CarParameterHandle *race_operator_slot_account_car_parameter_0005954c(RaceOperatorSlot *slot);
extern CarParameterHandle *race_operator_slot_account_fixed_car_parameter_0005955c(RaceOperatorSlot *slot);
extern CarDriverParameterHandle *race_operator_slot_account_driver_parameter_0005956c(RaceOperatorSlot *slot,
                                                                                       s32 driver);
extern void race_operator_slot_reset_000595e0(RaceOperatorSlot *slot);
extern void race_operator_lock_003304e0(GtMutexOpaque *lock);
extern u32 race_operator_unlock_0033057c(GtMutexOpaque *lock);
extern u32 race_operator_build_race_util_0005db20(OrganizerHandle *organizer, RaceParameterHandle *param,
                                                  void *game_condition, void *gadget_condition,
                                                  void *race_build_parameter);
extern void race_parameter_release_000d1afc(RaceParameterHandle *param);
extern void game_condition_release_0009006c(void *condition);
extern void gadget_condition_release_0008fd08(void *condition);
extern void race_build_parameter_release_000d03e4(void *param);
extern void gt_guest_free_00360654(void *ptr);
extern u8 race_parameter_is_online_000d0c9c(RaceParameterHandle *handle);
extern void st_structure_seed_00020774(GtHValue *out);
extern void st_structure_new_0024eab8(GtHValue *out, GtHObject *structure_type, const void *data,
                                       s32 count, void (*release)(void *), u32 b);
extern u32 organizer_start_session_impl_0005dcb0(OrganizerHandle *organizer, RaceParameterHandle *param,
                                                u32 flag1_word, u32 flag2_word, u32 flag3_word, u32 flag4_word);
extern void gt_hvalue_new_bool_00293a6c(GtHValue *out, u8 value);
extern u32 DAT_00570fd0;
extern GtHObject DAT_00570fdc;

static inline void gt_hstring_release_object(GtHObject *object, void *tag)
{
    u8 *p = (u8 *)object;
    if (p != 0 && p - 0xC != (u8 *)&DAT_00570fd0 &&
        gt_string_try_free_0035c804(p - 4, 0xffffffffu) < 1)
        gt_string_free_0038142c(p - 0xC, tag);
}

/* Additional typed engine helpers for readable race natives. */
extern GtHValue *organizer_race_sound_holder_00025314(MOrganizer *self);
extern void organizer_set_race_sound_value_00025538(MOrganizer *self, GtHValue *value);
extern void organizer_set_sound_context_value_000254d8(MOrganizer *self, GtHValue *value);
extern void gt_hvalue_from_sound_00031bd8(GtHValue *out, GT_PTR32(GtHObject) *argv);
extern void gt_hvalue_from_sound_context_0021e050(GtHValue *out, GT_PTR32(GtHObject) *argv);
extern u64 calendar_event_value_0012c0c0(u32 value);
extern u64 calendar_event_value_tagged_0012c0b0(u32 value);
extern void fn_format_event_date_002ba090(u32 value, char *buffer, u32 size);
extern void gt_hvalue_new_mpdi_network_user_id_00229a98(GtHValue *out);
extern u32 mpdi_network_user_id_value_002291b8(GtHObject *object);
extern s32 race_state_host_matches_000d5f2c(RaceState *state, u32 user_id);
extern s32 race_state_is_host_000d5ef8(RaceState *state);
extern u8 race_state_is_online_000da9cc(RaceState *state);
extern u32 race_state_sector_count_000d6880(RaceState *state);
extern s32 race_state_ghost_slot_id_000d69e0(RaceState *state, s32 entry);
extern s32 race_state_gadget_id_from_name_000d6f90(RaceState *state, const char *name);
extern void race_state_set_pilot_in_vehicle_000d2928(RaceState *state, s32 entry, u32 enabled);
extern void race_state_set_application_time_limit_no_stop_at_pause_000d6d9c(RaceState *state, u32 enabled);
extern void car_parameter_local_init_000a39ac(CarParameterHandle *car, u32 flag_word);
extern void car_parameter_local_destroy_000a3548(CarParameterHandle *car);
extern void car_parameter_handle_copy_000a2c18(CarParameterHandle *dst, const CarParameterHandle *src);
extern void organizer_set_application_end_session_0005a9ec(OrganizerHandle *h, u32 seconds);
extern void organizer_set_no_input_limit_0005a9f8(OrganizerHandle *h, u32 frames);
extern void *organizer_game_condition_object_0005ae04(OrganizerHandle *h);
extern RaceDisplayData *organizer_race_display_base_0005ae4c(OrganizerHandle *h);
extern void organizer_writeback_car_parameter_out_of_session_0005ac98(OrganizerHandle *h, s32 entry);
extern void organizer_set_changeable_driver_parameter_0005ad58(OrganizerHandle *h, s32 entry, s32 slot,
                                                               CarDriverParameterHandle *driver);
extern s32 organizer_pause_handle_available_0005aeec(OrganizerHandle *h);
extern void organizer_pause_handle_disable_0005af0c(OrganizerHandle *h);
extern void organizer_pause_handle_enable_0005af18(OrganizerHandle *h);
extern u32 organizer_pause_available_0005af24(OrganizerHandle *h);
extern void organizer_pause_available_disable_0005af44(OrganizerHandle *h);
extern void organizer_pause_available_enable_0005af50(OrganizerHandle *h);
extern s32 organizer_pause_state_0005af5c(OrganizerHandle *h);
extern void organizer_set_pause_race_0005af78(OrganizerHandle *h, u32 enabled_word);
extern void organizer_set_no_disp_vehicle_0005b004(OrganizerHandle *h, s32 flag);
extern void organizer_set_driver_debug_0005b028(OrganizerHandle *h, s32 flag);
extern void organizer_set_crowd_debug_0005b048(OrganizerHandle *h, s32 flag);
extern void organizer_to_pit_stop_entry_0005b66c(OrganizerHandle *h, s32 entry);
extern u8 organizer_synchronized_management_0005bca4(OrganizerHandle *h);
extern void organizer_leave_race_impl_0005bf1c(OrganizerHandle *h, s32 entry, CarParameterHandle *out);
extern u32 organizer_restart_network_race_0005c500(OrganizerHandle *h, RaceParameterHandle *param,
                                                   u32 a2_word, u32 a3_word);
extern void organizer_start_vehicle_pit_work_0005cad8(OrganizerHandle *h, s32 entry,
                                                      RacePitWorkRequest *request);
extern void organizer_leave_entry_impl_0005dc2c(OrganizerHandle *h, s32 entry, CarParameterHandle *out);
extern u8 organizer_start_replay_with_current_race_0005ebf8(OrganizerHandle *h);
extern CarParameterHandle *race_operator_slot_car_parameter_000581ac(RaceOperatorHandle *h, s32 slot);
extern s32 race_operator_slot_count_000582b4(RaceOperatorHandle *h);
extern s32 race_operator_make_reservation_00058bcc(RaceOperatorHandle *h, const char *name,
                                                   const char *owner, u32 flag_word,
                                                   CarParameterHandle *car,
                                                   GT_PTR32(CarDriverParameterHandle) *drivers);
extern u8 race_operator_load_ghost_replay_00058cdc(RaceOperatorHandle *h, s32 mode, void *info_field,
                                                   const void *data, u32 size);
extern RaceStateEntryObject *race_state_entry_object_000d8d28(RaceState *state, s32 entry);
extern void camera_set_car_camera_motion_00113958(OrganizerCamera *camera, const void *motion);
extern void camera_set_world_camera_motion_00113960(OrganizerCamera *camera, const void *motion);
extern void organizer_set_pit_mode_0005b6ec(OrganizerHandle *h, s32 entry, u32 a_word, u32 b_word);

/* Organizer/Sound/camera engine helpers called by the race natives. */
void organizer_set_organizer_0005a424(OrganizerHandle *self, RaceOperatorData *operator_data);
void organizer_set_game_condition_object_00090098(void *condition, void *value);
void organizer_set_gadget_condition_object_0008fc40(void *condition, void *value);
extern s32 race_state_can_enter_course_000d3fb4(RaceState *state);
extern s32 race_state_loading_car_done_000d3ff8(RaceState *state);
extern u32 race_state_course_effect_000d1eac(void *state_plus4);
extern u8 organizer_request_loading_course_0005a7dc(OrganizerHandle *h);
void race_state_set_end_session_second_000d6d14(RaceState *state, u32 seconds);
void race_state_set_no_input_limit_second_000d6d54(RaceState *state, u32 seconds);
u32 race_state_request_loading_course_000d4154(RaceState *state, u32 value);
void organizer_request_loading_course_0005a848(OrganizerHandle *self);
void organizer_begin_course_0005bc4c(OrganizerHandle *self);
void organizer_enter_course_00062918(OrganizerData *data);
void race_state_enter_course_000d2e58(RaceState *state);
void camera_set_window_max_00113f54(OrganizerCamera *camera, s32 value);
u32 camera_window_max_00113840(OrganizerCamera *camera);
void sound_target_set_enabled_002b4858(void *sound_target, u8 enabled);
void organizer_set_event_callback_0005a758(OrganizerHandle *self, void (*callback)(void), u32 value);
void organizer_register_listener_a_00025598(void *object);
void organizer_register_listener_b_00025604(void *object);
void course_gadget_set_mode_000ee7f8(void *gadget, u32 mode);
void organizer_set_race_operator_0005a424(OrganizerHandle *self, RaceOperatorData *data);
extern void organizer_copy_driver_parameter_0005cff8(OrganizerHandle *h, s32 entry, s32 slot,
                                                     CarDriverParameterHandle *driver);
extern s32 organizer_entry_race_0005cfd8(OrganizerHandle *h, s32 entry, CarParameterHandle *car);
extern const void *network_game_info_race_parameter_00304ac0(GtNetworkGameInfo *info);
extern u32 camera_type_00113918(OrganizerCamera *camera, s32 index);
extern void camera_subject_position_00113f78(float *out, OrganizerCamera *camera, s32 index);
extern void camera_subject_quaternion_00113fac(float *out, OrganizerCamera *camera, s32 index);
extern float race_state_course_length_000d6460(RaceState *state);
extern s32 race_state_crowd_debug_flag_000d299c(RaceState *state);
extern s32 race_state_driver_debug_flag_000d298c(RaceState *state);
extern RaceStateEntryTiming *race_state_entry_timing_000db13c(RaceState *state, s32 entry);
extern u32 network_game_info_size_003049d4(void *info);
extern void *network_alloc_003275e0(u32 size);
extern void *network_buffer_fill_00332018(void *buffer, u32 value, u32 count);
extern void network_buffer_free_00331254(void *buffer, u32 a, u32 b);
extern u8 organizer_in_course_0005a9b8(OrganizerHandle *h);
extern u8 organizer_has_loading_car_done_0005a91c(OrganizerHandle *h);

/* Typed helper declarations for readable race natives. */
extern s32 calendar_days_from_ymd_003172f4(s32 year, s32 month, s32 day);
extern s32 calendar_epoch_day_00013924(void);
extern s32 camera_meter_disp_mode_00113a98(OrganizerCamera *camera);
extern void camera_reset_force_00113e90(OrganizerCamera *camera);
extern void camera_set_target_v_00113ac0(OrganizerCamera *camera, s32 value);
extern void camera_set_use_auto_in_car_replay_00113acc(OrganizerCamera *camera, s32 value);
extern void gt_hvalue_new_car_driver_parameter_0004b674(GtHValue *out, CarDriverParameterHandle *driver);
extern void gt_hvalue_new_car_parameter_00053ee4(GtHValue *out, CarParameterHandle *car, u32 flag);
extern void gt_hvalue_new_date_0025ba8c(GtHValue *out, s32 value);
extern void gt_hvalue_new_long_00259ee8(GtHValue *out, void *, u32, u32);
extern void gt_hvalue_new_mblob_00240d9c(GtHValue *out, void *buffer, u32 size, u32 owned);
extern void gt_hvalue_new_mgadget_condition_00041694(GtHValue *out, void *condition);
extern void gt_hvalue_new_mgame_condition_0004242c(GtHValue *out, void *condition);
extern void gt_hvalue_new_mrace_parameter_00044db8(GtHValue *out, RaceParameterHandle *param);
extern void gt_hvalue_new_null_00272aa0(GtHValue *out);
extern void gt_hvalue_new_race_build_parameter_00040530(GtHValue *out, const void *build_param);
extern void mcar_driver_parameter_from_arg_00049660(GtHValue *out, GT_PTR32(GtHObject) *argv);
extern CarDriverParameterHandle *mcar_driver_parameter_handle_000493d8(GtHObject *object);
extern void mcar_parameter_from_arg_000507c4(GtHValue *out, GT_PTR32(GtHObject) *argv);
extern CarParameterHandle *mcar_parameter_handle_00050678(GtHObject *object);
extern void *mgadget_condition_data_00040634(GtHObject *object);
extern void mgadget_condition_from_arg_000407e8(GtHValue *out, GT_PTR32(GtHObject) *argv);
extern void *mgame_condition_data_00041798(GtHObject *object);
extern void mgame_condition_from_arg_000418d0(GtHValue *out, GT_PTR32(GtHObject) *argv);
extern const u32 *mrace_build_parameter_data_0003f404(GtHObject *object);
extern void mrace_build_parameter_from_arg_0003f5a8(GtHValue *out, GT_PTR32(GtHObject) *argv);
extern void network_game_info_clear_00304ae0(void *info);
extern void *network_game_info_root_00305314(void);
extern GtNetworkGameInfo *network_game_info_shift_0030580c(void *info);
extern u8 network_game_info_valid_003049ec(void *info);
extern OrganizerCamera *organizer_camera_0005a710(OrganizerHandle *h);
extern u8 organizer_is_free_run_0005abfc(OrganizerHandle *h);
extern void camera_set_no_disp_back_mirror_00113970(OrganizerCamera *camera, u8 enabled);
extern u8 organizer_can_start_replay_with_current_race_0005ea90(OrganizerHandle *h);
extern u32 organizer_clear_personal_status_0005a414(OrganizerHandle *h);
extern u8 organizer_complete_vehicle_pit_work_0005b80c(OrganizerHandle *h, s32 entry);
extern void organizer_enable_single_online_race_0005e2b8(OrganizerHandle *h);
extern void organizer_end_external_replay_buffer_0005aee0(OrganizerHandle *h);
extern void organizer_end_session_0005b46c(OrganizerHandle *h);
extern void organizer_exit_course_0005a940(OrganizerHandle *h);
extern void organizer_finalize_0005f340(OrganizerHandle *h);
extern void organizer_finish_track_day_0005b460(OrganizerHandle *h);
extern s32 organizer_get_account_id_0005a570(OrganizerHandle *h, s32 entry);
extern s32 organizer_get_camera_target_0005a6d0(OrganizerHandle *h, s32 entry);
extern s32 organizer_get_driving_line_disp_flag_0005a22c(OrganizerHandle *h, s32 entry);
extern s32 organizer_get_driving_slot_id_0005a61c(OrganizerHandle *h, s32 entry);
extern s32 organizer_get_entry_state_0005a4c4(OrganizerHandle *h, s32 entry);
extern s32 organizer_get_remain_m_sec_to_start_0005a65c(OrganizerHandle *h, s32 entry);
extern s32 organizer_get_riding_driver_index_0005a5a0(OrganizerHandle *h, s32 entry);
extern s32 organizer_get_riding_slot_id_0005a5bc(OrganizerHandle *h, s32 entry);
extern s32 organizer_get_running_state_0005a4d0(OrganizerHandle *h, s32 entry);
extern void organizer_initialize_0005f094(OrganizerHandle *h);
extern u8 organizer_load_car_sync_0005a8dc(OrganizerHandle *h);
extern u32 organizer_load_course_sync_0005a878(OrganizerHandle *h);
extern RaceDisplayData *organizer_race_display_0005ae58(OrganizerHandle *h);
extern void *organizer_replay_buffer_0005ae70(OrganizerHandle *h);
extern s32 organizer_ride_driver_0005bc2c(OrganizerHandle *h, s32 entry);
extern void organizer_set_buffer_decrypt_manager_0005a18c(OrganizerHandle *h, void *manager);
extern void organizer_set_camera_target_0005a6e0(OrganizerHandle *h, s32 target, s32 value);
extern void organizer_set_camera_window_controller_port_0005a740(OrganizerHandle *h, s32 target, s32 port);
extern void organizer_set_changeable_car_parameter_0005ac80(OrganizerHandle *h, s32 slot, CarParameterHandle *car);
extern void organizer_set_changeable_car_parameter_0005ac8c(OrganizerHandle *h, s32 slot, CarParameterHandle *car);
extern void organizer_set_driving_line_disp_flag_0005a1f0(OrganizerHandle *h, s32 entry, u32 enabled_word);
extern void organizer_set_game_condition_0005ae1c(OrganizerHandle *h, void *condition);
extern void organizer_set_matching_complete_0005abb0(OrganizerHandle *h);
extern void organizer_set_network_start_sync_0005aa48(OrganizerHandle *h, void *value);
extern void organizer_set_riding_driver_index_0005cad0(OrganizerHandle *h, s32 entry, s32 driver);
extern void organizer_start_track_day_0005b444(OrganizerHandle *h);
extern RaceState *organizer_state_0005adec(OrganizerHandle *h);
extern void *organizer_stop_game_object_loop_0005c06c(OrganizerHandle *h);
extern void *organizer_sync_game_object_loop_0005a764(OrganizerHandle *h);
extern s32 organizer_sync_reload_course_0005be4c(OrganizerHandle *h, u32 flag_word);
extern u8 organizer_wait_other_entries_0005a81c(OrganizerHandle *h, s32 count);
extern u8 organizer_wait_regular_racers_0005aa28(OrganizerHandle *h, s32 count);
extern void race_display_fetch_0008f6d4(RaceDisplayData *display);
extern s32 race_display_get_target_0008f684(RaceDisplayData *display, s32 entry);
extern void race_display_set_target_0008f68c(RaceDisplayData *display, s32 arg0, s32 arg1);
extern u8 race_operator_allocate_resource_00057fe0(RaceOperatorHandle *h);
extern void race_operator_apply_account_parameters_00059110(RaceOperatorHandle *h, s32 index);
extern u8 race_operator_check_in_00059010(RaceOperatorHandle *h);
extern u32 race_operator_check_out_000588a8(RaceOperatorHandle *h);
extern u32 race_operator_clear_personal_status_00057be8(RaceOperatorHandle *h);
extern void race_operator_clear_resource_000580d4(RaceOperatorHandle *h);
extern void race_operator_destroy_race_00058538(RaceOperatorHandle *h);
extern void race_operator_disable_replay_00058ba4(RaceOperatorHandle *h);
extern s32 race_operator_entry_slot_000582c0(RaceOperatorHandle *h, s32 entry);
extern u8 race_operator_forward_series_00057cc0(RaceOperatorHandle *h);
extern s32 race_operator_get_account_slot_id_00058b60(RaceOperatorHandle *h, s32 slot);
extern s32 race_operator_get_other_slot_driver_num_00058290(RaceOperatorHandle *h, s32 slot);
extern u8 race_operator_join_race_00057da8(RaceOperatorHandle *h);
extern void race_operator_pop_series_course_code_0005888c(RaceOperatorHandle *h);
extern u8 race_operator_push_series_course_code_00058848(RaceOperatorHandle *h, u32 unused, u32 code_lo, u32 code_hi);
extern void race_operator_return_to_paddock_0005907c(RaceOperatorHandle *h);
extern u8 race_operator_set_other_slot_driver_parameter_00058250(RaceOperatorHandle *h, s32 slot, s32 index, CarDriverParameterHandle *driver);
extern void race_operator_set_slot_car_parameter_00058978(RaceOperatorHandle *h, s32 slot, CarParameterHandle *car);
extern void race_operator_set_slot_driver_parameter_000581d0(RaceOperatorHandle *h, s32 slot, s32 index, CarDriverParameterHandle *driver);
extern void race_operator_slot_restore_car_parameter_00058164(RaceOperatorHandle *h, s32 slot);
extern void race_operator_store_account_driver_parameter_00058a48(RaceOperatorHandle *h, s32 slot);
extern void race_operator_writeback_account_parameters_000582c8(RaceOperatorHandle *h);
extern u32 race_parameter_get_grid_num_000d236c(RaceParameterHandle *h, s32 slot);
extern u32 race_parameter_get_slot_id_on_grid_000d2294(RaceParameterHandle *h, s32 slot);
extern s32 race_state_check_accept_race_request_000d2d58(RaceState *state, s32 entry);
extern void race_state_clear_course_gadget_000dcc50(RaceState *state);
extern s32 race_state_display_best_lap_time_000db324(RaceState *state, s32 entry, u32 flag_word);
extern void race_state_drop_request_000d36ec(RaceState *state, s32 entry);
extern s32 race_state_entry_control_type_000d8858(RaceState *state, s32 entry);
extern u8 race_state_is_getting_pilot_000d2958(RaceState *state, s32 entry);
extern u8 race_state_start_race_request_000d3794(RaceState *state, s32 entry);
extern void replay_buffer_kill_all_ghosts_0008d574(void *buffer);


/* Local RaceParameterStorage (guest 8 bytes: handle + type tag) used by MRaceParameter natives. */
typedef struct RaceParameterStorage {
    RaceParameterHandle handle;                             /* +0x00 */
    GT_PTR32(const void) type;                                       /* +0x04 */
} RaceParameterStorage;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(sizeof(RaceParameterHandle) == 4, "RaceParameterHandle size");
_Static_assert(offsetof(RaceParameterStorage, type) == 4, "RaceParameterStorage type");
#endif

/* Calendar engine helpers. */
extern const char *calendar_event_name_00013934(const CalendarEvent *event);
extern void calendar_split_today_0001399c(const CalendarData *cal, s32 *year, u32 *month, u32 *day);
extern CalendarEvent *calendar_event_at_00013dd0(CalendarData *cal, s32 index);
extern void calendar_event_init_course_00014210(CalendarData *cal, u32 day, u32 id_lo, u32 id_hi,
                                                u8 flags, u32 extra6, u32 val_lo, u32 val_hi,
                                                u8 day_code, u32 p9, u32 p10, u32 p11);
extern void calendar_event_init_license_00014264(CalendarData *cal, u32 day, u32 a, u32 b,
                                                 u32 c, u32 d);
extern void gt_hvalue_new_assoc_0027d3f4(GtHValue *out);
extern const char *calendar_text_lookup_0031c968(const void *table, u32 key);
extern void gt_hstring_new_0027d3f4(GtHValue *out);

/* MRaceSpec conversion helpers. */
extern void gt_hvalue_new_mrace_spec_000362f4(GtHValue *out);
extern void *mrace_spec_class_00034d64(void);
extern void mrace_spec_from_arg_00034fbc(GtHValue *out, GT_PTR32(GtHObject) *argv);
extern void *mrace_spec_core_00034dc4(GtHObject *spec_obj);
extern void mrace_spec_assign_text_00034e28(GtHObject *spec_obj, GtHObject *text);
extern void mrace_spec_reset_from_self_00034e68(GtHObject *spec_obj, u32 unused, u32 code_lo, u32 code_hi);
extern u64 mrace_spec_field_10_0012d970(void *core);
extern u8 mrace_spec_penalty_level_0012d70c(void *core);
extern s32 mrace_spec_race_type_0012d6dc(void *core);
extern u8 mrace_spec_complete_type_0012d6f4(void *core);
extern u8 mrace_spec_start_type_0012d718(void *core);
extern u8 mrace_spec_race_limit_laps_0012d790(void *core);
extern u16 mrace_spec_race_limit_minute_0012d6d0(void *core);
extern u8 mrace_spec_entry_max_0012d784(void *core);
extern u32 mrace_spec_time_to_start_0012d6e8(void *core);
extern u32 mrace_spec_time_to_finish_0012d700(void *core);
extern u8 mrace_spec_launch_speed_0012dadc(void *core, u32 index);
extern u16 mrace_spec_launch_position_0012dafc(void *core, u32 index);
extern u8 mrace_spec_boost_param0_a_0012d820(void *core);
extern u8 mrace_spec_boost_param1_a_0012d82c(void *core);
extern u8 mrace_spec_boost_param2_a_0012d838(void *core);
extern u8 mrace_spec_boost_param0_b_0012d85c(void *core);
extern u8 mrace_spec_boost_param1_b_0012d844(void *core);
extern u8 mrace_spec_boost_param2_b_0012d850(void *core);
extern void race_parameter_set_event_code_000d1ed0(RaceParameterHandle *h, u32, u32, u32, u8);
extern void race_parameter_handle_penalty_time_000d0fd8(RaceParameterHandle *h, u32 kind, s32 value);
extern void race_parameter_handle_penalty_level_000d0fe4(RaceParameterHandle *h, u32 kind, s32 value);
extern void race_parameter_local_init_000d25dc(RaceParameterStorage *storage);
extern void race_parameter_local_copy_000d1108(RaceParameterStorage *storage, const void *source);
extern void race_parameter_local_destroy_000d1cf0(RaceParameterStorage *storage);

/* Replay/ghost/display engine helpers used by the remaining natives. */
extern u32 organizer_replay_buffer_prepare_0008d608(void *buffer);
extern void organizer_replay_buffer_release_0008d5f0(void *buffer);
extern void organizer_replay_buffer_release2_0008d600(void *buffer);
extern u32 organizer_replay_buffer_id_0008e138(void *buffer);
extern void *organizer_replay_buffer_data_0008d5e0(void *buffer);
extern void *organizer_replay_buffer_ghost_0008d644(void *buffer);
extern u32 organizer_ghost_size_0008e0a0(void *ghost);
extern void *organizer_ghost_data_0008d4a0(void *ghost);
extern void organizer_replay_buffer_dump_0005a164(OrganizerHandle *h, const void *data, u32 size);
extern u64 organizer_replay_buffer_check_0005a144(OrganizerHandle *h, const void *data, u32 size);
extern void organizer_replay_buffer_apply_ghost_0005a68c(OrganizerHandle *h, s32 entry,
                                                         const void *data, u32 size);
extern void *organizer_take_prepared_replay_buffer_0005ae7c(OrganizerHandle *h, u32 *size);
extern u32 organizer_begin_external_replay_buffer_0005aec0(OrganizerHandle *h, const void *data,
                                                           u32 size);
extern u32 organizer_prepare_replay_buffer_00060ac8(OrganizerHandle *h, const void *data, u32 size);
extern u32 organizer_check_ready_session_0005aa5c(OrganizerHandle *h);
extern void organizer_loading_course_speculation_0005a83c(OrganizerHandle *h, const void *ctx,
                                                         u32 low, u32 high);
extern void organizer_set_camera_0005b82c(OrganizerHandle *h, s32 a, s32 b);
extern void organizer_set_camera_with_mount_0005b838(OrganizerHandle *h, s32 a, s32 b, s32 c);
extern void organizer_replace_next_grid_0005b844(OrganizerHandle *h, RaceParameterHandle *param,
                                                 s32 unused_sort);
extern void organizer_initialize_camera_mode_0005a6f8(OrganizerHandle *h, u32 a, u32 b, u32 c);
extern void organizer_leave_entry_0005a714(OrganizerHandle *h, s32 entry);
extern void organizer_leave_session_0005a728(OrganizerHandle *h);
extern void organizer_leave_race_0005a734(OrganizerHandle *h);
extern const char *organizer_entry_name_0005a524(OrganizerHandle *h, s32 index);
extern const char *organizer_entry_country_0005a54c(OrganizerHandle *h, s32 index);
extern void organizer_set_entry_country_0005a554(OrganizerHandle *h, s32 index, const char *country);
extern void organizer_set_entry_name_0005a4bc(OrganizerHandle *h, s32 index, const char *name);
extern u32 organizer_racers_num_0005a4b8(OrganizerHandle *h);
extern u32 organizer_in_session_0005abdc(OrganizerHandle *h);
extern u32 organizer_in_course_0005a9a0(OrganizerHandle *h);
extern u32 organizer_has_loading_car_done_0005a8e8(OrganizerHandle *h);
extern u32 organizer_has_loaded_car_0005a8f4(OrganizerHandle *h);
extern u32 organizer_entry_count_0005ac1c(OrganizerHandle *h);
extern u64 organizer_current_course_code_0005a9d8(OrganizerHandle *h);
extern u64 organizer_network_course_code_0005abd0(OrganizerHandle *h);
extern u32 organizer_set_network_course_code_0005abd8(OrganizerHandle *h, s32 course);
extern u32 organizer_game_condition_0005ac40(OrganizerHandle *h);
extern s32 organizer_set_game_condition_0005ac64(OrganizerHandle *h, s32 condition);
extern u32 organizer_set_session_param_0005ac70(OrganizerHandle *h, s32 value);
extern u32 organizer_set_start_type_0005ac7c(OrganizerHandle *h, s32 value);
extern s32 organizer_entry_seed_0005ac88(OrganizerHandle *h);
extern void organizer_set_entry_seed_0005ac94(OrganizerHandle *h, s32 seed);
extern void organizer_restart_network_race_prepare_0005bd0c(OrganizerHandle *h);
extern u32 organizer_reload_course_0005bd54(OrganizerHandle *h, u32 unused, u32 code_lo, u32 code_hi);
extern void organizer_restart_network_race_0005bdb4(OrganizerHandle *h);
extern void organizer_reload_course_notify_0005bc80(OrganizerHandle *h, s32 a);
extern void organizer_reload_course_name_0005bc8c(OrganizerHandle *h, GtHObject *name);
extern u64 organizer_reload_course_from_arg_0012d014(GtHObject *name);
extern void organizer_set_race_sound_0005bd6c(OrganizerHandle *h, s32 mode);
extern void organizer_set_race_sound_0005bd70(OrganizerHandle *h);
extern void organizer_set_sound_context_0005c1b8(OrganizerHandle *h, s32 a, s32 b);
extern u8 organizer_race_sound_0005bd88(OrganizerHandle *h);
extern void organizer_set_sound_context_0005c804(OrganizerHandle *h, s32 context);
extern s32 organizer_sound_context_0005c8b0(OrganizerHandle *h);
extern void organizer_set_sound_context_extra_0005c8c4(OrganizerHandle *h, s32 a, s32 b);
extern u32 organizer_game_condition_slot_0005d050(OrganizerHandle *h, s32 a);
extern void organizer_game_condition_slot_set_0005d064(OrganizerHandle *h, s32 a, s32 b);
extern u32 organizer_game_condition_slot_get_0005d078(OrganizerHandle *h, s32 a);
extern s32 organizer_game_condition_state_0005d08c(OrganizerHandle *h);
extern s32 organizer_game_condition_state_0005d098(OrganizerHandle *h);
extern u32 organizer_game_condition_state_0005d0a4(OrganizerHandle *h);
extern void organizer_game_condition_state_set_0005d0b0(OrganizerHandle *h, s32 value);
extern RaceParameterHandle *organizer_get_current_race_0005ae84(OrganizerHandle *h);
extern void organizer_set_current_race_0005ae90(OrganizerHandle *h, RaceParameterHandle *param);
extern void organizer_restore_race_parameter_0005b458(OrganizerHandle *h);
extern void organizer_restore_race_parameter_0005b464(OrganizerHandle *h);
extern void organizer_set_initial_race_parameter_0005b2e8(OrganizerHandle *h, const void *source);
extern u32 organizer_start_replay_with_current_race_0005a3e4(OrganizerHandle *h);
extern u32 organizer_start_replay_with_race_0005a360(OrganizerHandle *h, RaceParameterHandle *param);
extern u32 organizer_can_start_replay_0005a3cc(OrganizerHandle *h);
extern u32 organizer_start_replay_mode_0005a2d4(OrganizerHandle *h);
extern u32 organizer_end_replay_mode_0005a2e0(OrganizerHandle *h);
extern u32 organizer_apply_replay_mode_0005a50c(OrganizerHandle *h);
extern u32 organizer_apply_replay_mode_0005a51c(OrganizerHandle *h);
extern void organizer_replay_buffer_add_car_0005a68c(OrganizerHandle *h, s32 entry, u32 a0, u32 a1,
                                                     u32 a2, u32 a3);
extern u32 organizer_set_replay_mode_0005ac9c(OrganizerHandle *h, s32 mode);
extern u32 organizer_replay_mode_0005aca4(OrganizerHandle *h);
extern u32 organizer_set_replay_slot_0005acb0(OrganizerHandle *h, s32 slot);
extern u32 organizer_replay_slot_0005acbc(OrganizerHandle *h);
extern u32 organizer_set_replay_camera_0005acc8(OrganizerHandle *h, s32 camera);
extern u32 organizer_replay_camera_0005acd4(OrganizerHandle *h);
extern void organizer_set_replay_view_0005ace0(OrganizerHandle *h, s32 view);
extern u32 organizer_replay_view_0005acec(OrganizerHandle *h);
extern u32 organizer_set_replay_phase_0005acf8(OrganizerHandle *h, s32 phase);
extern u32 organizer_replay_phase_0005ad04(OrganizerHandle *h);
extern void organizer_set_replay_fast_0005ad10(OrganizerHandle *h, s32 fast);
extern u32 organizer_replay_fast_0005ad1c(OrganizerHandle *h);
extern void organizer_set_replay_buffer_mode_0005ae14(OrganizerHandle *h, s32 mode);
extern u32 organizer_replay_buffer_mode_0005ae20(OrganizerHandle *h);
extern void organizer_set_replay_buffer_slot_0005ae2c(OrganizerHandle *h, s32 slot);
extern u32 organizer_replay_buffer_slot_0005ae38(OrganizerHandle *h);
extern void organizer_set_replay_buffer_camera_0005ae44(OrganizerHandle *h, s32 camera);
extern OrganizerReplayBuffer *organizer_get_replay_buffer_0008d5ec(OrganizerHandle *h);
extern void organizer_clear_replay_buffer_0005ae7c(OrganizerHandle *h);
extern u32 organizer_replay_buffer_ready_0005ae88(OrganizerHandle *h);
extern void organizer_set_replay_buffer_replay_0005ae94(OrganizerHandle *h, s32 replay);
extern u32 organizer_replay_buffer_replay_0005aea0(OrganizerHandle *h);
extern void organizer_set_replay_buffer_ghost_0005aeac(OrganizerHandle *h, s32 ghost);
extern u32 organizer_replay_buffer_ghost_0005aeb4(OrganizerHandle *h);
extern u32 organizer_set_replay_buffer_state_0005aec0(OrganizerHandle *h, s32 a, s32 b);
extern u32 organizer_replay_buffer_state_0005aecc(OrganizerHandle *h);
extern u8 organizer_check_ready_session_0005a8e8(OrganizerHandle *h);
extern void organizer_clear_course_gadget_0005ae30(OrganizerHandle *h);
extern void organizer_set_course_gadget_0005a9b8(OrganizerHandle *h, s32 a, s32 b);
extern u32 organizer_replay_info_id_0008e138(OrganizerHandle *h);
extern u32 organizer_replay_header_dump_0005a83c(OrganizerHandle *h);
extern OrganizerReplayBuffer *organizer_current_replay_buffer_0005ae68(OrganizerHandle *h);
extern void organizer_entry_race_0005b15c(OrganizerHandle *h, s32 entry);
extern void organizer_entry_race_request_0005b168(OrganizerHandle *h, s32 entry);
extern void organizer_extract_race_parameter_0005b570(OrganizerHandle *h, RaceState *state,
                                                      void *dst);
extern u32 organizer_get_back_race_parameter_0005b6ec(OrganizerHandle *h, s32 entry, void *dst,
                                                      u32 b);
extern void organizer_make_reservation_0005b5f4(OrganizerHandle *h, s32 a, const void *src, u32 b);
extern void organizer_writeback_out_of_session_0005b6ec(OrganizerHandle *h, s32 entry, u32 a, u32 b);
extern void organizer_get_entried_car_parameters_0005bdac(void);
extern u32 organizer_to_pit_stop_0005b908(OrganizerHandle *h, s32 entry, u32 a, u32 b);
extern void organizer_set_entry_country_0005a5ac(OrganizerHandle *h, s32 index, const char *country);
extern void organizer_clear_entry_country_0005a5b8(OrganizerHandle *h, s32 index);
extern u32 organizer_apply_replay_buffer_to_car_0005a68c(OrganizerHandle *h, s32 entry,
                                                         CarParameterHandle *car, u32 a3);
extern CarParameterHandle *organizer_get_entried_car_parameter_0005ac28(OrganizerHandle *h, s32 entry);
extern s32 organizer_camera_type_0005a8f4(OrganizerHandle *h);
extern s32 organizer_camera_subject_type_0005a900(OrganizerHandle *h);
extern s32 organizer_camera_subject_slot_0005a90c(OrganizerHandle *h);
extern void organizer_set_camera_type_0005a918(OrganizerHandle *h, s32 type);
extern void organizer_set_camera_subject_0005a924(OrganizerHandle *h, s32 a, s32 b);
extern void organizer_set_camera_parameter_0005a930(OrganizerHandle *h, s32 a, s32 b);
extern void organizer_set_camera_mount_0005a93c(OrganizerHandle *h, s32 a, s32 b, s32 c);
extern void organizer_set_camera_roll_0005a948(OrganizerHandle *h, s32 a);
extern s32 organizer_camera_roll_0005a954(OrganizerHandle *h);
extern void organizer_camera_set_position_0005a960(OrganizerHandle *h, s32 a, s32 b, s32 c);
extern void organizer_camera_set_quaternion_0005a96c(OrganizerHandle *h, s32 a, s32 b, s32 c);
extern void organizer_camera_subject_position_0005a978(OrganizerHandle *h, s32 a, s32 b);
extern void organizer_camera_subject_quaternion_0005a984(OrganizerHandle *h, s32 a, s32 b);
extern void organizer_set_camera_mode_0005b82c(OrganizerHandle *h, s32 mode, s32 sub);
extern void organizer_set_camera_mode_with_mount_0005b838(OrganizerHandle *h, s32 mode, s32 sub,
                                                          s32 mount);
extern s32 organizer_vehicle_trip_km_000bcd04(OrganizerHandle *h);
extern u8 organizer_vehicle_pit_state_000bcc7c(OrganizerHandle *h);
extern void organizer_start_vehicle_pit_work_000bcbb8(OrganizerHandle *h);
extern void organizer_end_vehicle_pit_work_000bcbd4(OrganizerHandle *h);
extern void organizer_vehicle_enter_pit_000bcc14(OrganizerHandle *h);
extern void organizer_vehicle_set_pit_flag_000bcc80(OrganizerHandle *h);
extern void organizer_vehicle_clear_pit_flag_000bcc8c(OrganizerHandle *h);
extern u32 organizer_vehicle_pit_flag_000bcc98(OrganizerHandle *h);
extern u32 organizer_vehicle_pit_flag_000bcca4(OrganizerHandle *h);
extern u32 organizer_vehicle_pit_flag_000bccb0(OrganizerHandle *h);
extern void organizer_vehicle_pit_set_000bccbc(OrganizerHandle *h, s32 value);
extern u32 organizer_vehicle_pit_000bccc8(OrganizerHandle *h);
extern void organizer_vehicle_set_trip_000bccd4(OrganizerHandle *h, s32 km);
extern u32 organizer_vehicle_trip_000bcce0(OrganizerHandle *h);
extern void organizer_set_driving_line_disp_0005c290(OrganizerHandle *h, s32 flag);
extern s32 organizer_driving_line_disp_0005c294(OrganizerHandle *h);
extern void organizer_set_crowd_debug_0005c2a0(OrganizerHandle *h, s32 flag);
extern s32 organizer_crowd_debug_0005c2ac(OrganizerHandle *h);
extern void organizer_set_driver_debug_0005c2b8(OrganizerHandle *h, s32 flag);
extern s32 organizer_driver_debug_0005c2c4(OrganizerHandle *h);
extern void organizer_set_no_disp_vehicle_0005c2d0(OrganizerHandle *h, s32 flag);
extern s32 organizer_no_disp_vehicle_0005c2dc(OrganizerHandle *h);
extern void organizer_set_no_input_limit_0005c2e8(OrganizerHandle *h, s32 frames);
extern s32 organizer_no_input_limit_0005c2f4(OrganizerHandle *h);
extern void organizer_set_application_end_session_0005c300(OrganizerHandle *h, s32 seconds);
extern s32 organizer_application_end_session_0005c30c(OrganizerHandle *h);
extern u32 organizer_synchronized_management_0005c318(OrganizerHandle *h, s32 a, s32 b);
extern void organizer_set_window_max_0005c324(OrganizerHandle *h, s32 value);
extern s32 organizer_window_max_0005c330(OrganizerHandle *h);
extern void organizer_set_driver_name_disp_0005c33c(OrganizerHandle *h, s32 index);
extern void organizer_driver_name_disp_0005c348(OrganizerHandle *h, s32 a);
extern void organizer_driver_name_disp_set_0005c354(OrganizerHandle *h, s32 a, s32 b);
extern u32 organizer_driver_name_disp_get_0005c360(OrganizerHandle *h);
extern u32 organizer_entry_max_at_current_race_0005a64c(OrganizerHandle *h, s32 entry);
extern s32 organizer_network_course_code_0005a658(OrganizerHandle *h);
extern u32 organizer_set_network_course_code_0005a664(OrganizerHandle *h, s32 course);
extern void organizer_entry_race_request_state_000d2c00(RaceState *state, s32 entry);
extern void organizer_clear_course_gadget_entry_000dcb78(RaceState *state, s32 entry);
extern void organizer_writeback_car_parameter_from_state_000d2888(RaceState *state, s32 a,
                                                                   s32 b, s32 c, s32 d);
extern s32 organizer_extract_race_parameter_from_state_000d2a50(RaceState *state, void *dst);
extern u32 organizer_get_back_race_parameter_state_000d2b6c(RaceState *state, void *dst);
extern u32 organizer_get_course_gadget_000dc984(RaceState *state, s32 entry, const float *position,
                                                const float *params, u32 a5, u32 a6);
extern u32 organizer_course_gadget_state_000dc78c(RaceState *state, s32 entry);
extern void organizer_set_course_gadget_state_000dc7c0(RaceState *state, s32 entry, s32 value);
extern void organizer_clear_course_gadget_state_000dc9f4(RaceState *state, s32 entry);
extern u32 organizer_course_gadget_flag_000dcb18(RaceState *state, s32 entry);
extern void organizer_set_course_gadget_flag_000dcb34(RaceState *state, s32 entry, s32 value);
extern void organizer_course_gadget_apply_000dc8f0(RaceState *state, s32 entry, s32 a, s32 b);
extern void organizer_set_course_gadget_000dcb0c(RaceState *state, s32 entry, s32 a);
extern s32 organizer_get_course_gadget_000dcb20(RaceState *state, s32 entry);
extern void organizer_driver_parameter_0005a68c(OrganizerHandle *h, s32 entry, s32 a, s32 b,
                                                s32 c, s32 d);
extern u32 organizer_ghost_replay_buffer_0005a3cc(OrganizerHandle *h);
extern void organizer_set_replay_buffer_0005aec0(OrganizerHandle *h);
extern void race_display_state_copy_0008ec28(RaceDisplayState *state, s32 a, s32 b);
extern RaceDisplayState *race_display_state_0008f768(RaceDisplayData *display);
extern u32 race_display_record_count_0008f4b0(RaceDisplayData *display);
extern RaceDisplayRecord *race_display_record_0008f6f8(RaceDisplayData *display, s32 index);
extern s32 race_display_window_0008f674(RaceDisplayData *display);
extern void race_display_set_window_0008f67c(RaceDisplayData *display, u32 window);
extern u32 race_display_query_0008f750(RaceDisplayData *display, s32 a, s32 b);
extern void race_display_set_query_0008f75c(RaceDisplayData *display, s32 a, s32 b, s32 c);
extern s32 race_display_report_index_0008ec08(RaceDisplayState *state, s32 a, s32 b);
extern void race_display_set_report_0008ec28(RaceDisplayState *state, s32 a, s32 b);
extern void race_display_report_0008ec3c(RaceDisplayState *state, s32 a, s32 b, s32 c);
extern void race_display_clear_report_0008ecf4(RaceDisplayState *state);
extern u32 race_display_report_count_0008ed00(RaceDisplayState *state);
extern void race_display_report_item_0008ed0c(RaceDisplayState *state, s32 a, s32 b, void *out);
extern void gt_hvalue_new_string_002598f0(GtHValue *out, GtHObject *obj);
extern void gt_hvalue_new_string_002598dc(GtHValue *out, const char *text);
extern void gt_hvalue_new_object_00259890(GtHValue *out, GtHObject *object);
extern void gt_hstring_new_002599d8(GtHValue *out, const char *text);
extern void gt_hstring_append_003815e0(GtHValue *cell, const GtHValue *text);
extern void gt_hstring_append_00381eb8(GtHValue *cell, const char *text, u32 tag);
extern void gt_hvalue_global_0001e1bc(GtHValue *out);
extern void gt_hvalue_global_0001e1f4(GtHValue *out);
extern void gt_hvalue_global_00025490(GtHValue *out);
extern void mblob_from_arg_002409b8(GtHValue *out, GT_PTR32(GtHObject) *argv);
extern void mreplay_info_from_arg_0003d8b4(GtHValue *out, GT_PTR32(GtHObject) *argv);
extern u32 mreplay_info_field_0003d77c(GtHObject *info);
extern void mrace_operator_apply_account_parameters_000436c4(RaceOperatorHandle *h, s32 a, s32 b);
extern u32 mrace_operator_load_ghost_replay_000436c4(RaceOperatorHandle *h, u32 mode, u32 flags);
extern void mrace_operator_make_reservation_000436c4(RaceOperatorHandle *h, const void *data,
                                                     u32 size);
extern void mrace_operator_set_params_000436c4(RaceOperatorHandle *h, RaceParameterHandle *param);
extern void mrace_operator_set_race_parameter_000436c4(RaceOperatorHandle *h, const void *p);
/* RaceParameter engine accessors (section: implementations in this directory). */
#define race_hash64 race_hash64_00325d9c
extern u64 race_hash64_00325d9c(const u8 *data, u32 len);
void race_parameter_penalty_defaults(u8 *block);
void race_parameter_penalty_reset(u8 *block);
void race_parameter_penalty_set_level(u8 *block, u32 kind, s32 value);
void race_parameter_penalty_set_time(u8 *block, u32 kind, s32 value);

u32 race_parameter_auto_start_with_session(const RaceParameterHandle *h);
void race_parameter_set_auto_start_with_session(RaceParameterHandle *h, u32 value);
u32 race_parameter_auto_end_session_with_finish(const RaceParameterHandle *h);
void race_parameter_set_auto_end_session_with_finish(RaceParameterHandle *h, u32 value);
u32 race_parameter_immediate_finish(const RaceParameterHandle *h);
void race_parameter_set_immediate_finish(RaceParameterHandle *h, u32 value);
u32 race_parameter_endless(const RaceParameterHandle *h);
void race_parameter_set_endless(RaceParameterHandle *h, u32 value);
u32 race_parameter_online_on(const RaceParameterHandle *h);
void race_parameter_set_online_on(RaceParameterHandle *h, u32 value);
u32 race_parameter_accumulation(const RaceParameterHandle *h);
void race_parameter_set_accumulation(RaceParameterHandle *h, u32 value);
u32 race_parameter_with_ghost(const RaceParameterHandle *h);
void race_parameter_set_with_ghost(RaceParameterHandle *h, u32 value);
u32 race_parameter_disable_collision(const RaceParameterHandle *h);
void race_parameter_set_disable_collision(RaceParameterHandle *h, u32 value);
u32 race_parameter_academy_event(const RaceParameterHandle *h);
void race_parameter_set_academy_event(RaceParameterHandle *h, u32 value);
s32 race_parameter_lucky_slot_id(const RaceParameterHandle *h);
void race_parameter_set_lucky_slot_id(RaceParameterHandle *h, u32 value);
s32 race_parameter_penalty_level(const RaceParameterHandle *h);
void race_parameter_set_penalty_level(RaceParameterHandle *h, u32 value);
s32 race_parameter_grid_sort_type(const RaceParameterHandle *h);
void race_parameter_set_grid_sort_type(RaceParameterHandle *h, u32 value);
s32 race_parameter_penalty_condition(const RaceParameterHandle *h);
void race_parameter_set_penalty_condition(RaceParameterHandle *h, u32 value);
s32 race_parameter_rolling_player_grid(const RaceParameterHandle *h);
void race_parameter_set_rolling_player_grid(RaceParameterHandle *h, u32 value);
u32 race_parameter_course_layout_no(const RaceParameterHandle *h);
void race_parameter_set_course_layout_no(RaceParameterHandle *h, u32 value);
void race_parameter_set_delay_start_second(RaceParameterHandle *h, u32 index, u32 value);
s32 race_parameter_delay_start_second(const RaceParameterHandle *h, u32 index);
void race_parameter_clear_delay_start_second(RaceParameterHandle *h);
void race_parameter_set_race_type(RaceParameterHandle *h, u32 value);
s32 race_parameter_race_type(const RaceParameterHandle *h);
void race_parameter_set_start_type(RaceParameterHandle *h, u32 value);
s32 race_parameter_start_type(const RaceParameterHandle *h);
void race_parameter_set_complete_type(RaceParameterHandle *h, u32 value);
s32 race_parameter_complete_type(const RaceParameterHandle *h);
void race_parameter_set_finish_type(RaceParameterHandle *h, u32 value);
s32 race_parameter_finish_type(const RaceParameterHandle *h);
void race_parameter_set_race_limit_laps(RaceParameterHandle *h, u32 value);
u32 race_parameter_race_limit_laps(const RaceParameterHandle *h);
void race_parameter_set_race_limit_minute(RaceParameterHandle *h, u32 value);
u32 race_parameter_race_limit_minute(const RaceParameterHandle *h);
void race_parameter_set_time_to_start(RaceParameterHandle *h, u32 value);
u32 race_parameter_time_to_start(const RaceParameterHandle *h);
void race_parameter_set_time_to_finish(RaceParameterHandle *h, u32 value);
u32 race_parameter_time_to_finish(const RaceParameterHandle *h);
void race_parameter_set_class_id(RaceParameterHandle *h, u32 value);
u32 race_parameter_class_id(const RaceParameterHandle *h);
void race_parameter_set_racers_max(RaceParameterHandle *h, u32 value);
void race_parameter_set_over_entry_max(RaceParameterHandle *h, u32 value);
u32 race_parameter_complete_laps(const RaceParameterHandle *h);
void race_parameter_set_complete_laps(RaceParameterHandle *h, u32 value);
void race_parameter_set_packet_timeouts(RaceParameterHandle *h, u32 interval, u32 latency, u32 lag);
void race_parameter_packet_timeouts(const RaceParameterHandle *h, u16 *interval, u16 *latency, u16 *lag);
void race_parameter_set_use_launch_data(RaceParameterHandle *h, u32 value);
u32 race_parameter_launch_speed(const RaceParameterHandle *h, u32 index);
void race_parameter_set_launch_speed(RaceParameterHandle *h, u32 index, u32 value);
void race_parameter_set_launch_position(RaceParameterHandle *h, u32 index, u32 value);
s32 race_parameter_launch_position(const RaceParameterHandle *h, u32 index);
void race_parameter_set_event_v(RaceParameterHandle *h, u32 index, u32 value);
s32 race_parameter_event_v(const RaceParameterHandle *h, u32 index);
u32 race_parameter_boost_param0(const RaceParameterHandle *h, u32 side);
void race_parameter_set_boost_param0(RaceParameterHandle *h, u32 side, u32 value);
u32 race_parameter_boost_param1(const RaceParameterHandle *h, u32 side);
void race_parameter_set_boost_param1(RaceParameterHandle *h, u32 side, u32 value);
u32 race_parameter_boost_param2(const RaceParameterHandle *h, u32 side);
void race_parameter_set_boost_param2(RaceParameterHandle *h, u32 side, u32 value);
void race_parameter_set_grid_list(RaceParameterHandle *h, const u16 *slots);
void race_parameter_clear_grid_list(RaceParameterHandle *h);
u32 race_parameter_racers_max(const RaceParameterHandle *h);
u32 race_parameter_over_entry_max(const RaceParameterHandle *h);
u32 race_parameter_pack_size(void);
u64 race_parameter_hash(const RaceParameterHandle *h);
u64 race_parameter_hash_online(const RaceParameterHandle *h);
void race_parameter_deep_copy(RaceParameterHandle *dst, const RaceParameterHandle *src);
u8 * race_parameter_pack(const RaceParameterHandle *h, u8 *out);

/* ------------------------------------------------------------------------------ */
/* Static layout assertions                                                        */
/* ------------------------------------------------------------------------------ */
_Static_assert(sizeof(RaceParameter) == 0x118, "RaceParameter size");
_Static_assert(offsetof(RaceOperatorSlot, account_point) == 0x18, "slot account point");
_Static_assert(sizeof(CalendarEvent) == 0x94, "CalendarEvent size");
_Static_assert(sizeof(CalendarData) == 0x14 + 100 * 0x94, "CalendarData size");
_Static_assert(sizeof(RaceOperatorMemoryAssign) == 0x1C, "memory assign block");
_Static_assert(sizeof(OrganizerEntry) == 0x50, "OrganizerEntry size");
_Static_assert(sizeof(RaceDisplayData) == 0x1C38, "RaceDisplayData size");
_Static_assert(sizeof(RaceDisplayState) == 0x26D0, "RaceDisplayState size");
_Static_assert(offsetof(RaceParameter, penalty_data) == 0x82, "race parameter penalty block");
_Static_assert(offsetof(CalendarData, events) == 0x14, "calendar events");

#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(sizeof(RaceParameterHandle) == 4, "RaceParameterHandle size");
_Static_assert(sizeof(MRaceParameter) == 0x18, "MRaceParameter script object");
_Static_assert(sizeof(MRaceOperator) == 0x18, "MRaceOperator script object");
_Static_assert(sizeof(RaceOperatorSlot) == 0x188, "RaceOperatorSlot size");
_Static_assert(sizeof(RaceOperatorData) == 0x138, "RaceOperatorData size");
_Static_assert(sizeof(RaceOperatorHandle) == 0x30, "RaceOperatorHandle size");
_Static_assert(sizeof(MCalendar) == 0x18, "MCalendar script object");
_Static_assert(sizeof(OrganizerEntryList) == 0x44, "OrganizerEntryList size");
_Static_assert(sizeof(OrganizerHandle) == 0x10, "OrganizerHandle size");
_Static_assert(sizeof(MOrganizer) == 0x1C, "MOrganizer script object");
_Static_assert(sizeof(RaceState) == 0x788, "RaceState size");
_Static_assert(sizeof(OrganizerData) == 0x4638, "OrganizerData size");
_Static_assert(offsetof(OrganizerData, race_state) == 0x5AC, "OrganizerData race_state");
_Static_assert(offsetof(OrganizerData, entry_list) == 0x5B4, "OrganizerData entry_list");
_Static_assert(offsetof(OrganizerData, race_display) == 0x600, "OrganizerData race_display");
_Static_assert(offsetof(OrganizerData, race_operator) == 0x3F50, "OrganizerData race_operator");
_Static_assert(offsetof(OrganizerData, entries) == 0x4120, "OrganizerData entries");
_Static_assert(offsetof(OrganizerData, course_gadget_45a4) == 0x45A4, "OrganizerData gadget");
_Static_assert(offsetof(OrganizerData, session_ptr_45d8) == 0x45D8, "OrganizerData session");
_Static_assert(offsetof(RaceOperatorSlot, personal_id_low) == 0x38, "slot personal id");
_Static_assert(offsetof(RaceOperatorSlot, car_parameter) == 0x50, "slot car parameter");
_Static_assert(offsetof(RaceOperatorSlot, other_slot_id) == 0x118, "slot other ids");
_Static_assert(offsetof(RaceOperatorSlot, saved_car_parameter) == 0x120, "slot saved car");
_Static_assert(offsetof(RaceOperatorData, memory_assign) == 0x90, "operator memory plan");
#endif

/* Virtual-call helpers for generated code: call an object vtable slot. */
typedef u32 code(uintptr_t, ...);
typedef u32 (*race_vfn0)(void);
typedef u32 (*race_vfn1)(uintptr_t);
typedef u32 (*race_vfn2)(uintptr_t, uintptr_t);
typedef u32 (*race_vfn3)(uintptr_t, uintptr_t, uintptr_t);
typedef u32 (*race_vfn4)(uintptr_t, uintptr_t, uintptr_t, uintptr_t);
typedef u32 (*race_vfn5)(uintptr_t, uintptr_t, uintptr_t, uintptr_t, uintptr_t);
typedef u32 (*race_vfn6)(uintptr_t, uintptr_t, uintptr_t, uintptr_t, uintptr_t, uintptr_t);

/* Auto-generated prototypes for race setup/rules rewrite files. */
void calendar_inc_date(CalendarData *data);
u32 mcalendar_date_to_day(GtHValue *out, s32 argc, GT_PTR32(GtHObject) *argv);
u32 mcalendar_day_to_game_day(GtHValue *out, s32 argc, GT_PTR32(GtHObject) *argv);
u32 mcalendar_day_to_week_day(GtHValue *out, s32 argc, GT_PTR32(GtHObject) *argv);
u32 mcalendar_game_day_to_day(GtHValue *out, s32 argc, GT_PTR32(GtHObject) *argv);
void mcalendar_get_event(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
u32 mcalendar_get_event_size(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
u32 mcalendar_get_game_day(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void mcalendar_inc_date(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void mcalendar_put_garage_event(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void mcalendar_put_run_course_event(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv, s32 unused5, s32 engine_arg6);
void mcalendar_put_run_license_event(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
u32 mcalendar_today(GtHValue *out, GtAdhocContext *ctx, s32 argc);
void morganizer_add_course_gadget(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void morganizer_apply_replay_buffer_to_car_as_ghost(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void morganizer_begin_external_replay_buffer(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
u32 morganizer_build_race_complete_sync(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
u32 morganizer_can_enter_course(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
u32 morganizer_can_start_replay_with_current_race(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void morganizer_check_accept_race_request(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
u32 morganizer_check_ready_session(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void morganizer_check_replay_buffer(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void morganizer_clear_course_gadget(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void morganizer_clear_event_callback(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void morganizer_clear_network_game_information(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
u32 morganizer_clear_personal_status(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void morganizer_complete_vehicle_pit_work(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void morganizer_copy_driver_parameter(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void morganizer_disable_rendering_race(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void morganizer_disable_sounding_race(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void morganizer_driver_name_disp(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void morganizer_drop_request(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void morganizer_dump_replay_header_info(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void morganizer_enable_rendering_race(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void morganizer_enable_single_online_race(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void morganizer_enable_sounding_race(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void morganizer_end_external_replay_buffer(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void morganizer_end_session(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void morganizer_enter_course(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void morganizer_entry_race(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void morganizer_entry_race_request(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void morganizer_exit_course(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void morganizer_extract_race_parameter_from_game_world(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void morganizer_fetch_race_display(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void morganizer_finalize(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void morganizer_finish_track_day(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void morganizer_get_account_id(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
u32 morganizer_get_back_race_parameter(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
u32 morganizer_get_camear_meter_disp_mode(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
u32 morganizer_get_camear_type(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
u32 morganizer_get_camera_subject_position(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
u32 morganizer_get_camera_subject_quaternion(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void morganizer_get_camera_target(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
u32 morganizer_get_car_best_order_list(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
u32 morganizer_get_car_order_list(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
u32 morganizer_get_course_length(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
u32 morganizer_get_crowd_debug_flag(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void morganizer_get_current_course_code(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
u32 morganizer_get_current_game_world(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
u32 morganizer_get_current_race_laps(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
u32 morganizer_get_current_race_parameter(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
u32 morganizer_get_display_best_lap_time(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
u32 morganizer_get_driver_debug_flag(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
u32 morganizer_get_driving_line_disp_flag(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void morganizer_get_driving_slot_id(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void morganizer_get_entried_car_parameter(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
u32 morganizer_get_entried_car_parameters(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void morganizer_get_entried_driver_parameter(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void morganizer_get_entry_control_type(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void morganizer_get_entry_country(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
u32 morganizer_get_entry_max_at_current_race(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void morganizer_get_entry_name(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void morganizer_get_entry_state(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void morganizer_get_fastest_lap_time(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void morganizer_get_gadget_id_from_name(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
u32 morganizer_get_game_condition(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void morganizer_get_ghost_slot_id(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
u32 morganizer_get_host_id(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
u32 morganizer_get_network_course_code(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
u32 morganizer_get_over_ride_mip_map_lv(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void morganizer_get_personal_status(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void morganizer_get_pilot_in_vehicle(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
u32 morganizer_get_prepared_replay_buffer(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
u32 morganizer_get_race_display_report(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
u32 morganizer_get_race_display_state(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void morganizer_get_race_display_target(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
u32 morganizer_get_race_sound(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void morganizer_get_remain_m_sec_to_start(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void morganizer_get_replay_buffer(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void morganizer_get_riding_driver_index(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void morganizer_get_riding_slot_id(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void morganizer_get_running_state(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
u32 morganizer_get_save_ghost_buffer(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
u32 morganizer_get_sector_count(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
u32 morganizer_get_slot_id_list_on_grid(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void morganizer_get_vehicle_trip_km(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
u32 morganizer_has_loading_car_done(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
u32 morganizer_has_valid_network_game_information(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
u32 morganizer_in_course(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
u32 morganizer_in_session(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void morganizer_initialize(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void morganizer_initialize_camera_mode(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
u32 morganizer_is_free_run(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void morganizer_is_getting_pilot_in_vehicle(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
u32 morganizer_is_host(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
u32 morganizer_is_loop_session_mode(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
u32 morganizer_is_online(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void morganizer_kill_all_ghosts(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void morganizer_leave_entry(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void morganizer_leave_race(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
u32 morganizer_load_car_sync(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
u32 morganizer_load_course_sync(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void morganizer_loading_course_speculation(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void morganizer_no_disp_back_mirror(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void morganizer_no_disp_vehicle_flag(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void morganizer_pause_available(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void morganizer_pause_handle_available(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void morganizer_pause_race(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void morganizer_prepare_replay_buffer(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void morganizer_race_display_window_num(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void morganizer_racers_num(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void morganizer_reload_course(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void morganizer_remove_course_gadget(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void morganizer_replace_next_grid_with_sort(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
u32 morganizer_request_loading_course(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void morganizer_reset_force_camera(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
u32 morganizer_restart_network_race(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void morganizer_ride_driver(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void morganizer_sec_to_finish_all_complete(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void morganizer_set_application_end_session_second(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void morganizer_set_application_time_limit_no_stop_at_pause(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void morganizer_set_back_race_parameter(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void morganizer_set_buffer_decrypt_manager(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void morganizer_set_camera(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void morganizer_set_camera_target(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void morganizer_set_camera_target_v(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void morganizer_set_camera_window_controller_port(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void morganizer_set_camera_with_mount(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void morganizer_set_car_camera_motion(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void morganizer_set_changeable_car_parameter_at_beginning_of_session(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void morganizer_set_changeable_car_parameter_at_pit_work(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void morganizer_set_changeable_driver_parameter_at_beginning_of_session(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void morganizer_set_crowd_debug_flag(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void morganizer_set_data_synchronize_at_start(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void morganizer_set_driver_debug_flag(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void morganizer_set_driving_line_disp_flag(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void morganizer_set_event_callback(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void morganizer_set_force_camera(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void morganizer_set_game_condition(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void morganizer_set_loop_session_mode(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void morganizer_set_matching_complete(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void morganizer_set_network_start_sync(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void morganizer_set_no_input_limit_second(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void morganizer_set_over_ride_mip_map_lv(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void morganizer_set_pit_mode(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void morganizer_set_race_display_target(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void morganizer_set_race_sound(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void morganizer_set_riding_driver_index(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void morganizer_set_scene_quality_in_race_no_crowd(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void morganizer_set_scene_quality_in_race_no_interior(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void morganizer_set_scene_quality_in_race_simple_smoke(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void morganizer_set_sound_context(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void morganizer_set_use_auto_in_car_replay(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void morganizer_set_world_camera_motion(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void morganizer_start_game_object_loop(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
u32 morganizer_start_race_request(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
u32 morganizer_start_replay_with_current_race(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void morganizer_start_session(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void morganizer_start_track_day(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void morganizer_start_vehicle_pit_work(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void *morganizer_stop_game_object_loop(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void *morganizer_sync_game_object_loop(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void morganizer_sync_reload_course(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
u32 morganizer_synchronized_management(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void morganizer_to_pit_stop(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void morganizer_wait_other_entries(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void morganizer_wait_regular_racers(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void morganizer_window_max(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void morganizer_writeback_car_parameter_out_of_session(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
u32 mrace_operator_allocate_resource(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void mrace_operator_apply_account_parameters(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
u32 mrace_operator_build_race(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
u32 mrace_operator_check_in(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
u32 mrace_operator_check_out(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void mrace_operator_check_valid_driver(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void mrace_operator_checked_in_car_num(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
u32 mrace_operator_clear(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
u32 mrace_operator_clear_personal_status(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void mrace_operator_clear_resource(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void mrace_operator_destroy_race(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void mrace_operator_disable_replay(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void mrace_operator_exist_spectator(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void mrace_operator_expand_memory(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
u32 mrace_operator_forward_series(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
u32 mrace_operator_gadget_condition(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
u32 mrace_operator_game_condition(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void mrace_operator_get_account_car_parameter(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void mrace_operator_get_account_driver_parameter(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void mrace_operator_get_account_fixed_car_parameter(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
u32 mrace_operator_get_account_fixed_car_parameter_list(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void mrace_operator_get_account_personal_id(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void mrace_operator_get_account_point(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void mrace_operator_get_account_slot_id(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
u32 mrace_operator_get_current_series_race_number(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
u32 mrace_operator_get_max_series_race(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
u32 mrace_operator_get_memory_assign_expand_memory(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
u32 mrace_operator_get_memory_assign_for_replay(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
u32 mrace_operator_get_memory_assign_many_players(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
u32 mrace_operator_get_memory_assign_standard(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
u32 mrace_operator_get_memory_assign_with_ghost(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
u32 mrace_operator_get_memory_assign_without_replay(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void mrace_operator_get_other_slot_driver_num(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void mrace_operator_get_series_course_code(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void mrace_operator_get_slot_car_parameter(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void mrace_operator_get_slot_driver_parameter(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void mrace_operator_get_slot_fixed_car_parameter(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void mrace_operator_get_target_car_parameter(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void mrace_operator_get_target_driver_parameter(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void mrace_operator_get_target_slot(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
u32 mrace_operator_is_online(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
u32 mrace_operator_is_theater(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
u32 mrace_operator_join_race(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void mrace_operator_load_ghost_replay(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void mrace_operator_make_reservation(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void mrace_operator_personal_id(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void mrace_operator_pop_series_course_code(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void mrace_operator_push_series_course_code(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void mrace_operator_race_build_parameter(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void mrace_operator_race_parameter(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void mrace_operator_representative_slot_id(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void mrace_operator_restore_account_car_parameter(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void mrace_operator_restore_slot_car_parameter(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void mrace_operator_return_to_paddock(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void mrace_operator_set_account_car_parameter(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void mrace_operator_set_account_driver_parameter(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void mrace_operator_set_account_personal_id(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void mrace_operator_set_account_point(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void mrace_operator_set_organizer(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void mrace_operator_set_other_slot_driver_parameter(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void mrace_operator_set_replay_mode(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void mrace_operator_set_slot_car_parameter(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void mrace_operator_set_slot_driver_parameter(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void mrace_operator_set_target_car_parameter(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void mrace_operator_set_target_driver_parameter(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void mrace_operator_store_account_driver_parameter(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void mrace_operator_window_max(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void mrace_operator_with_ghost(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void mrace_operator_writeback_account_parameters(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void mrace_parameter_academy_event(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void mrace_parameter_accumulation(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void mrace_parameter_auto_end_session_with_finish(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void mrace_parameter_auto_start_with_session(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void mrace_parameter_class_id(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void mrace_parameter_clear_delay_start_second(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void mrace_parameter_clear_grid_list(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void mrace_parameter_complete_laps(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void mrace_parameter_complete_type(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void mrace_parameter_course_layout_no(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void mrace_parameter_deep_copy(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void mrace_parameter_disable_collision(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void mrace_parameter_endless(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void mrace_parameter_entry_max(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void mrace_parameter_finish_type(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
u32 mrace_parameter_get_boost_params(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void mrace_parameter_get_delay_start_second(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void mrace_parameter_get_event_v(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void mrace_parameter_get_grid_num(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
u32 mrace_parameter_get_hash_code(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
u32 mrace_parameter_get_hash_code_for_online(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void mrace_parameter_get_launch_position(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void mrace_parameter_get_launch_speed(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void mrace_parameter_get_slot_id_on_grid(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void mrace_parameter_grid_sort_type(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void mrace_parameter_immediate_finish(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void mrace_parameter_lucky_slot_id(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void mrace_parameter_online_on(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void mrace_parameter_over_entry_max(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
u32 mrace_parameter_pack(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void mrace_parameter_packet_timeout_interval(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void mrace_parameter_packet_timeout_lag(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void mrace_parameter_packet_timeout_latency(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void mrace_parameter_penalty_condition(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void mrace_parameter_penalty_level(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void mrace_parameter_race_limit_laps(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void mrace_parameter_race_limit_minute(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void mrace_parameter_race_type(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void mrace_parameter_racers_max(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void mrace_parameter_rolling_player_grid(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void mrace_parameter_set_boost_params(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void mrace_parameter_set_default(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void mrace_parameter_set_delay_start_second(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void mrace_parameter_set_event_v(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void mrace_parameter_set_grid_list(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void mrace_parameter_set_launch_position(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void mrace_parameter_set_launch_speed(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void mrace_parameter_set_params_with_race_spec(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void mrace_parameter_set_penalty_parameter(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void mrace_parameter_set_penalty_time(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void mrace_parameter_start_type(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void mrace_parameter_time_to_finish(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void mrace_parameter_time_to_start(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void mrace_parameter_use_launch_data(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void mrace_parameter_with_ghost(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
u32 organizer_can_enter_course(OrganizerHandle *h);
void organizer_disable_rendering_race(OrganizerHandle *h);
void organizer_disable_sounding_race(OrganizerHandle *h);
void organizer_enable_rendering_race(OrganizerHandle *h);
void organizer_enable_sounding_race(OrganizerHandle *h);
void organizer_enter_course(OrganizerHandle *h);
CarDriverParameterHandle *organizer_get_entried_driver_parameter(OrganizerHandle *h, u32 tag, s32 index);
u8 *organizer_get_game_condition(OrganizerHandle *h);
u32 organizer_has_loading_car_done(OrganizerHandle *h);
u32 organizer_request_loading_course(OrganizerHandle *h);
void organizer_set_application_end_session_second(OrganizerHandle *h, u32 seconds);
void organizer_set_no_input_limit_second(OrganizerHandle *h, u32 seconds);
void organizer_set_window_max(OrganizerHandle *h, s32 value);
void organizer_start_game_object_loop(OrganizerHandle *h);
u32 organizer_window_max(OrganizerHandle *h);
u32 race_operator_build_race(RaceOperatorHandle *h);
u32 race_operator_check_valid_driver(RaceOperatorHandle *h, s32 slot, s32 driver);
s32 race_operator_checked_in_car_num(RaceOperatorHandle *h);
u32 race_operator_clear(RaceOperatorHandle *h);
u32 race_operator_exist_spectator(RaceOperatorHandle *h);
u32 race_operator_expand_memory(RaceOperatorHandle *h);
void *race_operator_gadget_condition(RaceOperatorHandle *h);
void *race_operator_game_condition(RaceOperatorHandle *h);
CarParameterHandle *race_operator_get_account_car_parameter(RaceOperatorHandle *h, s32 slot);
CarDriverParameterHandle *race_operator_get_account_driver_parameter(RaceOperatorHandle *h, s32 slot, s32 driver);
CarParameterHandle *race_operator_get_account_fixed_car_parameter(RaceOperatorHandle *h, s32 slot);
u64 race_operator_get_account_personal_id(RaceOperatorHandle *h, s32 slot);
u32 race_operator_get_account_point(RaceOperatorHandle *h, s32 slot);
u32 race_operator_get_current_series_race_number(RaceOperatorHandle *h);
u32 race_operator_get_max_series_race(RaceOperatorHandle *h);
RaceOperatorMemoryAssign *race_operator_get_memory_assign_expand_memory(RaceOperatorHandle *h);
RaceOperatorMemoryAssign *race_operator_get_memory_assign_for_replay(RaceOperatorHandle *h);
RaceOperatorMemoryAssign *race_operator_get_memory_assign_many_players(RaceOperatorHandle *h);
RaceOperatorMemoryAssign *race_operator_get_memory_assign_standard(RaceOperatorHandle *h);
RaceOperatorMemoryAssign *race_operator_get_memory_assign_with_ghost(RaceOperatorHandle *h);
RaceOperatorMemoryAssign *race_operator_get_memory_assign_without_replay(RaceOperatorHandle *h);
u64 race_operator_get_series_course_code(RaceOperatorHandle *h, s32 index);
s32 race_operator_get_target_slot(RaceOperatorHandle *h, s32 remaining);
u32 race_operator_is_online(RaceOperatorHandle *h);
u32 race_operator_is_theater(RaceOperatorHandle *h);
u64 race_operator_personal_id(RaceOperatorHandle *h);
void *race_operator_race_build_parameter(RaceOperatorHandle *h);
RaceParameterHandle *race_operator_race_parameter(RaceOperatorHandle *h);
u32 race_operator_representative_slot_id(RaceOperatorHandle *h);
void race_operator_set_account_personal_id(RaceOperatorHandle *h, s32 slot, u32 low, u32 high);
void race_operator_set_account_point(RaceOperatorHandle *h, s32 slot, u32 value);
void race_operator_set_expand_memory(RaceOperatorHandle *h, u32 value_word);
void race_operator_set_gadget_condition(RaceOperatorHandle *h, void *source);
void race_operator_set_game_condition(RaceOperatorHandle *h, void *source);
void race_operator_set_organizer(RaceOperatorHandle *h, OrganizerHandle *organizer);
void race_operator_set_personal_id(RaceOperatorHandle *h, u32 unused, u32 low, u32 high);
void race_operator_set_race_build_parameter(RaceOperatorHandle *h, const u32 *source);
void race_operator_set_race_parameter(RaceOperatorHandle *h, RaceParameterHandle *source);
void race_operator_set_replay_mode(RaceOperatorHandle *h, u32 mode_word);
void race_operator_set_window_max(RaceOperatorHandle *h, u32 value);
void race_operator_set_with_ghost(RaceOperatorHandle *h, u32 value_word);
u32 race_operator_window_max(RaceOperatorHandle *h);
u32 race_operator_with_ghost(RaceOperatorHandle *h);
u32 race_parameter_academy_event(const RaceParameterHandle *h);
u32 race_parameter_accumulation(const RaceParameterHandle *h);
u32 race_parameter_auto_end_session_with_finish(const RaceParameterHandle *h);
u32 race_parameter_auto_start_with_session(const RaceParameterHandle *h);
u32 race_parameter_boost_param0(const RaceParameterHandle *h, u32 side);
u32 race_parameter_boost_param1(const RaceParameterHandle *h, u32 side);
u32 race_parameter_boost_param2(const RaceParameterHandle *h, u32 side);
u32 race_parameter_class_id(const RaceParameterHandle *h);
void race_parameter_clear_delay_start_second(RaceParameterHandle *h);
void race_parameter_clear_grid_list(RaceParameterHandle *h);
u32 race_parameter_complete_laps(const RaceParameterHandle *h);
s32 race_parameter_complete_type(const RaceParameterHandle *h);
u32 race_parameter_course_layout_no(const RaceParameterHandle *h);
void race_parameter_deep_copy(RaceParameterHandle *dst, const RaceParameterHandle *src);
s32 race_parameter_delay_start_second(const RaceParameterHandle *h, u32 index);
u32 race_parameter_disable_collision(const RaceParameterHandle *h);
u32 race_parameter_endless(const RaceParameterHandle *h);
s32 race_parameter_event_v(const RaceParameterHandle *h, u32 index);
s32 race_parameter_finish_type(const RaceParameterHandle *h);
s32 race_parameter_grid_sort_type(const RaceParameterHandle *h);
u64 race_parameter_hash(const RaceParameterHandle *h);
u64 race_parameter_hash_online(const RaceParameterHandle *h);
u32 race_parameter_immediate_finish(const RaceParameterHandle *h);
s32 race_parameter_launch_position(const RaceParameterHandle *h, u32 index);
u32 race_parameter_launch_speed(const RaceParameterHandle *h, u32 index);
s32 race_parameter_lucky_slot_id(const RaceParameterHandle *h);
u32 race_parameter_online_on(const RaceParameterHandle *h);
u32 race_parameter_over_entry_max(const RaceParameterHandle *h);
u8 * race_parameter_pack(const RaceParameterHandle *h, u8 *out);
u32 race_parameter_pack_size(void);
void race_parameter_packet_timeouts(const RaceParameterHandle *h, u16 *interval, u16 *latency, u16 *lag);
s32 race_parameter_penalty_condition(const RaceParameterHandle *h);
void race_parameter_penalty_defaults(u8 *block);
s32 race_parameter_penalty_level(const RaceParameterHandle *h);
void race_parameter_penalty_reset(u8 *block);
void race_parameter_penalty_set_level(u8 *block, u32 kind, s32 value);
void race_parameter_penalty_set_time(u8 *block, u32 kind, s32 value);
u32 race_parameter_race_limit_laps(const RaceParameterHandle *h);
u32 race_parameter_race_limit_minute(const RaceParameterHandle *h);
s32 race_parameter_race_type(const RaceParameterHandle *h);
u32 race_parameter_racers_max(const RaceParameterHandle *h);
s32 race_parameter_rolling_player_grid(const RaceParameterHandle *h);
void race_parameter_set_academy_event(RaceParameterHandle *h, u32 value);
void race_parameter_set_accumulation(RaceParameterHandle *h, u32 value);
void race_parameter_set_auto_end_session_with_finish(RaceParameterHandle *h, u32 value);
void race_parameter_set_auto_start_with_session(RaceParameterHandle *h, u32 value);
void race_parameter_set_boost_param0(RaceParameterHandle *h, u32 side, u32 value);
void race_parameter_set_boost_param1(RaceParameterHandle *h, u32 side, u32 value);
void race_parameter_set_boost_param2(RaceParameterHandle *h, u32 side, u32 value);
void race_parameter_set_class_id(RaceParameterHandle *h, u32 value);
void race_parameter_set_complete_laps(RaceParameterHandle *h, u32 value);
void race_parameter_set_complete_type(RaceParameterHandle *h, u32 value);
void race_parameter_set_course_layout_no(RaceParameterHandle *h, u32 value);
void race_parameter_set_delay_start_second(RaceParameterHandle *h, u32 index, u32 value);
void race_parameter_set_disable_collision(RaceParameterHandle *h, u32 value);
void race_parameter_set_endless(RaceParameterHandle *h, u32 value);
void race_parameter_set_event_v(RaceParameterHandle *h, u32 index, u32 value);
void race_parameter_set_finish_type(RaceParameterHandle *h, u32 value);
void race_parameter_set_grid_list(RaceParameterHandle *h, const u16 *slots);
void race_parameter_set_grid_sort_type(RaceParameterHandle *h, u32 value);
void race_parameter_set_immediate_finish(RaceParameterHandle *h, u32 value);
void race_parameter_set_launch_position(RaceParameterHandle *h, u32 index, u32 value);
void race_parameter_set_launch_speed(RaceParameterHandle *h, u32 index, u32 value);
void race_parameter_set_lucky_slot_id(RaceParameterHandle *h, u32 value);
void race_parameter_set_online_on(RaceParameterHandle *h, u32 value);
void race_parameter_set_over_entry_max(RaceParameterHandle *h, u32 value);
void race_parameter_set_packet_timeouts(RaceParameterHandle *h, u32 interval, u32 latency, u32 lag);
void race_parameter_set_penalty_condition(RaceParameterHandle *h, u32 value);
void race_parameter_set_penalty_level(RaceParameterHandle *h, u32 value);
void race_parameter_set_race_limit_laps(RaceParameterHandle *h, u32 value);
void race_parameter_set_race_limit_minute(RaceParameterHandle *h, u32 value);
void race_parameter_set_race_type(RaceParameterHandle *h, u32 value);
void race_parameter_set_racers_max(RaceParameterHandle *h, u32 value);
void race_parameter_set_rolling_player_grid(RaceParameterHandle *h, u32 value);
void race_parameter_set_start_type(RaceParameterHandle *h, u32 value);
void race_parameter_set_time_to_finish(RaceParameterHandle *h, u32 value);
void race_parameter_set_time_to_start(RaceParameterHandle *h, u32 value);
void race_parameter_set_use_launch_data(RaceParameterHandle *h, u32 value);
void race_parameter_set_with_ghost(RaceParameterHandle *h, u32 value);
s32 race_parameter_start_type(const RaceParameterHandle *h);
u32 race_parameter_time_to_finish(const RaceParameterHandle *h);
u32 race_parameter_time_to_start(const RaceParameterHandle *h);
u32 race_parameter_with_ghost(const RaceParameterHandle *h);

extern u32 DAT_00483df8;
extern u32 DAT_00483fc0;
extern u32 DAT_00494e8c;
extern u32 DAT_00494e94;
extern u32 DAT_00494ea4;
extern u32 DAT_00494eb0;
extern u32 DAT_004dca00;
extern u32 DAT_004dea9c;
extern u32 DAT_004deaa4;
extern GtHValue DAT_004f2ed8;
extern u32 DAT_00570fd0;
extern GtHObject DAT_00570fdc;
extern u8 LAB_00015368[];
extern void race_display_report_release_00025348(void *ptr);
extern void race_display_state_release_00025350(void *ptr);
extern u8 LAB_0002cca0[];
extern u8 LAB_0002cd10[];
extern u8 PTR_s_ring__S_create_00494448_8_00496180[];
extern void fn_str_onpitout_0002d648(void);
extern const char s_HArray_00494ea8[];
extern const char s_HArray_004971f8[];
extern const char s_HArray_00498bf8[];
extern const char s_HObject_00494d34[];
extern const char s_HObject_00495b24[];
extern const char s_HObject_004962b4[];
extern const char s_HObject_00498b80[];
extern const char s_MBlob_00496304[];
extern const char s_MCalendar_00494d6c[];
extern const char s_MCarDriverParameter_00496194[];
extern const char s_MCarDriverParameter_0049632c[];
extern const char s_MCarParameter_00496184[];
extern const char s_MCarParameter_00496340[];
extern const char s_MGadgetCondition_004961d4[];
extern const char s_MGameCondition_004961c4[];
extern const char s_MGameCondition_0049631c[];
extern const char s_MOrganizer_00495b5c[];
extern const char s_MOrganizer_004962f8[];
extern const char s_MPDINetworkUserId_00497464[];
extern const char s_MRaceBuildParameter_004961e8[];
extern const char s_MRaceOperator_00495b4c[];
extern const char s_MRaceParameter_004961b4[];
extern const char s_MRaceParameter_0049630c[];
extern const char s_MRaceParameter_00498bbc[];
extern const char s_MRaceSpec_00498fdc[];
extern const char s_MReplayInfo_00496174[];
extern const char s_STStructure_004961a8[];
extern const char s_STStructure_004971d4[];
extern const char s_month_00494e9c[];


/* Generic recompiled-function declarations used only by tier: mechanical files. */
extern u32 fn_str_vector_m_insert_aux_0038603c(uintptr_t, uintptr_t, uintptr_t);
extern u32 fn_str_d_02d_03d_002ba090(uintptr_t, uintptr_t, uintptr_t);
extern u32 FUN_00013924(void);
extern u32 FUN_00013934(uintptr_t);
extern u32 FUN_0001399c(uintptr_t, uintptr_t, uintptr_t, uintptr_t);
extern u32 FUN_00013a0c(uintptr_t);
extern u32 FUN_00013a54(uintptr_t);
extern u32 FUN_00013dd0(uintptr_t, uintptr_t);
extern u32 FUN_00013fcc(uintptr_t, uintptr_t);
extern u32 FUN_00014210(uintptr_t, uintptr_t, uintptr_t, uintptr_t, uintptr_t, uintptr_t, uintptr_t, uintptr_t, uintptr_t, uintptr_t, uintptr_t, uintptr_t);
extern u32 FUN_00014264(uintptr_t, uintptr_t, uintptr_t, uintptr_t, uintptr_t, uintptr_t);
extern u32 FUN_0001e1bc(uintptr_t);
extern u32 FUN_0001e1f4(uintptr_t);
extern u32 FUN_00020774(uintptr_t);
extern u32 FUN_000208e4(uintptr_t, uintptr_t);
extern u32 FUN_00025314(uintptr_t);
extern u32 FUN_00025490(uintptr_t);
extern u32 FUN_000254d0(uintptr_t);
extern u32 FUN_000254d8(uintptr_t, uintptr_t);
extern u32 FUN_00025538(uintptr_t, uintptr_t);
extern u32 FUN_00025598(uintptr_t);
extern u32 FUN_00025604(uintptr_t);
extern u32 FUN_000257a8(uintptr_t, uintptr_t);
extern u32 FUN_00031bd8(uintptr_t, uintptr_t);
extern u32 FUN_00034d64(void);
extern u32 FUN_00034dc4(uintptr_t);
extern u32 FUN_00034e28(uintptr_t, uintptr_t);
extern u32 FUN_00034e68(uintptr_t);
extern u32 FUN_00034fbc(uintptr_t, uintptr_t);
extern u32 FUN_000362f4(uintptr_t);
extern u32 FUN_0003d77c(uintptr_t);
extern u32 FUN_0003d8b4(uintptr_t, uintptr_t);
extern u32 FUN_0003f404(uintptr_t);
extern u32 FUN_0003f5a8(uintptr_t, uintptr_t);
extern u32 FUN_00040530(uintptr_t, uintptr_t);
extern u32 FUN_00040634(uintptr_t);
extern u32 FUN_000407e8(uintptr_t, uintptr_t);
extern u32 FUN_00041694(uintptr_t, uintptr_t);
extern u32 FUN_00041798(uintptr_t);
extern u32 FUN_000418d0(uintptr_t, uintptr_t);
extern u32 FUN_0004242c(uintptr_t, uintptr_t);
extern u32 FUN_00042e50(uintptr_t);
extern u32 FUN_00043008(uintptr_t, uintptr_t);
extern u32 FUN_00044db8(uintptr_t, uintptr_t);
extern u32 FUN_000493d8(uintptr_t);
extern u32 FUN_00049660(uintptr_t, uintptr_t);
extern u32 FUN_0004b674(uintptr_t, uintptr_t);
extern u32 FUN_00050678(uintptr_t);
extern u32 FUN_000507c4(uintptr_t, uintptr_t);
extern u32 FUN_00053ee4(uintptr_t, uintptr_t, uintptr_t);
extern u32 FUN_00057b9c(uintptr_t, uintptr_t);
extern u32 FUN_00057bb0(uintptr_t, uintptr_t);
extern u32 FUN_00057bbc(uintptr_t);
extern u32 FUN_00057bc8(uintptr_t, uintptr_t, uintptr_t, uintptr_t);
extern u32 FUN_00057bd8(uintptr_t);
extern u32 FUN_00057be8(uintptr_t);
extern u32 FUN_00057bf0(uintptr_t, uintptr_t);
extern u32 FUN_00057c90(uintptr_t, uintptr_t);
extern u32 FUN_00057c9c(uintptr_t);
extern u32 FUN_00057ca8(uintptr_t, uintptr_t);
extern u32 FUN_00057cc0(uintptr_t);
extern u32 FUN_00057d24(uintptr_t);
extern u32 FUN_00057d30(uintptr_t);
extern u32 FUN_00057d3c(uintptr_t);
extern u32 FUN_00057da8(uintptr_t);
extern u32 FUN_00057e14(uintptr_t);
extern u32 FUN_00057e34(uintptr_t, uintptr_t);
extern u32 FUN_00057e70(uintptr_t, uintptr_t);
extern u32 FUN_00057e8c(uintptr_t);
extern u32 FUN_00057e98(uintptr_t, uintptr_t);
extern u32 FUN_00057ea4(uintptr_t);
extern u32 FUN_00057ebc(uintptr_t, uintptr_t);
extern u32 FUN_00057ec8(uintptr_t);
extern u32 FUN_00057ee0(uintptr_t, uintptr_t);
extern u32 FUN_00057f50(uintptr_t);
extern u32 FUN_00057fe0(uintptr_t);
extern u32 FUN_000580d4(uintptr_t);
extern u32 FUN_000580dc(uintptr_t);
extern u32 FUN_000580e8(uintptr_t, uintptr_t, uintptr_t);
extern u32 FUN_00058110(uintptr_t, uintptr_t);
extern u32 FUN_00058138(uintptr_t, uintptr_t);
extern u32 FUN_00058164(uintptr_t, uintptr_t);
extern u32 FUN_00058188(uintptr_t, uintptr_t);
extern u32 FUN_000581ac(uintptr_t, uintptr_t);
extern u32 FUN_000581d0(uintptr_t, uintptr_t, uintptr_t, uintptr_t);
extern u32 FUN_000581fc(uintptr_t, uintptr_t, uintptr_t);
extern u32 FUN_00058228(uintptr_t, uintptr_t, uintptr_t);
extern u32 FUN_00058250(uintptr_t, uintptr_t, uintptr_t, uintptr_t);
extern u32 FUN_00058290(uintptr_t, uintptr_t);
extern u32 FUN_000582b4(uintptr_t);
extern u32 FUN_000582c0(uintptr_t, uintptr_t);
extern u32 FUN_000582c8(uintptr_t);
extern u32 FUN_0005835c(uintptr_t);
extern u32 FUN_00058368(uintptr_t, uintptr_t);
extern u32 FUN_00058374(uintptr_t);
extern u32 FUN_00058398(uintptr_t);
extern u32 FUN_000583a4(uintptr_t);
extern u32 FUN_000583b0(uintptr_t);
extern u32 FUN_000583bc(uintptr_t);
extern u32 FUN_000583c8(uintptr_t);
extern u32 FUN_00058538(uintptr_t);
extern u32 FUN_00058848(uintptr_t, uintptr_t, uintptr_t, uintptr_t);
extern u32 FUN_0005888c(uintptr_t);
extern u32 FUN_000588a8(uintptr_t);
extern u32 FUN_00058978(uintptr_t, uintptr_t, uintptr_t);
extern u32 FUN_00058a48(uintptr_t, uintptr_t);
extern u32 FUN_00058b60(uintptr_t, uintptr_t);
extern u32 FUN_00058ba4(uintptr_t);
extern u32 FUN_00058bcc(uintptr_t, uintptr_t, uintptr_t, uintptr_t, uintptr_t, uintptr_t);
extern u32 FUN_00058cdc(uintptr_t, uintptr_t, uintptr_t, uintptr_t, uintptr_t);
extern u32 FUN_00059010(uintptr_t);
extern u32 FUN_0005907c(uintptr_t);
extern u32 FUN_00059110(uintptr_t, uintptr_t);
extern u32 FUN_00059210(uintptr_t);
extern u32 FUN_00059248(uintptr_t);
extern u32 FUN_0005929c(uintptr_t, uintptr_t, uintptr_t, uintptr_t);
extern u32 FUN_0005a144(uintptr_t, uintptr_t, uintptr_t);
extern u32 FUN_0005a164(uintptr_t, uintptr_t, uintptr_t);
extern u32 FUN_0005a18c(uintptr_t, uintptr_t);
extern u32 FUN_0005a1f0(uintptr_t, uintptr_t, uintptr_t);
extern u32 FUN_0005a22c(uintptr_t, uintptr_t);
extern u32 FUN_0005a414(uintptr_t);
extern u32 FUN_0005a41c(uintptr_t);
extern u32 FUN_0005a4b8(uintptr_t);
extern u32 FUN_0005a4c4(uintptr_t, uintptr_t);
extern u32 FUN_0005a4d0(uintptr_t, uintptr_t);
extern u32 FUN_0005a524(uintptr_t, uintptr_t);
extern u32 FUN_0005a54c(uintptr_t, uintptr_t);
extern u32 FUN_0005a570(uintptr_t, uintptr_t);
extern u32 FUN_0005a5a0(uintptr_t, uintptr_t);
extern u32 FUN_0005a5bc(uintptr_t, uintptr_t);
extern u32 FUN_0005a61c(uintptr_t, uintptr_t);
extern u32 FUN_0005a65c(uintptr_t, uintptr_t);
extern u32 FUN_0005a68c(uintptr_t, uintptr_t, uintptr_t, uintptr_t);
extern u32 FUN_0005a6d0(uintptr_t, uintptr_t);
extern u32 FUN_0005a6e0(uintptr_t, uintptr_t, uintptr_t);
extern u32 FUN_0005a6f8(uintptr_t, uintptr_t, uintptr_t, uintptr_t);
extern u32 FUN_0005a710(uintptr_t);
extern u32 FUN_0005a728(uintptr_t);
extern u32 FUN_0005a734(uintptr_t, uintptr_t);
extern u32 FUN_0005a740(uintptr_t, uintptr_t, uintptr_t);
extern u32 FUN_0005a758(uintptr_t, uintptr_t, uintptr_t);
extern u32 FUN_0005a764(uintptr_t);
extern u32 FUN_0005a778(uintptr_t);
extern u32 FUN_0005a788(uintptr_t);
extern u32 FUN_0005a794(uintptr_t);
extern u32 FUN_0005a7b8(uintptr_t);
extern u32 FUN_0005a7dc(uintptr_t);
extern u32 FUN_0005a81c(uintptr_t, uintptr_t);
extern u32 FUN_0005a83c(uintptr_t, uintptr_t, uintptr_t, uintptr_t);
extern u32 FUN_0005a848(uintptr_t);
extern u32 FUN_0005a878(uintptr_t);
extern u32 FUN_0005a8b8(uintptr_t);
extern u32 FUN_0005a8dc(uintptr_t);
extern u32 FUN_0005a91c(uintptr_t);
extern u32 FUN_0005a940(uintptr_t);
extern u32 FUN_0005a9b8(uintptr_t);
extern u32 FUN_0005a9d8(uintptr_t);
extern u32 FUN_0005a9ec(uintptr_t, uintptr_t);
extern u32 FUN_0005a9f8(uintptr_t, uintptr_t);
extern u32 FUN_0005aa28(uintptr_t, uintptr_t);
extern u32 FUN_0005aa48(uintptr_t, uintptr_t);
extern u32 FUN_0005aa5c(uintptr_t);
extern u32 FUN_0005abb0(uintptr_t);
extern u32 FUN_0005abd0(uintptr_t);
extern u32 FUN_0005abdc(uintptr_t);
extern u32 FUN_0005abfc(uintptr_t);
extern u32 FUN_0005ac1c(uintptr_t);
extern u32 FUN_0005ac28(uintptr_t, uintptr_t);
extern u32 FUN_0005ac80(uintptr_t, uintptr_t, uintptr_t);
extern u32 FUN_0005ac8c(uintptr_t, uintptr_t, uintptr_t);
extern u32 FUN_0005ac98(uintptr_t, uintptr_t);
extern u32 FUN_0005acf4(uintptr_t, uintptr_t, uintptr_t);
extern u32 FUN_0005ad58(uintptr_t, uintptr_t, uintptr_t, uintptr_t);
extern u32 FUN_0005adec(uintptr_t);
extern u32 FUN_0005adf8(uintptr_t);
extern u32 FUN_0005ae04(uintptr_t);
extern u32 FUN_0005ae1c(uintptr_t, uintptr_t);
extern u32 FUN_0005ae4c(uintptr_t);
extern u32 FUN_0005ae58(uintptr_t);
extern u32 FUN_0005ae70(uintptr_t);
extern u32 FUN_0005ae7c(uintptr_t, uintptr_t);
extern u32 FUN_0005aec0(uintptr_t, uintptr_t, uintptr_t);
extern u32 FUN_0005aee0(uintptr_t);
extern u32 FUN_0005aeec(uintptr_t);
extern u32 FUN_0005af0c(uintptr_t);
extern u32 FUN_0005af18(uintptr_t);
extern u32 FUN_0005af24(uintptr_t);
extern u32 FUN_0005af44(uintptr_t);
extern u32 FUN_0005af50(uintptr_t);
extern u32 FUN_0005af5c(uintptr_t);
extern u32 FUN_0005af78(uintptr_t, uintptr_t);
extern u32 FUN_0005b004(uintptr_t, uintptr_t);
extern u32 FUN_0005b028(uintptr_t, uintptr_t);
extern u32 FUN_0005b048(uintptr_t, uintptr_t);
extern u32 FUN_0005b444(uintptr_t);
extern u32 FUN_0005b460(uintptr_t);
extern u32 FUN_0005b46c(uintptr_t);
extern u32 FUN_0005b66c(uintptr_t, uintptr_t);
extern u32 FUN_0005b6ec(uintptr_t, uintptr_t, uintptr_t, uintptr_t);
extern u32 FUN_0005b80c(uintptr_t, uintptr_t);
extern u32 FUN_0005b82c(uintptr_t, uintptr_t, uintptr_t);
extern u32 FUN_0005b838(uintptr_t, uintptr_t, uintptr_t, uintptr_t);
extern u32 FUN_0005b844(uintptr_t, uintptr_t, uintptr_t);
extern u32 FUN_0005bc2c(uintptr_t, uintptr_t);
extern u32 FUN_0005bc4c(uintptr_t);
extern u32 FUN_0005bca4(uintptr_t);
extern u32 FUN_0005bd54(uintptr_t);
extern u32 FUN_0005be4c(uintptr_t, uintptr_t);
extern u32 FUN_0005bf1c(uintptr_t, uintptr_t, uintptr_t);
extern u32 FUN_0005c058(uintptr_t);
extern u32 FUN_0005c06c(uintptr_t);
extern u32 FUN_0005c500(uintptr_t, uintptr_t, uintptr_t, uintptr_t);
extern u32 FUN_0005cad0(uintptr_t, uintptr_t, uintptr_t);
extern u32 FUN_0005cad8(uintptr_t, uintptr_t, uintptr_t);
extern u32 FUN_0005cfd8(uintptr_t, uintptr_t, uintptr_t);
extern u32 FUN_0005cff8(uintptr_t, uintptr_t, uintptr_t, uintptr_t);
extern u32 FUN_0005dc2c(uintptr_t, uintptr_t, uintptr_t);
extern u32 FUN_0005e2b8(uintptr_t);
extern u32 FUN_0005ea90(uintptr_t);
extern u32 FUN_0005ebf8(uintptr_t);
extern u32 FUN_0005f094(uintptr_t);
extern u32 FUN_0005f340(uintptr_t);
extern u32 FUN_00060ac8(uintptr_t, uintptr_t, uintptr_t);
extern u32 FUN_0008d4a0(uintptr_t);
extern u32 FUN_0008d574(uintptr_t);
extern u32 FUN_0008d5e0(uintptr_t);
extern u32 FUN_0008d5f0(uintptr_t);
extern u32 FUN_0008d600(uintptr_t);
extern u32 FUN_0008d608(uintptr_t);
extern u32 FUN_0008d644(uintptr_t);
extern u32 FUN_0008e0a0(uintptr_t);
extern u32 FUN_0008e138(uintptr_t);
extern u32 FUN_0008ec28(uintptr_t, uintptr_t, uintptr_t);
extern u32 FUN_0008f674(uintptr_t);
extern u32 FUN_0008f67c(uintptr_t, uintptr_t);
extern u32 FUN_0008f684(uintptr_t, uintptr_t);
extern u32 FUN_0008f68c(uintptr_t, uintptr_t, uintptr_t);
extern u32 FUN_0008f6d4(uintptr_t);
extern u32 FUN_0008f6f8(uintptr_t, uintptr_t);
extern u32 FUN_0008f768(uintptr_t);
extern u32 FUN_000a3548(uintptr_t);
extern u32 FUN_000a39ac(uintptr_t, uintptr_t);
extern u32 FUN_000d07ec(void);
extern u32 FUN_000d07f4(uintptr_t);
extern u32 FUN_000d0810(uintptr_t);
extern u32 FUN_000d0824(uintptr_t, uintptr_t);
extern u32 FUN_000d0cc4(uintptr_t, uintptr_t);
extern u32 FUN_000d0d48(uintptr_t, uintptr_t);
extern u32 FUN_000d0e3c(uintptr_t, uintptr_t, uintptr_t);
extern u32 FUN_000d0e4c(uintptr_t, uintptr_t);
extern u32 FUN_000d0e68(uintptr_t, uintptr_t, uintptr_t);
extern u32 FUN_000d0ec8(uintptr_t, uintptr_t);
extern u32 FUN_000d0ee4(uintptr_t, uintptr_t, uintptr_t);
extern u32 FUN_000d0f2c(uintptr_t, uintptr_t);
extern u32 FUN_000d0f48(uintptr_t, uintptr_t, uintptr_t);
extern u32 FUN_000d0fd8(uintptr_t, uintptr_t, uintptr_t);
extern u32 FUN_000d0fe4(uintptr_t, uintptr_t, uintptr_t);
extern u32 FUN_000d1108(uintptr_t, uintptr_t);
extern u32 FUN_000d11bc(uintptr_t, uintptr_t);
extern u32 FUN_000d19a0(uintptr_t, uintptr_t, uintptr_t);
extern u32 FUN_000d1a04(uintptr_t, uintptr_t);
extern u32 FUN_000d1a14(uintptr_t, uintptr_t);
extern u32 FUN_000d1a24(uintptr_t, uintptr_t);
extern u32 FUN_000d1a70(uintptr_t, uintptr_t);
extern u32 FUN_000d1a8c(uintptr_t, uintptr_t);
extern u32 FUN_000d1aa8(uintptr_t, uintptr_t);
extern u32 FUN_000d1ab8(uintptr_t, uintptr_t);
extern u32 FUN_000d1cf0(uintptr_t);
extern u32 FUN_000d1d98(uintptr_t);
extern u32 FUN_000d1da8(uintptr_t);
extern u32 FUN_000d1df8(uintptr_t);
extern u32 FUN_000d1ed0(uintptr_t, uintptr_t, uintptr_t, uintptr_t, uintptr_t);
extern u32 FUN_000d2294(uintptr_t, uintptr_t);
extern u32 FUN_000d236c(uintptr_t, uintptr_t);
extern u32 FUN_000d23d4(uintptr_t);
extern u32 FUN_000d25dc(uintptr_t);
extern u32 FUN_000d2928(uintptr_t, uintptr_t, uintptr_t);
extern u32 FUN_000d2958(uintptr_t, uintptr_t);
extern u32 FUN_000d298c(uintptr_t);
extern u32 FUN_000d299c(uintptr_t);
extern u32 FUN_000d2c00(uintptr_t, uintptr_t);
extern u32 FUN_000d2d58(uintptr_t, uintptr_t);
extern u32 FUN_000d36ec(uintptr_t, uintptr_t);
extern u32 FUN_000d3794(uintptr_t, uintptr_t);
extern u32 FUN_000d5ef8(uintptr_t);
extern u32 FUN_000d5f2c(uintptr_t, uintptr_t);
extern u32 FUN_000d6460(uintptr_t);
extern u32 FUN_000d6880(uintptr_t);
extern u32 FUN_000d69e0(uintptr_t, uintptr_t);
extern u32 FUN_000d6d9c(uintptr_t, uintptr_t);
extern u32 FUN_000d6f90(uintptr_t, uintptr_t);
extern u32 FUN_000d8858(uintptr_t, uintptr_t);
extern u32 FUN_000d8d28(uintptr_t, uintptr_t);
extern u32 FUN_000da9cc(uintptr_t);
extern u32 FUN_000db13c(uintptr_t, uintptr_t);
extern u32 FUN_000db324(uintptr_t, uintptr_t, uintptr_t);
extern u32 FUN_000dc984(uintptr_t, uintptr_t, uintptr_t, uintptr_t, uintptr_t, uintptr_t);
extern u32 FUN_000dcb78(uintptr_t, uintptr_t);
extern u32 FUN_000dcc50(uintptr_t);
extern u32 FUN_00113918(uintptr_t, uintptr_t);
extern u32 FUN_00113958(uintptr_t, uintptr_t);
extern u32 FUN_00113960(uintptr_t, uintptr_t);
extern u32 FUN_00113970(uintptr_t, uintptr_t);
extern u32 FUN_00113a98(uintptr_t);
extern u32 FUN_00113ac0(uintptr_t, uintptr_t);
extern u32 FUN_00113acc(uintptr_t, uintptr_t);
extern u32 FUN_00113e90(uintptr_t);
extern u32 FUN_00113f78(uintptr_t, uintptr_t, uintptr_t);
extern u32 FUN_00113fac(uintptr_t, uintptr_t, uintptr_t);
extern u32 FUN_0012c0b0(uintptr_t);
extern u32 FUN_0012c0c0(uintptr_t);
extern u32 FUN_0012d014(uintptr_t);
extern u32 FUN_0012d6d0(uintptr_t);
extern u32 FUN_0012d6f4(uintptr_t);
extern u32 FUN_0012d70c(uintptr_t);
extern u32 FUN_0012d718(uintptr_t);
extern u32 FUN_0012d784(uintptr_t);
extern u32 FUN_0012d790(uintptr_t);
extern u32 FUN_0012d820(uintptr_t);
extern u32 FUN_0012d82c(uintptr_t);
extern u32 FUN_0012d838(uintptr_t);
extern u32 FUN_0012d844(uintptr_t);
extern u32 FUN_0012d850(uintptr_t);
extern u32 FUN_0012d85c(uintptr_t);
extern u32 FUN_0012d970(uintptr_t);
extern u32 FUN_0012dadc(uintptr_t, uintptr_t);
extern u32 FUN_0012dafc(uintptr_t, uintptr_t);
extern u32 FUN_0021e050(uintptr_t, uintptr_t);
extern u32 FUN_002291b8(uintptr_t);
extern u32 FUN_00229a98(uintptr_t);
extern u32 FUN_002409b8(uintptr_t, uintptr_t);
extern u32 FUN_00240d9c(uintptr_t, uintptr_t, uintptr_t, uintptr_t);
extern u32 FUN_0024eab8(uintptr_t, uintptr_t, uintptr_t, uintptr_t, uintptr_t, uintptr_t);
extern u32 FUN_002579ec(uintptr_t);
extern u32 FUN_00257ad8(uintptr_t, uintptr_t);
extern u32 FUN_00257b7c(uintptr_t, uintptr_t);
extern u32 FUN_00259ee8(uintptr_t);
extern u32 FUN_0025ba8c(uintptr_t, uintptr_t);
extern u32 FUN_00267f34(void);
extern u32 FUN_002692d4(uintptr_t, uintptr_t);
extern u32 FUN_00272aa0(uintptr_t);
extern u32 FUN_00272f20(uintptr_t, uintptr_t);
extern u32 FUN_0027d3f4(uintptr_t);
extern u32 FUN_00281b1c(uintptr_t, uintptr_t);
extern u32 FUN_00283eec(uintptr_t, uintptr_t);
extern u32 FUN_00293a6c(uintptr_t, uintptr_t);
extern u32 FUN_00294674(uintptr_t, uintptr_t);
extern u32 FUN_00294a70(uintptr_t);
extern u32 FUN_00294c1c(uintptr_t, uintptr_t);
extern u32 FUN_003049d4(uintptr_t);
extern u32 FUN_003049ec(uintptr_t);
extern u32 FUN_00304ac0(uintptr_t);
extern u32 FUN_00304ae0(uintptr_t);
extern u32 FUN_0030580c(uintptr_t);
extern u32 FUN_003172f4(uintptr_t, uintptr_t, uintptr_t);
extern u32 FUN_0031c968(uintptr_t, uintptr_t);
extern u32 FUN_0031ca54(uintptr_t, uintptr_t, uintptr_t);
extern u32 FUN_003274d8(uintptr_t, uintptr_t);
extern u32 FUN_003275e0(uintptr_t);
extern u32 FUN_00331254(uintptr_t, uintptr_t, uintptr_t);
extern u32 FUN_00332018(uintptr_t, uintptr_t, uintptr_t);
extern u32 FUN_0035c804(uintptr_t, uintptr_t);
extern u32 FUN_0035e344(uintptr_t);
extern u32 FUN_00375a88(uintptr_t, uintptr_t, uintptr_t);
extern u32 FUN_0038142c(uintptr_t, uintptr_t);
extern u32 FUN_003815e0(uintptr_t, uintptr_t);
extern u32 FUN_00381eb8(uintptr_t, uintptr_t, uintptr_t);
extern u32 thunk_FUN_00257a78(uintptr_t, uintptr_t);
extern u32 thunk_FUN_00257ab8(uintptr_t, uintptr_t);
extern u32 thunk_FUN_00305314(void);

#endif /* GT_RACE_H */
