/* GT PSP EBOOT 0x0021A0BC - MSaveDataUtilPSP delete native. */
#include "save.h"

u32 save_native_delete(s32 mode, void *out, GtHObject *self, s32 argc, GT_PTR32(GtHObject) *args)
{
    void *self_val = 0;
    GtSaveUtilInstance *instance;
    GT_PTR32(void) str[2] = {0, 0};
    GtSaveLoadArgs load_args;
    u8 *list = 0;
    u8 tag = 0;
    s32 result;
    void *result_slot = 0;
    u32 i;

    save_arg_to_string_wrap_a(&self_val, (void *)self);
    if (self_val == 0)
        FUN_00257b7c(gt_save_str_004a6370);
    instance = save_util_get_thread(self_val);
    FUN_002579ec(&self_val);

    if (argc < 2) {
        result = save_delete_sync(instance, (u32)mode, 0, 0);
    } else {
        if (GT_LOAD_P(GtHObject, args[0]) == 0)
            FUN_00257b7c(gt_save_str_004a6324);
        GT_LOAD_FN(GtFn_GtHObjectVtbl_to_string, GT_LOAD_P(const GtHObjectVtbl, GT_LOAD_P(GtHObject, args[0])->vtbl)->to_string)(&str[0], GT_LOAD_P(GtHObject, args[0]));
        if (GT_LOAD_P(GtHObject, args[1]) == 0)
            FUN_00257b7c(gt_save_str_004a6324);
        GT_LOAD_FN(GtFn_GtHObjectVtbl_to_string, GT_LOAD_P(const GtHObjectVtbl, GT_LOAD_P(GtHObject, args[1])->vtbl)->to_string)(&str[1], GT_LOAD_P(GtHObject, args[1]));

        memset(&load_args, 0, sizeof(load_args));
        GT_STORE_P(load_args.game_name , GT_LOAD_P(void, str[0]));
        GT_STORE_P(load_args.save_name , GT_LOAD_P(void, str[1]));

        if (argc == 3 && GT_LOAD_P(GtHObject, args[2]) != 0) {
            s32 count = (s32)GT_LOAD_FN(GtFn_GtHObjectVtbl_length, GT_LOAD_P(const GtHObjectVtbl, GT_LOAD_P(GtHObject, args[2])->vtbl)->length)(GT_LOAD_P(GtHObject, args[2]));
            list = (u8 *)FUN_0036061c((u32)(count + 1) * 0x14u);
            for (i = 0; i < (u32)count; i++) {
                GtHObject *elem = 0;
                void *tmp = 0;
                if (GT_LOAD_P(GtHObject, args[2]) == 0)
                    FUN_00257b7c(gt_save_str_004a6324);
                GT_LOAD_FN(GtFn_GtHObjectVtbl_at, GT_LOAD_P(const GtHObjectVtbl, GT_LOAD_P(GtHObject, args[2])->vtbl)->at)((GT_PTR32(GtHObject) *) &elem, GT_LOAD_P(GtHObject, args[2]), (s32)i);
                if (elem == 0)
                    FUN_00257b7c(gt_save_str_004a6324);
                GT_LOAD_FN(GtFn_GtHObjectVtbl_to_string, GT_LOAD_P(const GtHObjectVtbl, elem->vtbl)->to_string)(&tmp, elem);
                FUN_002579ec(&elem);
                FUN_00378830(list + i * 0x14u, tmp, 0x14);
                gt_save_release_string(tmp, &tag);
            }
            list[count * 0x14] = 0;
        }

        result = save_delete_sync(instance, (u32)mode, &load_args, list);
        FUN_00360654(list);
        gt_save_release_string(GT_LOAD_P(void, str[1]), &tag);
        gt_save_release_string(GT_LOAD_P(void, str[0]), &tag);
    }

    FUN_00281b1c(&result_slot, (u32)result);
    if (out != (void *)&result_slot)
        FUN_00257ad8(out, result_slot);
    return FUN_002579ec(&result_slot);
}
