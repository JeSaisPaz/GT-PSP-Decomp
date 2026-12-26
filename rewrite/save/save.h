/*
 * Gran Turismo PSP (EU UCES01245 v2.00) - save data subsystem, readable rewrite.
 *
 * Scope: the game's Adhoc script wrapper MSaveDataUtilPSP (0x218D60..0x21AB94),
 * its synchronous C++ savedata request object (0x2C7168..0x2C76A0, the only
 * caller of sceUtilitySavedata*), and the in-payload container codec used by
 * the script class MCipher (0x23FF60/0x24012C -> 0x325E88..0x3267EC).
 */
#ifndef GT_SAVE_H
#define GT_SAVE_H

#include "../include/gt_types.h"
#include <string.h>

#if defined(__mips__)
#define GT_SAVE_LAYOUT_ASSERT(cond, msg) _Static_assert(cond, msg)
#else
#define GT_SAVE_LAYOUT_ASSERT(cond, msg)
#endif
#define GT_SAVE_SIZE_ASSERT(t, n) _Static_assert(sizeof(t) == (n), #t " layout changed")

/* Savedata firmware parameter block (SDK psputility_savedata.h). */
typedef struct SceUtilityDialogCommon {
    u32 size;
    s32 language;
    s32 button_swap;
    s32 graphics_thread;
    s32 access_thread;
    s32 font_thread;
    s32 sound_thread;
    s32 result;
    u32 reserved[4];
} SceUtilityDialogCommon;
GT_SAVE_SIZE_ASSERT(SceUtilityDialogCommon, 0x30);

typedef struct SceUtilitySavedataFileData {
    GT_PTR32(void) buf;
    u32 buf_size;
    u32 size;
    s32 unknown;
} SceUtilitySavedataFileData;
#if defined(__mips__)
GT_SAVE_SIZE_ASSERT(SceUtilitySavedataFileData, 0x10);
#endif

typedef struct PspUtilitySavedataSfoParam {
    char title[0x80];
    char savedata_title[0x80];
    char detail[0x400];
    u8 parental_level;
    u8 unknown[3];
} PspUtilitySavedataSfoParam;
GT_SAVE_SIZE_ASSERT(PspUtilitySavedataSfoParam, 0x504);

typedef char GtArr_SceUtilitySavedataParam_save_name_list[20];
typedef struct SceUtilitySavedataParam {
    SceUtilityDialogCommon base;
    s32 mode;
    s32 bind;
    s32 overwrite;
    char game_name[13];
    char reserved[3];
    char save_name[20];
    GT_PTR32(GtArr_SceUtilitySavedataParam_save_name_list) save_name_list;
    char file_name[13];
    char reserved1[3];
    GT_PTR32(void) data_buf;
    u32 data_buf_size;
    u32 data_size;
    PspUtilitySavedataSfoParam sfo;
    SceUtilitySavedataFileData icon0;
    SceUtilitySavedataFileData icon1;
    SceUtilitySavedataFileData pic1;
    SceUtilitySavedataFileData snd0;
    GT_PTR32(void) new_data;
    s32 focus;
    s32 abort_status;
    GT_PTR32(void) ms_free;
    GT_PTR32(void) ms_data;
    GT_PTR32(void) utility_data;
    u8 key[16];
    u32 secure_version;
    s32 multi_status;
    GT_PTR32(void) id_list;
    GT_PTR32(void) file_list;
    GT_PTR32(void) size_info;
} SceUtilitySavedataParam;
#if defined(__mips__)
GT_SAVE_SIZE_ASSERT(SceUtilitySavedataParam, 0x600);
GT_SAVE_LAYOUT_ASSERT(offsetof(SceUtilitySavedataParam, mode) == 0x30,
                      "savedata param mode offset");
#endif

/* Instance created by the MSaveDataUtilPSP script class: 0x60C bytes. */
typedef struct GtSaveThread GtSaveThread;
typedef struct GtSaveUtilInstance {
    GT_PTR32(GtSaveThread) thread;
    GT_PTR32(const void) holder_vtbl;
    SceUtilitySavedataParam param;
    u32 need_size_kb;
} GtSaveUtilInstance;
#if defined(__mips__)
GT_SAVE_SIZE_ASSERT(GtSaveUtilInstance, 0x60C);
GT_SAVE_LAYOUT_ASSERT(offsetof(GtSaveUtilInstance, param) == 8,
                      "GtSaveUtilInstance param offset");
#endif

/* Save request thread object (0x2C7168..0x2C76A0), 0x98 bytes. */
typedef struct GtSaveMutex {
    u32 opaque[11];
} GtSaveMutex;

typedef struct GtSaveThreadVtbl GtSaveThreadVtbl;
struct GtSaveThread {
    GT_PTR32(const GtSaveThreadVtbl) vtbl;
    u32 base_04[23];
    GtSaveMutex lock;
    u8 init_pending;
    u8 busy;
    u8 pad_8e[2];
    s32 result;
    GT_PTR32(const SceUtilitySavedataParam) param;
};
GT_SAVE_LAYOUT_ASSERT(offsetof(GtSaveThread, lock) == 0x60, "GtSaveThread lock");
GT_SAVE_LAYOUT_ASSERT(offsetof(GtSaveThread, init_pending) == 0x8C, "GtSaveThread init_pending");
GT_SAVE_LAYOUT_ASSERT(offsetof(GtSaveThread, busy) == 0x8D, "GtSaveThread busy");
GT_SAVE_LAYOUT_ASSERT(offsetof(GtSaveThread, result) == 0x90, "GtSaveThread result");
GT_SAVE_LAYOUT_ASSERT(offsetof(GtSaveThread, param) == 0x94, "GtSaveThread param");
#if defined(__mips__)
GT_SAVE_SIZE_ASSERT(GtSaveThread, 0x98);
#endif

typedef void (*GtSaveVoidFn)(void);
typedef void (*GtFn_GtSaveThreadVtbl_start)(GtSaveThread *);
typedef s32 (*GtFn_GtSaveThreadVtbl_finish)(GtSaveThread *);
typedef void (*GtFn_GtSaveThreadVtbl_step)(GtSaveThread *);
struct GtSaveThreadVtbl {
    GT_FNPTR32(GtSaveVoidFn) slots_00[7];
    GT_FNPTR32(GtFn_GtSaveThreadVtbl_start) start;
    GT_FNPTR32(GtFn_GtSaveThreadVtbl_finish) finish;
    GT_FNPTR32(GtSaveVoidFn) slots_24[5];
    GT_FNPTR32(GtFn_GtSaveThreadVtbl_step) step;
    GT_FNPTR32(GtSaveVoidFn) slots_3c[5];
};

/* Adhoc HObject / MBlob view used by the script bindings. */
typedef struct GtHObject GtHObject;
typedef struct GtHObjectVtbl GtHObjectVtbl;
struct GtHObject {
    GT_PTR32(const GtHObjectVtbl) vtbl;
};
typedef void (*GtFn_GtHObjectVtbl_slot_00)(GtHObject *, void *, void *, float);
typedef void (*GtFn_GtHObjectVtbl_to_string)(void *, GtHObject *);
typedef s32 (*GtFn_GtHObjectVtbl_to_int)(GtHObject *);
typedef u32 (*GtFn_GtHObjectVtbl_length)(GtHObject *);
typedef void (*GtFn_GtHObjectVtbl_at)(GT_PTR32(GtHObject) *, GtHObject *, s32);
typedef u32 (*GtFn_GtHObjectVtbl_size)(GtHObject *);
typedef const u8 *(*GtFn_GtHObjectVtbl_data)(GtHObject *, u32);
typedef void (*GtFn_GtHObjectVtbl_set_data)(GtHObject *, u32, const u8 *, u32);
typedef void (*GtFn_GtHObjectVtbl_method_108)(void *, void *);
struct GtHObjectVtbl {
    GT_FNPTR32(GtFn_GtHObjectVtbl_slot_00) slot_00;
    GT_FNPTR32(GtSaveVoidFn) slots_04[2];
    GT_FNPTR32(GtFn_GtHObjectVtbl_to_string) to_string;
    GT_FNPTR32(GtSaveVoidFn) slots_10[11];
    GT_FNPTR32(GtFn_GtHObjectVtbl_to_int) to_int;
    GT_FNPTR32(GtSaveVoidFn) slots_40[15];
    GT_FNPTR32(GtFn_GtHObjectVtbl_length) length;
    GT_FNPTR32(GtSaveVoidFn) slot_80;
    GT_FNPTR32(GtFn_GtHObjectVtbl_at) at;
    GT_FNPTR32(GtSaveVoidFn) slots_88[20];
    GT_FNPTR32(GtFn_GtHObjectVtbl_size) size;
    GT_FNPTR32(GtFn_GtHObjectVtbl_data) data;
    GT_FNPTR32(GtFn_GtHObjectVtbl_set_data) set_data;
    GT_FNPTR32(GtSaveVoidFn) slots_e4[9];
    GT_FNPTR32(GtFn_GtHObjectVtbl_method_108) method_108;
};

/* Boxed Adhoc values reachable from the save natives. */
typedef struct GtSaveHArray {
    GT_PTR32(const GtHObjectVtbl) vtbl;
    u32 strong_refs;
    u32 weak_refs;
    u32 field_0c;
    u32 field_10;
    GT_PTR32(GT_PTR32(GtHObject)) begin;
    GT_PTR32(GT_PTR32(GtHObject)) end;
    GT_PTR32(GT_PTR32(GtHObject)) cap;
    u8 field_20;
} GtSaveHArray;
#if defined(__mips__)
GT_SAVE_SIZE_ASSERT(GtSaveHArray, 0x24);
GT_SAVE_LAYOUT_ASSERT(offsetof(GtSaveHArray, begin) == 0x14,
                      "GtSaveHArray begin offset");
GT_SAVE_LAYOUT_ASSERT(offsetof(GtSaveHArray, field_20) == 0x20,
                      "GtSaveHArray field_20 offset");
#endif

typedef struct GtSaveMBlob {
    GT_PTR32(const GtHObjectVtbl) vtbl;
    u32 strong_refs;
    u32 weak_refs;
    u32 field_0c;
    u32 field_10;
    GT_PTR32(u8) data;
    u32 size;
    u8 flag;
} GtSaveMBlob;
#if defined(__mips__)
GT_SAVE_SIZE_ASSERT(GtSaveMBlob, 0x20);
GT_SAVE_LAYOUT_ASSERT(offsetof(GtSaveMBlob, data) == 0x14,
                      "GtSaveMBlob data offset");
GT_SAVE_LAYOUT_ASSERT(offsetof(GtSaveMBlob, size) == 0x18,
                      "GtSaveMBlob size offset");
GT_SAVE_LAYOUT_ASSERT(offsetof(GtSaveMBlob, flag) == 0x1c,
                      "GtSaveMBlob flag offset");
#endif

typedef struct GtSaveScriptObject {
    GT_PTR32(const GtHObjectVtbl) vtbl;
    u32 pad_04[13];
    u32 field_38;
} GtSaveScriptObject;
GT_SAVE_LAYOUT_ASSERT(offsetof(GtSaveScriptObject, field_38) == 0x38,
                      "GtSaveScriptObject field_38");

/* Save thread holder object (script wrapper, vtable 0x4CCA28), 0x1C bytes. */
typedef struct GtSaveUtilWrapper {
    GT_PTR32(const void) vtbl;
    u32 pad_04[4];
    GT_PTR32(GtSaveUtilInstance) instance;
    GT_PTR32(const void) ref_obj;
} GtSaveUtilWrapper;
GT_SAVE_LAYOUT_ASSERT(offsetof(GtSaveUtilWrapper, instance) == 0x14,
                      "GtSaveUtilWrapper::instance");
GT_SAVE_LAYOUT_ASSERT(offsetof(GtSaveUtilWrapper, ref_obj) == 0x18,
                      "GtSaveUtilWrapper::ref_obj");

/* 624-word MT19937 state + index + saved seed, as 0x31AD7C builds it. */
typedef struct GtMtState {
    u32 mt[624];
    u32 index;
    u32 seed;
} GtMtState;
GT_SAVE_SIZE_ASSERT(GtMtState, 0x9C8);

#define GT_BSWAP32(v) ((((v) & 0xFFu) << 24) | (((v) & 0xFF00u) << 8) | (((v) >> 8) & 0xFF00u) | ((v) >> 24))

#define GT_SAVE_CONTAINER_HEADER 8u
#define GT_SAVE_CONTAINER_KEY    0x3039u
#define GT_SAVE_TIME_ADDR        0x00564B2Cu

extern const u8 gt_save_game_key_0048a450[];
extern const u32 gt_save_crc_table_004d6288[];
extern u32 gt_save_time_state_00564b2c;
extern u32 gt_save_module_hvalue_004f2460;
extern u8 gt_save_module_class_004f244c[];
extern const char gt_save_class_name_004a62ec[];
extern u32 gt_save_language_code_00565524;
extern u8 gt_save_wrapper_ref_flag_00573128;
extern GT_PTR32(const void) gt_save_wrapper_ref_vtbl_00573130;
extern GT_PTR32(const void) gt_save_wrapper_ref_vtbl_004ccdb8[];
extern const u32 gt_save_mt_mag_0048f344[];
extern u8 gt_save_ref_state_005731c8;
extern u8 gt_save_arg_tag_004f2ed8[];
extern u8 gt_save_script_list_004f2f14[];
extern u8 gt_save_string_null_00570fd0[];
extern const char gt_save_str_004a6370[];
extern const char gt_save_str_004a9d5c[];
extern const char gt_save_str_004a9d64[];
extern const char gt_save_str_004a6324[];
extern const char gt_save_str_004a6410[];
extern const char gt_save_str_004a6370b[];
extern const char gt_save_str_004a6384[];
extern const char gt_save_str_004a6390[];
extern const char gt_save_str_004a639c[];
extern const char gt_save_str_004a63a8[];
extern const char gt_save_str_004a63b4[];
extern const char gt_save_str_004a63c0[];
extern const char gt_save_str_004a63cc[];
extern const char gt_save_str_004a63d8[];
extern const char gt_save_str_004a63e4[];
extern const char gt_save_str_004a63f4[];
extern const char gt_save_str_004a6400[];
extern GT_PTR32(const void) gt_save_holder_vtbl_00573238;
extern GT_PTR32(const void) gt_save_thread_vtbl_004d29e8[];
struct GtSaveThreadVtbl;
extern const struct GtSaveThreadVtbl gt_save_thread_vtbl_004d2970[];
extern GT_PTR32(const void) gt_save_object_vtbl_004cca28[];
extern u8 gt_save_ref_holder_00573204[];
extern u8 gt_save_ref_holder_005731d0[];
extern u32 gt_save_refcount_005731b8[];
extern u32 gt_save_refcount_005731c0[];
struct GtSaveThreadVtbl;
extern const struct GtSaveThreadVtbl gt_save_thread_vtbl_004d2970[];
extern GT_PTR32(const void) gt_save_thread_vtbl_004d29e8[];
extern GT_PTR32(const void) gt_save_object_vtbl_004cca28[];

/* Readable name -> image symbol (ReLean / registry convention). */
#define save_module_hvalue                FUN_00218ad0
#define save_module_hvalue_thunk          thunk_FUN_00218ad0
#define save_util_get_thread              FUN_00218b14
#define save_result_code                  FUN_00218b1c
#define save_script_module_register       fn_str_msavedatautilpsp_00218d60
#define save_script_module_start          FUN_00218db0
#define save_param_init                   FUN_00218dbc
#define save_load_sync                    FUN_00218ecc
#define save_save_sync                    FUN_0021907c
#define save_delete_sync                  FUN_00219398
#define save_arg_to_string                FUN_00219460
#define save_arg_to_string_wrap_a         FUN_0021950c
#define save_arg_to_string_wrap_b         FUN_0021954c
#define save_arg_to_string_checked        FUN_0021958c
#define save_object_dtor_a                FUN_002195f8
#define save_object_dtor_b                FUN_00219658
#define save_object_destructor            FUN_002196b8
#define save_script_class_init            fn_str_autoload_00219728
#define save_native_save                  fn_str_msavedatautilpsp_00219910
#define save_thunk_size                   FUN_0021a03c
#define save_thunk_fixed_save             FUN_0021a05c
#define save_thunk_list_save              FUN_0021a07c
#define save_thunk_auto_save              FUN_0021a09c
#define save_native_delete                fn_str_msavedatautilpsp_0021a0bc
#define save_thunk_fixed_delete           FUN_0021a3d0
#define save_thunk_list_all_delete        FUN_0021a3f0
#define save_thunk_list_delete            FUN_0021a410
#define save_native_auto_delete           fn_str_msavedatautilpsp_0021a430
#define save_native_load                  fn_str_msavedatautilpsp_0021a4b4
#define save_thunk_fixed_load             FUN_0021a93c
#define save_thunk_list_load              FUN_0021a95c
#define save_thunk_auto_load              FUN_0021a97c
#define save_wrapper_ctor                 FUN_0021aa50
#define save_wrapper_new_a                FUN_0021ab04
#define save_wrapper_new_b                FUN_0021ab54
#define save_wrapper_new_c                FUN_0021ab94
#define save_thread_ctor                  FUN_002c7168
#define save_thread_by_ptr                FUN_002c71bc
#define save_util_refcount                FUN_002c71c8
#define save_util_ref_inc                 FUN_002c72f4
#define save_util_ref_dec                 FUN_002c7300
#define save_thread_pump                  FUN_002c73b4
#define save_thread_lock_wait             FUN_002c7484
#define save_thread_lock_wait_ptr         FUN_002c74f8
#define save_holder_destroy               FUN_002c7500
#define save_thread_start                 FUN_002c7548
#define save_thread_start_ptr             FUN_002c75b4
#define save_thread_create_a              FUN_002c7604
#define save_thread_create_b              FUN_002c76a0
#define save_crc32_word                   FUN_00325e40
#define save_crc32                        FUN_00325e88
#define save_time_seed                    FUN_0031acc8
#define save_time_next                    FUN_0031ad60
#define save_mt_seed                      FUN_0031ad7c
#define save_mt_twist                     FUN_0031ade8
#define save_mt_next                      FUN_0031aef0
#define save_lcg_next                     FUN_0033637c
#define save_scramble_decrypt             FUN_0044be98
#define save_scramble_encrypt             FUN_0044bf60
#define save_swap_bytes_tail              FUN_00326330
#define save_header_word_swap             FUN_00326370
#define save_payload_len_minus8           FUN_003263b0
#define save_payload_len_plus8            FUN_003263b8
#define save_container_write              FUN_00326438
#define save_container_write_wrap         FUN_00326594
#define save_container_read               FUN_00326680
#define save_container_read_wrap          FUN_003267ec
#define save_mcipher_decrypt              FUN_0023ff60
#define save_mcipher_encrypt              FUN_0024012c

/* Subsystem functions (after the name macros, so both names stay one unit). */
u32 save_crc32_word(u32 value);
u32 save_crc32(u32 init, const void *data, u32 len);
u32 save_time_next(u32 *state);
u32 save_time_seed(void);
void save_mt_seed(GtMtState *st, u32 seed);
void save_mt_twist(GtMtState *st);
u32 save_mt_next(GtMtState *st);
u32 save_lcg_next(u32 *state);
void save_scramble_decrypt(void *p, u32 len, GtMtState *st, u32 *lcg_state);
void save_scramble_encrypt(void *p, u32 len, GtMtState *st, u32 *lcg_state);
void save_swap_bytes_tail(void *base, u32 unused_end, void *word, u32 count, u32 offset);
void save_header_word_swap(void *base, u32 end, void *word, u32 count, float scale);
u32 save_payload_len_minus8(u32 len);
u32 save_payload_len_plus8(u32 len);
void save_container_write(void *buf, u32 payload_len, u32 key, u32 flag, float scale1, float scale2);
s32 save_container_write_wrap(u8 *out, u32 capacity, const void *src, u32 len, u32 key);
s32 save_container_read(void *buf, u32 length, u32 key, u32 flag, float scale1, float scale2);
s32 save_container_read_wrap(u8 *out, u32 unused, u8 *blob, u32 len, u32 key);
void save_mcipher_decrypt(void *out_slot, s32 argc, GT_PTR32(GtHObject) *args);
void save_mcipher_encrypt(void *out_slot, s32 argc, GT_PTR32(GtHObject) *args);
u32 save_module_hvalue(void);
u32 save_module_hvalue_thunk(void);
GtSaveUtilInstance *save_util_get_thread(void *instance);
s32 save_result_code(void *instance);
void save_script_module_register(s32 a, s32 b);
void save_script_module_start(void);
void save_param_init(SceUtilitySavedataParam *param);
typedef struct GtSaveLoadArgs {
    GT_PTR32(const void) game_name;
    GT_PTR32(const void) save_name;
    GT_PTR32(const void) file_name;
    GT_PTR32(void) data_buf;
    u32 data_buf_size;
} GtSaveLoadArgs;

typedef struct GtSaveSyncArgs {
    GT_PTR32(const void) game_name;
    GT_PTR32(const void) save_name;
    GT_PTR32(const void) file_name;
    GT_PTR32(const void) sfo_title;
    GT_PTR32(const void) sfo_savedata_title;
    GT_PTR32(const void) sfo_detail;
    u8 parental_level;
    GT_PTR32(void) data_buf;
    u32 data_buf_size;
} GtSaveSyncArgs;

typedef struct GtSaveFileArgs {
    GT_PTR32(void) icon0_buf;
    u32 icon0_size;
    GT_PTR32(void) pic1_buf;
    u32 pic1_size;
    GT_PTR32(void) icon1_buf;
    u32 icon1_size;
    GT_PTR32(void) snd0_buf;
    u32 snd0_size;
} GtSaveFileArgs;

s32 save_load_sync(GtSaveUtilInstance *self, u32 mode, const GtSaveLoadArgs *data,
                   void *file_list, u32 *out_size, u32 bind_check_word);
s32 save_save_sync(GtSaveUtilInstance *self, u32 mode, const GtSaveSyncArgs *data,
                   const GtSaveFileArgs *files, void *name_list);
s32 save_delete_sync(GtSaveUtilInstance *self, u32 mode, const GtSaveLoadArgs *data,
                     void *name_list);
u32 save_arg_to_string(void *out, const void *value);
void save_arg_to_string_wrap_a(void *out, void *value);
u32 save_arg_to_string_wrap_b(void *out, void *value);
u32 save_arg_to_string_checked(void *out, const void *value);
u32 save_object_dtor_a(void *obj);
u32 save_object_dtor_b(void *obj, u32 value2, u32 value3, float fvalue4);
void save_object_destructor(void *obj, u32 value2, u32 value3);
u32 save_script_class_init(void *self);
void save_native_save(s32 mode, void *out, GtHObject *self, s32 argc, GT_PTR32(GtHObject) *args);
void save_thunk_size(void *out, GtHObject *self, s32 argc, GT_PTR32(GtHObject) *args);
void save_thunk_fixed_save(void *out, GtHObject *self, s32 argc, GT_PTR32(GtHObject) *args);
void save_thunk_list_save(void *out, GtHObject *self, s32 argc, GT_PTR32(GtHObject) *args);
void save_thunk_auto_save(void *out, GtHObject *self, s32 argc, GT_PTR32(GtHObject) *args);
u32 save_native_delete(s32 mode, void *out, GtHObject *self, s32 argc, GT_PTR32(GtHObject) *args);
u32 save_thunk_fixed_delete(void *out, GtHObject *self, s32 argc, GT_PTR32(GtHObject) *args);
u32 save_thunk_list_all_delete(void *out, GtHObject *self, s32 argc, GT_PTR32(GtHObject) *args);
u32 save_thunk_list_delete(void *out, GtHObject *self, s32 argc, GT_PTR32(GtHObject) *args);
u32 save_native_auto_delete(void *out, GtHObject *self, s32 argc, GT_PTR32(GtHObject) *args);
u32 save_native_load(s32 mode, void *out, GtHObject *self, s32 argc, GT_PTR32(GtHObject) *args);
u32 save_thunk_fixed_load(void *out, GtHObject *self, s32 argc, GT_PTR32(GtHObject) *args);
u32 save_thunk_list_load(void *out, GtHObject *self, s32 argc, GT_PTR32(GtHObject) *args);
u32 save_thunk_auto_load(void *out, GtHObject *self, s32 argc, GT_PTR32(GtHObject) *args);
void save_wrapper_ctor(GtSaveUtilWrapper *obj);
void save_wrapper_new_a(void *out);
u32 save_wrapper_new_b(void *out);
u32 save_wrapper_new_c(void *out);
void save_thread_ctor(GtSaveThread *self);
u32 save_thread_by_ptr(GT_PTR32(GtSaveThread) *self);
void FUN_00324d34(void *lock);
s32 FUN_004395a8(void *obj);
s32 FUN_004395d8(void *obj);
s32 FUN_00439628(void *obj);
s32 FUN_00439638(void *obj);
void save_util_refcount(s32 mode, u32 arg);
void save_util_ref_inc(void);
void save_util_ref_dec(void);

s32 save_thread_get_result_locked(GtSaveThread *self);
s32 save_thread_get_result_ptr(GT_PTR32(GtSaveThread) *self);
void save_thread_ctor_alt(GtSaveThread *self);
void save_thread_pump(GtSaveThread *self);
s32 save_thread_lock_wait(GtSaveThread *self);
s32 save_thread_lock_wait_ptr(GT_PTR32(GtSaveThread) *self);
void save_holder_destroy(GtSaveUtilWrapper *obj);
void save_holder_destroy_alt(GtSaveUtilWrapper *obj);
void save_thread_start(GtSaveThread *self, const SceUtilitySavedataParam *param);
void save_thread_start_ptr(GT_PTR32(GtSaveThread) *self, const SceUtilitySavedataParam *param);
void save_thread_create_a(GT_PTR32(void) *out);
void save_thread_create_b(GT_PTR32(void) *out);
void FUN_00330888(void *lock);
void FUN_00330b24(void *lock);
void FUN_00330b2c(void *lock);
void FUN_00330ca0(void *lock);
s32 sceUtilityGetSystemParamInt(s32 id, void *value);
s32 sceUtilitySavedataInitStart(const SceUtilitySavedataParam *param);
s32 sceUtilitySavedataGetStatus(void);
void sceUtilitySavedataUpdate(s32 unknown);
void sceUtilitySavedataShutdownStart(void);
u32 sceKernelGetSystemTimeLow(void);

/* System parameter helper. */
u32 FUN_0032a314(u32 id, u32 def);

/* Critical sections (GtCriticalSection, outside this subsystem). */
void gt_critical_init(void *cs);
void gt_critical_lock(void *cs);
u32 gt_critical_unlock(void *cs);
u32 gt_critical_try_unlock(void *cs);

/* Worker / heap / memory helpers. */
void FUN_002bbd0c(void *self, const void *a, const void *b);
void *FUN_0035e344(u32 size);
s32 FUN_0036041c(void *ptr);
void FUN_00360494(void *ptr);
void FUN_00378830(void *dst, const void *src, u32 len);
void FUN_00375a88(void *dst, const void *src, u32 len);
void FUN_00332018(void *dst, u32 value, u32 len);
void *FUN_0036061c(u32 size);
void FUN_00360654(void *ptr);
void *FUN_003275e0(u32 size);
void FUN_0032a064(void);
void FUN_00327490(u32 flags);

/* Adhoc script object / value helpers. */
void FUN_00257b7c(const void *msg);
void FUN_00281b1c(void *out, u32 value);
void FUN_00281940(void *out, void *src);
u32 FUN_002815e8(const void *value);
void FUN_00294c1c(void *out, u32 count);
void FUN_00240ccc(void *out);
void FUN_00240d9c(void *out, void *data, u32 len, u32 flag_word);
void FUN_00381eb8(void *out, const char *s, void *arg);
void FUN_0038142c(void *obj, void *tag);
s32 FUN_0035c804(const void *slot, u32 value);
void FUN_0038450c(void *self, const void *data, void *fn);
u32 FUN_00383108(void *self, const char *name, void *fn);
u32 FUN_00272a94(void);
void FUN_00257a08(u32 value);
void FUN_00257930(void *);
void FUN_00272aa0(void *out);
u32 FUN_00272f20(GtHObject *value, u32 module_id);
u32 FUN_002740b0(void *obj);
void *FUN_00257c20(u32 size, u32 kind);
u32 FUN_00257ab8(void *dst, void *src);
void FUN_00257ad8(void *dst, void *value);
u32 FUN_002579ec(void *slot);
void FUN_00257a28(void *value);
void FUN_00257970(void *value);
void FUN_00331254(void *ptr, u32 size, u32 kind);
void *FUN_00331da0(u32 size);

/* Container helpers kept in the shared header/shuffle branch (not rewritten). */
void FUN_003263ec(void *a, u32 b, void *c, void *d, u32 e);
void FUN_00326634(void *a, u32 b, void *c, void *d, u32 e);
void FUN_0028e114(void *obj, const char *name, u32 size, void *a, void *b, void *c);
void gt_save_hook_00218ae4(void);
void gt_save_hook_00219904(void);
void gt_save_hook_00218b08(void);
void FUN_00272acc(void *);

/* Release a temporary COW string produced by an HObject to_string call. */
static __inline__ __attribute__((unused)) void gt_save_release_string(void *text, void *tag)
{
    if (text != 0 && (u8 *)text - 0xC != gt_save_string_null_00570fd0 &&
        FUN_0035c804((u8 *)text - 4, 0xFFFFFFFFu) < 1)
        FUN_0038142c((u8 *)text - 0xC, tag);
}


#endif /* GT_SAVE_H */
