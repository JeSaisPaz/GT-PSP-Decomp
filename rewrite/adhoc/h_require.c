/* GT PSP EBOOT 0x0041e7fc - REQUIRE handler. */
#include "adhoc.h"

extern const char s_can_t_open_module___004ac370[];
extern const char s____or_relational_modules___004ac384[];
extern const char s_004ac3a0[];
extern const char s_004ac3a8[];

u32 adhoc_exec_require(GtAdhocInstr *instr, GtAdhocThread *f)
{
    GtAdhocObject *obj GT_SLOT_INIT;
    GtAdhocObject *system GT_SLOT_INIT;
    GtAdhocObject *module GT_SLOT_INIT;
    GtAdhocObject *array_obj GT_SLOT_INIT;
    GtAdhocString *path GT_SLOT_INIT;
    GtAdhocString *msg GT_SLOT_INIT;
    GtAdhocString *item_str GT_SLOT_INIT;
    GtAdhocArray *array;
    GtAdhocObject *item;
    void *slot;
    void *module_slot;
    const char *cur;
    u8 alloc_tmp[16];
    u32 i;
    u32 len;
    u32 count;
    s32 status;

    (void)instr;
    slot = adhoc_stack_pop(f);
    obj = 0;
    gt_holder_copy_272abc(&obj, slot);
    if (obj == 0)
        gt_assert_fail(s_HObject_004ac284);
    path = 0;
    GT_LOAD_FN(GtFn_GtAdhocValueVtbl_to_string, GT_LOAD_P(const GtAdhocValueVtbl, obj->vtbl)->to_string)((GT_PTR32(GtAdhocString) *) &path, obj);
    if (GT_STRING_LEN(path) != 0) {
        i = 0;
        cur = (const char *)path;
        do {
            if (GT_STRING_REFCOUNT(path) >= 0) {
                gt_string_clear(&path);
                cur = (const char *)path;
            }
            if (cur[i] == '\\') {
                if (GT_STRING_REFCOUNT(path) >= 0) {
                    gt_string_clear(&path);
                    cur = (const char *)path;
                }
                ((char *)path)[i] = '/';
                len = GT_STRING_LEN(path);
                cur = (const char *)path;
            } else {
                len = GT_STRING_LEN(cur);
            }
            i++;
        } while (i < len);
    }
    status = (s32)gt_hmodule_find_qualified(adhoc_frame_get_scope(f), (GT_PTR32(GtAdhocString) *) &path);
    if (status == 0) {
        system = 0;
        gt_adhoc_system_handle_299d14(&system);
        if (system == 0)
            gt_assert_fail(s_HADHOC_004ac368);
        module_slot = gt_adhoc_root_module_slot_297cb0(system);
        module = 0;
        gt_holder_copy_272abc(&module, module_slot);
        gt_holder_release(&system);
        array_obj = 0;
        gt_array_holder_new_empty((GT_PTR32(GtAdhocObject) *) &array_obj);
        if (module == 0)
            gt_assert_fail(s_HModule_004ac2ac);
        (void)gt_module_define_qualified(module, (GT_PTR32(GtAdhocObject) *) &array_obj, &gt_global_symbol_004f2ff0);
        msg = gt_adhoc_empty_string;
        gt_string_append_003ead1c((GT_PTR32(GtAdhocString) *) &msg, s_can_t_open_module___004ac370, 0x13);
        gt_string_append_slot_00385054((GT_PTR32(GtAdhocString) *) &msg, (GT_PTR32(GtAdhocString) *) &path);
        gt_string_append_003ead1c((GT_PTR32(GtAdhocString) *) &msg, s____or_relational_modules___004ac384, 0x1a);
        if (array_obj == 0)
            gt_assert_fail(s_HArray_004ac294);
        array = (GtAdhocArray *)(void *)array_obj;
        count = (u32)(GT_LOAD_P(GT_PTR32(GtAdhocObject), array->end) - GT_LOAD_P(GT_PTR32(GtAdhocObject), array->begin));
        if (0 < (s32)count) {
            gt_string_append_003ead1c((GT_PTR32(GtAdhocString) *) &msg, s_004ac3a0, 4);
            i = 0;
            do {
                gt_string_append_003ead1c((GT_PTR32(GtAdhocString) *) &msg, s_004ac3a8, 1);
                item = GT_LOAD_P(GtAdhocObject, GT_LOAD_P(GT_PTR32(GtAdhocObject), array->begin)[i]);
                i++;
                if (item == 0)
                    gt_assert_fail(s_HObject_004ac284);
                item_str = 0;
                GT_LOAD_FN(GtFn_GtAdhocValueVtbl_to_string, GT_LOAD_P(const GtAdhocValueVtbl, item->vtbl)->to_string)((GT_PTR32(GtAdhocString) *) &item_str, item);
                len = gt_strlen((const char *)item_str);
                gt_string_append_003ead1c((GT_PTR32(GtAdhocString) *) &msg, (const char *)item_str, len);
                if (GT_STRING_REP(item_str) != gt_adhoc_empty_rep_00570fd0 &&
                    gt_atomic_add((char *)item_str - 4, -1) < 1)
                    gt_string_rep_destroy(GT_STRING_REP(item_str), alloc_tmp);
            } while (i != count);
        }
        if (GT_STRING_REP(msg) != gt_adhoc_empty_rep_00570fd0 &&
            gt_atomic_add((char *)msg - 4, -1) < 1)
            gt_string_rep_destroy(GT_STRING_REP(msg), alloc_tmp);
        gt_holder_release(&array_obj);
        gt_holder_release(&module);
    }
    if (GT_STRING_REP(path) != gt_adhoc_empty_rep_00570fd0 &&
        gt_atomic_add((char *)path - 4, -1) < 1)
        gt_string_rep_destroy(GT_STRING_REP(path), alloc_tmp);
    return gt_holder_release(&obj);
}
