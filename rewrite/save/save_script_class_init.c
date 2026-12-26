/* GT PSP EBOOT 0x00219728 - register the MSaveDataUtilPSP script class. */
#include "save.h"

u32 save_script_class_init(void *self)
{
    GtSaveScriptObject *obj = (GtSaveScriptObject *)self;
    GT_PTR32(void) local[4] = {0, 0, 0, 0};
    u8 tag[4] = {0, 0, 0, 0};
    u32 owned;

    FUN_00381eb8(local, gt_save_str_004a6370, tag);
    GT_LOAD_FN(GtFn_GtHObjectVtbl_method_108, GT_LOAD_P(const GtHObjectVtbl, obj->vtbl)->method_108)(obj, local);
    if (GT_LOAD_P(void, local[0]) != 0 && (u8 *)GT_LOAD_P(void, local[0]) - 0xC != gt_save_string_null_00570fd0) {
        if (FUN_0035c804((u8 *)GT_LOAD_P(void, local[0]) - 4, 0xFFFFFFFFu) < 1)
            FUN_0038142c((u8 *)GT_LOAD_P(void, local[0]) - 0xC, tag);
    }

    owned = FUN_00272a94();
    if (owned != 0)
        FUN_00257a08(owned);
    if (obj->field_38 != 0)
        FUN_00257930(gt_ptr_from_u32(*((u32 *) (((void *) self) + 0x38))));
    obj->field_38 = owned;

    FUN_0038450c(obj, gt_save_script_list_004f2f14, save_wrapper_new_b);
    FUN_00383108(obj, gt_save_str_004a6384, save_thunk_auto_save);
    FUN_00383108(obj, gt_save_str_004a6390, save_thunk_auto_load);
    FUN_00383108(obj, gt_save_str_004a639c, save_thunk_list_save);
    FUN_00383108(obj, gt_save_str_004a63a8, save_thunk_list_load);
    FUN_00383108(obj, gt_save_str_004a63b4, save_thunk_fixed_save);
    FUN_00383108(obj, gt_save_str_004a63c0, save_thunk_fixed_load);
    FUN_00383108(obj, gt_save_str_004a63cc, save_native_auto_delete);
    FUN_00383108(obj, gt_save_str_004a63d8, save_thunk_list_delete);
    FUN_00383108(obj, gt_save_str_004a63e4, save_thunk_list_all_delete);
    FUN_00383108(obj, gt_save_str_004a63f4, save_thunk_fixed_delete);
    return FUN_00383108(obj, gt_save_str_004a6400, save_thunk_size);
}
