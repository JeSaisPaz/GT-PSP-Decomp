/*
 * Gran Turismo PSP (EU UCES01245 v2.00) - garage/car-parameter readable rewrite.
 * Addresses are ELF virtual addresses (runtime = ELF + 0x08804000).
 * Adapted in part from amt911/gran-turismo-decomp, MIT by permission (see THIRD_PARTY.md)
 */
#ifndef GT_GARAGE_H
#define GT_GARAGE_H

#include "../include/gt_types.h"
#include "../include/types/car_collection.h"
#include "../include/types/driver_parameter.h"

#define GT_GARAGE_STATIC_ASSERT(name, cond) \
    typedef char gt_garage_assert_##name[(cond) ? 1 : -1]

typedef struct GtHObject GtHObject;
typedef struct GtHValue GtHValue;

/*
 * HObject vtable slots used by the garage natives (guest 32-bit byte offsets in
 * comments; declarations are in slot order so the layout works on both targets).
 */
typedef void (*GtFn_GtHObjectVtbl_slot_00)(void);
typedef void (*GtFn_GtHObjectVtbl_to_string)(GtHValue *, GtHObject *);
typedef void (*GtFn_GtHObjectVtbl_slot_10)(void);
typedef s32 (*GtFn_GtHObjectVtbl_to_bool)(GtHObject *);
typedef void (*GtFn_GtHObjectVtbl_slot_34)(void);
typedef s32 (*GtFn_GtHObjectVtbl_to_int)(GtHObject *);
typedef void (*GtFn_GtHObjectVtbl_slot_40)(void);
typedef u32 (*GtFn_GtHObjectVtbl_slot_4c)(GtHObject *);
typedef u64 (*GtFn_GtHObjectVtbl_to_long)(GtHObject *);
typedef float (*GtFn_GtHObjectVtbl_to_float)(GtHObject *);
typedef void (*GtFn_GtHObjectVtbl_slot_58)(void);
typedef s32 (*GtFn_GtHObjectVtbl_array_has)(GtHObject *, void *);
typedef void (*GtFn_GtHObjectVtbl_array_get)(GtHValue *, GtHObject *, void *);
typedef void (*GtFn_GtHObjectVtbl_array_set)(GtHObject *, void *, GtHValue *);
typedef void (*GtFn_GtHObjectVtbl_slot_a4)(void);
typedef u32 (*GtFn_GtHObjectVtbl_binary_size)(GtHObject *);
typedef const void *(*GtFn_GtHObjectVtbl_binary_data)(GtHObject *, u32);
typedef void (*GtFn_GtHObjectVtbl_slot_e0)(void);
typedef void (*GtFn_GtHObjectVtbl_method_108)(GtHObject *, void *);
typedef struct GtHObjectVtbl {
    GT_FNPTR32(GtFn_GtHObjectVtbl_slot_00) slot_00[3];                          /* 0x00..0x08 */
    GT_FNPTR32(GtFn_GtHObjectVtbl_to_string) to_string; /* 0x0c */
    GT_FNPTR32(GtFn_GtHObjectVtbl_slot_10) slot_10[8];                          /* 0x10..0x2c */
    GT_FNPTR32(GtFn_GtHObjectVtbl_to_bool) to_bool;                  /* 0x30 */
    GT_FNPTR32(GtFn_GtHObjectVtbl_slot_34) slot_34[2];                          /* 0x34..0x38 */
    GT_FNPTR32(GtFn_GtHObjectVtbl_to_int) to_int;                  /* 0x3c */
    GT_FNPTR32(GtFn_GtHObjectVtbl_slot_40) slot_40[3];                         /* 0x40..0x48 */
    GT_FNPTR32(GtFn_GtHObjectVtbl_slot_4c) slot_4c;                 /* 0x4c */
    GT_FNPTR32(GtFn_GtHObjectVtbl_to_long) to_long;                  /* 0x50 */
    GT_FNPTR32(GtFn_GtHObjectVtbl_to_float) to_float;                /* 0x54 */
    GT_FNPTR32(GtFn_GtHObjectVtbl_slot_58) slot_58[16];                         /* 0x58..0x94 */
    GT_FNPTR32(GtFn_GtHObjectVtbl_array_has) array_has;                  /* 0x98 */
    GT_FNPTR32(GtFn_GtHObjectVtbl_array_get) array_get;   /* 0x9c */
    GT_FNPTR32(GtFn_GtHObjectVtbl_array_set) array_set; /* 0xa0 */
    GT_FNPTR32(GtFn_GtHObjectVtbl_slot_a4) slot_a4[13];                         /* 0xa4..0xd4 */
    GT_FNPTR32(GtFn_GtHObjectVtbl_binary_size) binary_size;              /* 0xd8 */
    GT_FNPTR32(GtFn_GtHObjectVtbl_binary_data) binary_data; /* 0xdc */
    GT_FNPTR32(GtFn_GtHObjectVtbl_slot_e0) slot_e0[10];                        /* 0xe0..0x104 */
    GT_FNPTR32(GtFn_GtHObjectVtbl_method_108) method_108;   /* 0x108 */
} GtHObjectVtbl;

struct GtHObject {
    GT_PTR32(const GtHObjectVtbl) vtbl;
};

/* An Adhoc value slot (one HObject pointer in 32-bit guest memory). */
struct GtHValue {
    GT_PTR32(GtHObject) object;
};

/* Native context; its first word is the script object (self). */
typedef struct GtAdhocContext {
    GT_PTR32(GtHObject) self;
} GtAdhocContext;

/* Script wrapper: its engine pointer lives at +0x14 (0x17068 / 0x493d8 / 0x50678). */
typedef struct GtScriptObject {
    GT_PTR32(const void) vtbl; /* +0x00 */
    u32 unk_04;
    u32 unk_08;
    u32 unk_0c;
    u32 unk_10;
    GT_PTR32(void) engine;       /* +0x14 */
    GT_PTR32(const void) holder; /* +0x18 */
} GtScriptObject;

#define GT_RETURN_INT(out, value) do { \
    GtHValue gt_tmp_; \
    gt_hvalue_new_int(&gt_tmp_, (s32)(value)); \
    gt_hvalue_assign((out), GT_LOAD_P(GtHObject, gt_tmp_.object)); \
    gt_hvalue_release(&gt_tmp_); \
} while (0)
#define GT_RETURN_BOOL(out, value) do { \
    GtHValue gt_tmp_; \
    gt_hvalue_new_bool(&gt_tmp_, (u8)((value) ? 1 : 0)); \
    gt_hvalue_assign((out), GT_LOAD_P(GtHObject, gt_tmp_.object)); \
    gt_hvalue_release(&gt_tmp_); \
} while (0)
#define GT_RETURN_FLOAT(out, value) do { \
    GtHValue gt_tmp_; \
    gt_hvalue_new_float(&gt_tmp_, (float)(value)); \
    gt_hvalue_assign((out), GT_LOAD_P(GtHObject, gt_tmp_.object)); \
    gt_hvalue_release(&gt_tmp_); \
} while (0)

/* Read the guest's $5 (argument register a1) after a call whose callee left it
 * with a meaningful residual value the original code forwards as an unused argument. */
static __inline__ __attribute__((unused)) u32 gt_capture_arg1(void)
{
#if defined(__mips__)
    u32 v;
    __asm__ volatile("move %0, $5" : "=r"(v));
    return v;
#else
    return 0;
#endif
}

/* ------------------------------------------------------------------------------ */
/* Guest VM helpers and imported data                                            */
/* ------------------------------------------------------------------------------ */

#define gt_hvalue_undef         FUN_00272aa0
#define gt_hvalue_init          FUN_00257ab8
#define gt_hvalue_assign        FUN_00257ad8
#define gt_hvalue_release       FUN_002579ec
#define gt_hvalue_retain        FUN_00257a28
#define gt_hvalue_throw         FUN_00257b7c
#define gt_hvalue_new_int       FUN_00281b1c
#define gt_hvalue_new_bool      FUN_00293a6c
#define gt_hvalue_new_float     FUN_00283eec
#define gt_hobject_is_instance  FUN_00272f20
#define gt_hobject_to_array     FUN_00294674
#define gt_harray_new           FUN_00294a70
#define gt_harray_new_sized     FUN_00294c1c
#define gt_harray_insert        FUN_00048d28
#define gt_harray_vector_insert FUN_0038603c
#define gt_harray_vector_fill   FUN_00381f30
#define gt_harray_copy_elem     FUN_00257a78
#define gt_hvalue_from_string   FUN_002692d4
#define gt_hstring_new          FUN_00381eb8
#define gt_guest_alloc          FUN_0035e344
#define gt_guest_new_array      FUN_003273ec
#define gt_guest_free           FUN_00360654
#define gt_guest_delete         FUN_00331254
#define gt_guest_memset         FUN_00332018
#define gt_guest_memcpy         FUN_00375a88
#define gt_guest_strncpy        FUN_00378830
#define gt_guest_memcmp         FUN_00332170

void gt_hvalue_undef(GtHValue *out);
u32 gt_hvalue_init(GtHValue *slot, const GtHValue *src);
void gt_hvalue_assign(GtHValue *dst, GtHObject *src);
u32 gt_hvalue_release(GtHValue *slot);
void gt_hvalue_retain(GtHObject *obj);
void gt_hvalue_throw(const char *message);
void gt_hvalue_new_int(GtHValue *out, s32 value);
void gt_hvalue_new_bool(GtHValue *out, u8 value);
void gt_hvalue_from_string(GtHValue *out, const GtHValue *str);
void gt_hvalue_new_float(GtHValue *out, float value);
s32 gt_hobject_is_instance(GtHObject *obj, void *type);
void *gt_guest_alloc(u32 size);
void *gt_guest_new_array(u32 size);
void gt_guest_free(void *p);
void gt_guest_delete(void *p);
void *gt_guest_memset(void *dst, u32 value, u32 len);
void gt_guest_memcpy(void *dst, const void *src, u32 len);
void gt_guest_strncpy(char *dst, const char *src, u32 len);
s32 gt_guest_memcmp(const void *a, const void *b, u32 len);
extern GT_PTR32(void) DAT_004deac0;
extern const char s_copy_disable_00494f20[];

#define adhoc_class_25970c      FUN_0025970c
#define adhoc_class_27ea5c      FUN_0027ea5c
#define adhoc_class_281448      FUN_00281448
#define adhoc_class_25b374      FUN_0025b374
#define spec_object_init        FUN_0012e2cc
#define spec_object_valid       FUN_00131b10
#define spec_object_free        FUN_0012e448
void *adhoc_class_25970c(void);
void *adhoc_class_27ea5c(void);
void *adhoc_class_281448(void);
void *adhoc_class_25b374(void);
void spec_object_init(void *obj);
s32 spec_object_valid(void *obj, u32, u32, u32);
void spec_object_free(void *obj);
#define specdb_car_copy_disabled FUN_00128810
s32 specdb_car_copy_disabled(const char *name, u64);

/* SpecDB car-table helpers (ReadableSpecDB subsystem; called by address). */
#define specdb_car_record_index FUN_0012c1c4
#define specdb_car_colour_count FUN_0012c458
#define specdb_car_code_from_id FUN_0012c170
#define specdb_car_id_to_code32 FUN_0012c0c0
#define specdb_car_name_from_id FUN_0012d19c
#define specdb_car_label_count  FUN_0012d090
s32 specdb_car_record_index(u32 code_low, u32 code_high);
s32 specdb_car_colour_count(u32 code_low, u32 code_high);
u64 specdb_car_code_from_id(const char *label);
u64 specdb_car_id_to_code32(u32 id);
void specdb_car_name_from_id(s32 index, char *out, u32 len);
s32 specdb_car_label_count(void);

/* ------------------------------------------------------------------------------ */
/* CarCollection engine functions (0x16840..0x17f5c)                              */
/* ------------------------------------------------------------------------------ */
#define gt_mem_alloc             FUN_003274d8
#define gt_mem_free              FUN_00331254
void *gt_mem_alloc(u32 heap, u32 size);
void gt_mem_free(void *p);

/* CarParameter engine helpers called from the garage (implemented below). */
#define car_parameter_serialized_size  FUN_000a2c78
#define car_parameter_code             FUN_000a1ee0
#define car_parameter_colour           FUN_000a2164
#define car_parameter_handle_new       FUN_000a39ac
#define car_parameter_handle_free      FUN_000a3548
#define car_parameter_sync_blocks      FUN_000a18a4
#define car_parameter_set_colour       FUN_000a199c
#define car_parameter_data_copy        FUN_000a1450
#define car_parameter_handle_copy      FUN_000a2c18
#define car_parameter_wrap_handle      FUN_00053ee4
#define car_parameter_copy_changeable  FUN_000a1580
#define car_parameter_copy_changeable_data FUN_000a1660
#define car_parameter_copy_changeable_handles FUN_000a1814
#define car_parameter_release_parts_change FUN_000a1748
#define car_parameter_has_parts_change FUN_000a179c
#define car_parameter_tuner_id         FUN_000a1804
#define car_parameter_bind_label       FUN_000a1820
#define car_parameter_has_target       FUN_000a1928
#define car_parameter_set_target       FUN_000a1938
#define car_parameter_race_class_id    FUN_000a195c
#define car_parameter_set_quality_flag FUN_000a1974
#define car_parameter_set_target_local FUN_000a1990
#define car_parameter_end_info         FUN_000a1a0c
#define car_parameter_get_power        FUN_000a1a48
#define car_parameter_get_torque       FUN_000a1a6c
#define car_parameter_get_weight       FUN_000a1a90
#define car_parameter_pwr              FUN_000a1aa0
#define car_parameter_pp               FUN_000a1ae4
#define car_parameter_copy_curves      FUN_000a1af4
#define car_parameter_ratio_output     FUN_000a1b3c
#define car_parameter_curve_output     FUN_000a1c18
#define car_parameter_end_parts_change FUN_000a1cd0
#define car_parameter_color_max        FUN_000a2144
#define car_parameter_quicktune_tcs    FUN_000a23a0
#define car_parameter_set_quicktune_tcs FUN_000a2f7c
#define car_parameter_tire_categories  FUN_000a2414
#define car_parameter_selected_block_ptr FUN_000a2608
#define car_parameter_set_changeable_params FUN_000a2c48
#define car_parameter_data_construct   FUN_000a3310
#define car_parameter_data_construct_b FUN_000a33e4
#define car_parameter_handle_free_b    FUN_000a35a0
#define car_parameter_power_scratch    FUN_000a3608
#define car_parameter_handle_new_from_b FUN_000a38d4
#define car_parameter_handle_new_b     FUN_000a3a74
#define car_parameter_handle_new_from  FUN_000a3b3c

/* Part-change table object stored in CarParameterData::part_change (+0x4c0). */
typedef void (*GtFn_CarParameterPartChangeVtbl_destroy)(void *);
typedef void (*GtFn_CarParameterPartChangeVtbl_release)(void *);
typedef struct CarParameterPartChangeVtbl {
    GT_FNPTR32(GtFn_CarParameterPartChangeVtbl_destroy) destroy; /* +0x00 */
    GT_FNPTR32(GtFn_CarParameterPartChangeVtbl_release) release; /* +0x04 */
} CarParameterPartChangeVtbl;
typedef struct CarParameterPartChange {
    GT_PTR32(const CarParameterPartChangeVtbl) vtbl; /* +0x00 */
} CarParameterPartChange;

/* Direct EBOOT callees used by the CarParameter engine functions. */
extern void FUN_0012e450(GtCarParameterBlock *dst, const GtCarParameterBlock *src);
extern u32 FUN_0012e748(GtCarParameterBlock *block, u32 colour);
extern u32 FUN_0012e73c(GtCarParameterBlock *block);
extern s32 FUN_0012e790(const GtCarParameterBlock *block);
extern u32 FUN_0012ed40(const GtCarParameterBlock *block);
extern u32 FUN_0012eda0(const GtCarParameterBlock *block);
extern void FUN_0012bbe0(void *object);
extern u32 FUN_0012b848(void *object, u32 arg, u32 lo, u32 hi);
extern u64 FUN_0012e558(const void *block);
extern u32 car_parameter_bind_code_00131b10(GtCarParameterBlock *block, u32 a1, u32 a2, u32 a3);
extern u32 FUN_00131b88(GtCarParameterBlock *block, const void *label);
extern void FUN_0013200c(GtCarParameterBlock *block);
extern void FUN_00154324(void *state);
extern void FUN_000a30cc(GtCarParameterData *data);
extern void FUN_000a319c(GtCarParameterHandle *handle);
extern s32 FUN_0036041c(u8 *guard);
extern void FUN_00360494(u8 *guard);
extern char PTR_FUN_004bebd0[];
extern char PTR_FUN_004bebe8[];
extern const CarParameterOwnerVtbl PTR_FUN_004bec00[];
extern u8 DAT_00571f28;
extern CarParameterOwner DAT_00571f30;

void car_parameter_wrap_handle(GtHValue *out, GtCarParameterHandle *h, u8 flag);
u32 car_parameter_serialized_size(void);
u64 car_parameter_code(GtCarParameterHandle *h);
s32 car_parameter_colour(GtCarParameterHandle *h);
void car_parameter_handle_new(GtCarParameterHandle *h, u32 flag_word);
void car_parameter_handle_free(GtCarParameterHandle *h);
u32 car_parameter_sync_blocks(GtCarParameterHandle *h, u32 a1, u32 a2, u32 a3);
void car_parameter_set_colour(GtCarParameterHandle *h, u32 colour);
u32 car_parameter_data_copy(GtCarParameterData *dst, GtCarParameterData *src);
GtCarParameterHandle *car_parameter_handle_copy(GtCarParameterHandle *dst,
                                                GtCarParameterHandle *src);
u32 car_parameter_copy_changeable(GtCarParameterData *dst, GtCarParameterData *src);
u32 car_parameter_copy_changeable_data(GtCarParameterData *dst, GtCarParameterData *src);
u32 car_parameter_copy_changeable_handles(GtCarParameterHandle *dst, GtCarParameterHandle *src);
void car_parameter_release_parts_change(GtCarParameterData *data);
u32 car_parameter_has_parts_change(GtCarParameterData *data, u32 arg);
u32 car_parameter_tuner_id(const GtCarParameterHandle *h);
u32 car_parameter_bind_label(GtCarParameterHandle *h, const void *label);
u32 car_parameter_has_target(GtCarParameterHandle *h);
GtCarParameterData *car_parameter_set_target(GtCarParameterHandle *h, u32 value_word);
s32 car_parameter_race_class_id(GtCarParameterHandle *h);
GtCarParameterData *car_parameter_set_quality_flag(GtCarParameterHandle *h, u32 value);
GtCarParameterData *car_parameter_set_target_local(GtCarParameterHandle *h, u32 value);
void car_parameter_end_info(GtCarParameterHandle *h);
void car_parameter_get_power(GtCarParameterHandle *h, float *value, u32 *half);
void car_parameter_get_torque(GtCarParameterHandle *h, float *value, u32 *half);
s32 car_parameter_get_weight(GtCarParameterHandle *h);
float car_parameter_pwr(GtCarParameterHandle *h);
float car_parameter_pp(GtCarParameterHandle *h);
void car_parameter_copy_curves(GtCarParameterHandle *h, CarParameterSpecCurveEntry *out);
void car_parameter_ratio_output(GtCarParameterHandle *h, CarParameterRatioOutput *out);
void car_parameter_curve_output(GtCarParameterHandle *h, CarParameterCurveOutput *out);
void car_parameter_end_parts_change(GtCarParameterHandle *h);
u32 car_parameter_color_max(GtCarParameterHandle *h);
s32 car_parameter_quicktune_tcs(GtCarParameterHandle *h);
void car_parameter_set_quicktune_tcs(GtCarParameterHandle *h, u32 level);
void car_parameter_tire_categories(GtCarParameterHandle *h, u32 *front, u32 *rear);
CarParameterBlock *car_parameter_selected_block_ptr(GtCarParameterHandle *h);
u32 car_parameter_set_changeable_params(GtCarParameterHandle *dst, GtCarParameterHandle *src);
void car_parameter_data_construct(GtCarParameterData *data);
void car_parameter_data_construct_b(GtCarParameterData *data);
void car_parameter_handle_free_b(GtCarParameterHandle *h);
u32 car_parameter_power_scratch(GtCarParameterHandle *h);
u32 car_parameter_handle_new_from_b(GtCarParameterHandle *dst,
                                     const GtCarParameterHandle *src, u32 flag_word);
void car_parameter_handle_new_b(GtCarParameterHandle *h, u32 flag_word);
u32 car_parameter_handle_new_from(GtCarParameterHandle *dst,
                                   const GtCarParameterHandle *src, u32 flag_word);

#define car_collection_destroy_records FUN_00016774
#define car_collection_init            FUN_000167ac
#define car_collection_record_by_code  FUN_00016840
#define car_collection_record_by_code_b FUN_00016880
#define car_collection_record_count_at FUN_000168c0
#define car_collection_car_total       FUN_000168f0
#define car_collection_get_riding_flag FUN_000169cc
#define car_collection_record_code     FUN_00016a10
#define car_collection_record_offset   FUN_00016a7c
#define car_collection_serialized_size FUN_00016a18
#define car_collection_serialize_to_binary FUN_00018240
#define car_collection_dtor FUN_000182b8
#define car_collection_dtor2 FUN_00018318
#define car_collection_delete FUN_00018378
#define car_collection_init_script FUN_000183e8
#define car_collection_factory_new2 FUN_00018d34
#define car_collection_make_recent_array FUN_00019994
#define car_collection_make_newly_array FUN_00019b64
#define car_collection_make_favorite_array FUN_00019d34
#define car_collection_listup_collect FUN_0001b5cc
#define car_collection_copy_size       FUN_00016a44
#define car_collection_list_add        FUN_00016a94
#define car_collection_list_remove     FUN_00016b64
#define car_collection_clear_newly     FUN_00016c30
#define car_collection_clear_recent    FUN_00016c4c
#define car_collection_add_recent      FUN_00016c68
#define car_collection_add_newly       FUN_00016c84
#define car_collection_recent_at       FUN_00016ca0
#define car_collection_newly_at        FUN_00016cb0
#define car_collection_favorites_move  FUN_00016cc0
#define car_collection_find_favorite   FUN_00016d9c
#define car_collection_remove_favorite FUN_00016e5c
#define car_collection_has_favorite    FUN_00016ea4
#define car_collection_get_favorite    FUN_00016ec8
#define car_collection_favorite_at     FUN_00016f04
#define car_collection_favorite_size   FUN_00016f28
#define car_collection_favorite_count  FUN_00016f30
#define car_collection_update_favorite FUN_00016fa0
#define car_collection_type_class      FUN_00017060
#define car_collection_engine_of       FUN_00017068
#define car_collection_serialize       FUN_00017324
#define car_collection_serialize_into  FUN_00017660
#define car_collection_add_owned       FUN_00017758
#define car_collection_copy_disable    FUN_00017820
#define car_collection_diff            FUN_00017950
#define car_collection_remove_owned    FUN_000179b4
#define car_collection_push_favorite_obj FUN_00017ac0
#define car_collection_self_check      FUN_00017cec
#define car_collection_self            FUN_00017d98
#define car_collection_deserialize     FUN_00017dd8
#define car_collection_size_from_arg    FUN_00017e7c
#define car_collection_parse_car_arg   FUN_00017f5c

void car_collection_destroy_records(GtCarCollectionData *c);
void *car_collection_init(GtCarCollectionData *c, s32 record_count);
GtCarCollectionRecord *car_collection_record_by_code(GtCarCollectionData *c, u32 unused,
                                                     u32 code_low, u32 code_high);
GtCarCollectionRecord *car_collection_record_by_code_b(GtCarCollectionData *c, u32 unused,
                                                       u32 code_low, u32 code_high);
u32 car_collection_record_count_at(GtCarCollectionData *c, u32 unused, u32 code_low,
                                   u32 code_high, u32 colour_index);
s32 car_collection_car_total(GtCarCollectionData *c, u32 unused, u32 code_low, u32 code_high);
u32 car_collection_get_riding_flag(GtCarCollectionData *c, u32 unused, u32 code_low,
                                   u32 code_high, u32 colour_index, u32 bit);
GtCarCollectionRecord *car_collection_record_code(GtCarCollectionData *c, u32 unused,
                                                  u32 code_low, u32 code_high);
s32 car_collection_record_offset(GtCarCollectionData *c);
s32 car_collection_serialized_size(void);
s32 car_collection_copy_size(GtCarCollectionData *c);
u32 car_collection_list_add(GtCarCollectionData *c, GtCarListEntry *list, u32 car_id,
                            u32 unused, u32 flag);
u32 car_collection_list_remove(GtCarCollectionData *c, GtCarListEntry *list, u32 car_id,
                               u32 unused, u32 flag);
void car_collection_clear_newly(GtCarCollectionData *c, u32 unused, u32 code_low, u32 code_high,
                                u32 colour);
void car_collection_clear_recent(GtCarCollectionData *c, u32 unused, u32 code_low, u32 code_high,
                                 u32 colour);
void car_collection_add_recent(GtCarCollectionData *c, u32 unused, u32 code_low, u32 code_high,
                               u32 colour);
void car_collection_add_newly(GtCarCollectionData *c, u32 unused, u32 code_low, u32 code_high,
                              u32 colour);
GtCarListEntry *car_collection_recent_at(GtCarCollectionData *c, s32 index);
GtCarListEntry *car_collection_newly_at(GtCarCollectionData *c, s32 index);
void car_collection_favorites_move(GtCarCollectionData *c, s32 from, s32 count);
s32 car_collection_find_favorite(GtCarCollectionData *c, u32 unused, u32 code_low,
                                 u32 code_high, u32 colour);
s32 car_collection_remove_favorite(GtCarCollectionData *c, u32 unused, u32 code_low,
                                   u32 code_high, u32 colour);
u32 car_collection_has_favorite(GtCarCollectionData *c, u32 unused, u32 code_low,
                                u32 code_high, u32 colour);
#define car_collection_has_favorite_code64 ext_00016ea4
u32 car_collection_has_favorite_code64(GtCarCollectionData *c, u64 code, u32 colour);
#define car_collection_record_count_at_code64 ext_000168c0
u32 car_collection_record_count_at_code64(GtCarCollectionData *c, u32, u32, u32, u32 colour);
#define car_collection_add_owned_code64 ext_00017758
u32 car_collection_add_owned_code64(GtCarCollectionData *c, u64 code, u32 colour);
#define car_collection_car_total_code64 ext_000168f0
s32 car_collection_car_total_code64(GtCarCollectionData *c, u32, u32, u32);
GtCarParameterHandle *car_collection_get_favorite(GtCarCollectionData *c, u32 unused,
                                                  u32 code_low, u32 code_high, u32 colour);
GtCarParameterHandle *car_collection_favorite_at(GtCarCollectionData *c, s32 index);
s32 car_collection_favorite_size(void);
s32 car_collection_favorite_count(GtCarCollectionData *c);
u32 car_collection_update_favorite(GtCarCollectionData *c, GtCarParameterHandle *handle);
void *car_collection_type_class(void);
GtCarCollectionData *car_collection_engine_of(GtScriptObject *self);
void *car_collection_serialize(GtCarCollectionData *c, void *out);
void *car_collection_serialize_into(GtCarCollectionData *c, const void *in);
u32 car_collection_add_owned(GtCarCollectionData *c, u32 unused, u32 code_low, u32 code_high,
                             u32 colour_index);
u32 car_collection_copy_disable(GtCarCollectionData *dst, GtCarCollectionData *src, u32 all_word);
void car_collection_diff(GtCarCollectionData *a, GtCarCollectionData *b, u32 *out_a,
                         u32 *out_b);
u32 car_collection_remove_owned(GtCarCollectionData *c, u32 unused, u32 code_low, u32 code_high,
                                u32 colour_index);
u32 car_collection_push_favorite_obj(GtCarCollectionData *c, u32 unused, u32 code_low,
                                     u32 code_high, u32 colour_index);
s32 car_collection_self_check(GtHValue *out, GT_PTR32(GtHObject) const *holder);
#define mcar_parameter_class_type      FUN_00050634
#define mcar_parameter_self_from       FUN_000507c4
#define mcar_parameter_engine_of       FUN_00050678
void *mcar_parameter_class_type(void);
void mcar_parameter_self_from(GtHValue *out, GT_PTR32(GtHObject) const *holder);
GtCarParameterHandle *mcar_parameter_engine_of(GtHObject *self);
void car_collection_self(GtHValue *out, GtAdhocContext *ctx);
void car_collection_deserialize(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void car_collection_size_from_arg(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
s32 car_collection_parse_car_arg(GtCarCollectionData *c, s32 argc, GT_PTR32(GtHObject) *argv, u64 *out_code,
                                 u32 *out_colour);
void *car_collection_class_type(void);
void car_collection_class_init(void);
void *car_collection_base_type(void);
void car_collection_register(s32 mode, u32 code);
void car_collection_register_call(void);
void *car_collection_serialize_full(GtCarCollectionData *c, void *out);
void car_collection_unserialize_full(GtCarCollectionData *c, const void *in);
void *car_collection_engine_of_script(GtScriptObject *self);
void car_collection_read_binary(GtScriptObject *self, GT_PTR32(GtHObject) const *holder);
#if !GT_GUEST_LAYOUT
/* runtime/native: the cars of mods in a saved collection (runtime/mod/tables/garage_park.hpp). */
u32 gt_native_garage(u32 op, const void *collection, const void *in, u32 in_size, const void *vacant, void *out);
#endif
s32 car_collection_self_check_strict(GtHValue *out, GT_PTR32(GtHObject) const *holder);
void car_collection_self_init(GtHValue *out, GtAdhocContext *ctx);
s32 car_collection_ride_record(GtCarCollectionData *c, u32 unused, u32 code_low, u32 code_high,
                               u32 colour);
extern GtHValue DAT_004f2ed8;
typedef struct GtHValueArray {
    GT_PTR32(const GtHObjectVtbl) vtbl; /* +0x00 */
    u32 unk_04;
    u32 unk_08;
    u32 unk_0c;
    u32 unk_10;
    GT_PTR32(GtHValue) begin; /* +0x14 */
    GT_PTR32(GtHValue) end;   /* +0x18 */
    GT_PTR32(GtHValue) cap;   /* +0x1c */
} GtHValueArray;

typedef struct GtHValueBinary {
    GT_PTR32(const GtHObjectVtbl) vtbl; /* +0x00 */
    u32 unk_04;
    u32 unk_08;
    u32 unk_0c;
    u32 unk_10;
    GT_PTR32(void) data; /* +0x14 */
} GtHValueBinary;
void gt_hobject_to_array(GtHValue *out, void *obj);
void gt_harray_new(GtHValue *out);
void gt_harray_new_sized(GtHValue *out, u32 count);
void gt_harray_insert(GtHValue *out, void *unused, u32 key_low, u32 key_high, u32 flag, u32 record);
#define gt_harray_insert_code64 ext_00048d28
void gt_harray_insert_code64(GtHValue *out, u32, u32, u32, u32 flag, u32 record);
void gt_harray_vector_insert(void *vec, void *elem_pos, const GtHValue *elem);
void gt_harray_copy_elem(void *dst, const void *src);
#define GT_ARRAY_CHECK(obj) do { if ((obj) == 0) gt_hvalue_throw(s_HArray_00495264); } while (0)
#define GT_ARRAY_APPEND(slot_obj, elem) do { \
    GtHObject *gt_arr_obj_ = (slot_obj); \
    GtHValueArray *gt_arr_; \
    GT_ARRAY_CHECK(gt_arr_obj_); \
    gt_arr_ = (GtHValueArray *)gt_arr_obj_; \
    if (GT_LOAD_P(GtHValue, gt_arr_->end) == GT_LOAD_P(GtHValue, gt_arr_->cap)) { \
        gt_harray_vector_insert((void *)&gt_arr_->begin, (void *)GT_LOAD_P(GtHValue, gt_arr_->end), &(elem)); \
    } else { \
        if (GT_LOAD_P(GtHValue, gt_arr_->end) != 0) gt_harray_copy_elem((void *)GT_LOAD_P(GtHValue, gt_arr_->end), &(elem)); \
        GT_STORE_P(gt_arr_->end, GT_LOAD_P(GtHValue, gt_arr_->end) + 1); \
    } \
} while (0)
extern const char s_HArray_00495264[];
extern const char s_mCarCollection_00494f04[];
extern GT_PTR32(void) DAT_004deaac[];
extern void FUN_00381eb8(void *out, const char *s, void *arg); /* 0x00381eb8 */
extern void FUN_0038142c(void *obj, void *tag); /* 0x0038142c */
extern s32 FUN_0035c804(const void *slot, u32 value); /* 0x0035c804 */
extern void FUN_0038450c(void *self, const void *data, void *fn); /* 0x0038450c */
extern void FUN_00383108(void *self, const char *name, void *fn); /* 0x00383108 */
extern u32 FUN_003838e8(void *self, const char *name, void *fn, void *fn2); /* 0x003838e8 */
extern void FUN_00386004(void *self, const void *data, void *fn); /* 0x00386004 */
extern u32 FUN_00272a94(void); /* 0x00272a94 */
extern void FUN_00257a08(u32 value); /* 0x00257a08 */
extern void FUN_00257930(void *); /* 0x00257930 */
extern u32 FUN_002740b0(void *obj); /* 0x002740b0 */
extern void *FUN_00257c20(u32 size, u32 align); /* 0x00257c20 */
extern void FUN_00257a78(void *dst, const void *src); /* 0x00257a78 */
extern void FUN_002910d0(GtHValue *out, u32 type, u32 size, u32 align); /* 0x002910d0 */
extern u32 FUN_0012cebc(u32 id, u32 zero, void *out1, void *out2); /* 0x0012cebc */
extern const char *FUN_001288b8(u32 id); /* 0x001288b8 */
extern void FUN_00259ee8(GtHValue *out, GtHValue *tmp, u32 low, u32 high); /* 0x00259ee8 */
extern void FUN_0027d3f4(GtHValue *out); /* 0x0027d3f4 */
extern void FUN_00381798(void *vec, void *pos, void *end); /* 0x00381798 */
extern void gt_harray_vector_fill(void *vec, void *end, u32 count, const GtHValue *val);
extern s32 FUN_00133a60(const char *label, u32 flags_mask); /* 0x00133a60 */
extern u32 FUN_001287c8(u64 id); /* 0x001287c8 */
extern const char s_trade_disable_00495284[];
extern const char s_HAnyData_00495200[];
extern char DAT_00570fd0[];
#define car_collection_serialize_favorite FUN_000a2f74
#define car_collection_unserialize_favorite FUN_000a2de4
void *car_collection_serialize_to_binary(GtHValue *out, void *obj);
u32 car_collection_dtor(GtScriptObject *self);
u32 car_collection_dtor2(GtScriptObject *self, u32 value2, u32 value3, float fvalue4);
void car_collection_delete(GtScriptObject *self, u32 value2, u32 value3);
u32 car_collection_init_script(GtScriptObject *self);
u32 car_collection_factory_new2(GtHValue *out);
GtHValue *car_collection_make_recent_array(GtHValue *out, GtCarCollectionData *c);
GtHValue *car_collection_make_newly_array(GtHValue *out, GtCarCollectionData *c);
GtHValue *car_collection_make_favorite_array(GtHValue *out, GtCarCollectionData *c, u32 flag_word);
void *car_collection_detail_list(GtHValue *out, GtCarCollectionData *c, s32 argc, GT_PTR32(GtHObject) *argv);
void *car_collection_color_list(GtHValue *out, GtCarCollectionData *c, s32 argc, GT_PTR32(GtHObject) *argv);
void car_collection_remove_favorite_native(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void car_collection_get_favorite_native(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void car_collection_get_favorite_by_index_native(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void car_collection_get_index_favorite_native(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void car_collection_push_favorite_native(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void car_collection_listup_favorite_native(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void car_collection_get_favorite_size_native(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void car_collection_get_car_count_favorite_native(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void car_collection_update_param_for_favorite_native(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void car_collection_serialize_for_transferring_native(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void car_collection_get_my_car_type_count_each_maker_native(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void car_collection_get_my_car_count_each_maker_native(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void car_collection_diff_money_native(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void car_collection_diff_attr2_native(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void car_collection_diff_give_car_num_native(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void car_collection_diff_recv_car_num_native(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void car_collection_diff_trade_car_num_native(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void car_collection_get_listup_count_native(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void car_collection_listup_native(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void car_collection_copy_disable_native(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void *car_collection_serialize_favorite(GtCarParameterHandle *h, void *out);
u32 car_collection_listup_collect(GtCarCollectionData *c, GtHValue *result, u32 want_named, u32 exclude_named);
void *car_collection_unserialize_favorite(GtCarParameterHandle *h, const void *in);
extern GT_PTR32(void) DAT_004deac0;
extern GT_PTR32(void) PTR_s_Object_004db7c4;
extern void *FUN_0028e12c(void);
extern void FUN_0028e114(void *a, const char *name, u32 size, void *ctor, void *dtor, void *extra);
extern char ext_00018890[];
extern char ext_00017054[];
#define car_collection_factory_new FUN_00018ce4
void car_collection_factory_new(GtHValue *out);
#define car_collection_factory FUN_00018d84
u32 car_collection_factory(GtHValue *out);
#define car_collection_new_script FUN_0001889c
GtHValue *car_collection_new_script(GtHValue *out, GtCarCollectionData *c, u32 flag_word);
#define car_collection_script_ctor FUN_00018aec
#define car_collection_script_ctor2 FUN_00018be8
void car_collection_script_ctor(GtScriptObject *self);
void car_collection_script_ctor2(GtScriptObject *self);
extern const char s_MCarCollection_00494f48[];
extern const char s_MCarParameter_0049a188[];
extern const char s_MCarDriverParameter_00499160[];
extern const char s_HObject_00494efc[];
#define GT_CAR_COLLECTION_CORE(c, ctx) do { \
    GtHValue gt_self_; \
    car_collection_self(&gt_self_, (ctx)); \
    if (GT_LOAD_P(GtHObject, gt_self_.object) == 0) \
        gt_hvalue_throw(s_MCarCollection_00494f48); \
    (c) = car_collection_engine_of((GtScriptObject *)GT_LOAD_P(GtHObject, gt_self_.object)); \
    gt_hvalue_release(&gt_self_); \
} while (0)
#define GT_CAR_COLLECTION_SELF_ONLY(self, ctx) do { \
    car_collection_self(&(self), (ctx)); \
    if (GT_LOAD_P(GtHObject, (self).object) == 0) \
        gt_hvalue_throw(s_MCarCollection_00494f48); \
} while (0)

#define mcar_collection_add_car FUN_00018dc4
#define mcar_collection_remove_car FUN_00018ef4
#define mcar_collection_ride_car FUN_00019004
#define mcar_collection_get_flg FUN_0001918c
#define mcar_collection_set_flg FUN_000192ec
#define mcar_collection_get_riding_car FUN_00019450
#define mcar_collection_has_car FUN_00019538
#define mcar_collection_get_car_count FUN_00019674
#define mcar_collection_get_one_car_max FUN_000197ac
#define mcar_collection_get_my_all_car_count FUN_000197f0
#define mcar_collection_get_my_car_type_count FUN_0001987c
#define mcar_collection_get_all_car_type_count FUN_00019908
#define mcar_collection_get_recently_rode_cars FUN_00019ad8
#define mcar_collection_get_newly_gained_cars FUN_00019ca8
#define mcar_collection_get_having_color_list FUN_00019f14
#define mcar_collection_get_cars_for_menu FUN_0001a0ac
#define mcar_collection_add_from FUN_0001a35c
#define mcar_collection_get_diff_info FUN_0001a458
#define mcar_collection_remove_favorite FUN_0001a5b0
#define mcar_collection_has_favorite FUN_0001a6c0
#define mcar_collection_get_favorite FUN_0001a7d0
#define mcar_collection_get_favorite_by_index FUN_0001a8e4
#define mcar_collection_get_index_favorite FUN_0001a9c4
#define mcar_collection_push_favorite FUN_0001aad0
#define mcar_collection_listup_favorite FUN_0001abe0
#define mcar_collection_get_favorite_size FUN_0001acec
#define mcar_collection_get_car_count_favorite FUN_0001ad80
#define mcar_collection_update_param_for_favorite FUN_0001ae14
#define mcar_collection_serialize_for_transferring FUN_0001af0c
#define mcar_collection_get_my_car_type_count_each_maker FUN_0001afb8
#define mcar_collection_get_my_car_count_each_maker FUN_0001b048
#define mcar_collection_diff_money FUN_0001b0d8
#define mcar_collection_diff_attr2 FUN_0001b1dc
#define mcar_collection_diff_give_car_num FUN_0001b2d8
#define mcar_collection_diff_recv_car_num FUN_0001b3d4
#define mcar_collection_diff_trade_car_num FUN_0001b4d0
#define mcar_collection_get_listup_count FUN_0001b8a8
#define mcar_collection_listup FUN_0001b9e4

void mcar_collection_add_car(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void mcar_collection_remove_car(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void mcar_collection_ride_car(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void mcar_collection_get_flg(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void mcar_collection_set_flg(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void mcar_collection_get_riding_car(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void mcar_collection_has_car(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void mcar_collection_get_car_count(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void mcar_collection_get_one_car_max(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void mcar_collection_get_my_all_car_count(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void mcar_collection_get_my_car_type_count(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void mcar_collection_get_all_car_type_count(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
u32 mcar_collection_get_recently_rode_cars(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
u32 mcar_collection_get_newly_gained_cars(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void mcar_collection_get_having_color_list(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
u32 mcar_collection_get_cars_for_menu(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void mcar_collection_add_from(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void mcar_collection_get_diff_info(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void mcar_collection_remove_favorite(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void mcar_collection_has_favorite(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void mcar_collection_get_favorite(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void mcar_collection_get_favorite_by_index(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void mcar_collection_get_index_favorite(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void mcar_collection_push_favorite(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
u32 mcar_collection_listup_favorite(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void mcar_collection_get_favorite_size(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void mcar_collection_get_car_count_favorite(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void mcar_collection_update_param_for_favorite(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
u32 mcar_collection_serialize_for_transferring(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
u32 mcar_collection_get_my_car_type_count_each_maker(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
u32 mcar_collection_get_my_car_count_each_maker(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void mcar_collection_diff_money(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void mcar_collection_diff_attr2(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void mcar_collection_diff_give_car_num(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void mcar_collection_diff_recv_car_num(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void mcar_collection_diff_trade_car_num(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void mcar_collection_get_listup_count(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);
void mcar_collection_listup(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv);


typedef void (*GtDeleteWithFn)(void *, void *, void *, float);

#endif /* GT_GARAGE_H */
