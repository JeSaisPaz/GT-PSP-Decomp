/* GT PSP EBOOT 0x0021A4B4 - MSaveDataUtilPSP load native. */
#include "save.h"

u32 save_native_load(s32 mode, void *out, GtHObject *self, s32 argc, GT_PTR32(GtHObject) *args)
{
    void *array_slot = 0;
    GtSaveHArray *array;
    void *self_val = 0;
    GtSaveUtilInstance *instance;
    GT_PTR32(void) str[3] = {0, 0, 0};
    u32 bind_check;
    GtSaveLoadArgs load_args;
    u8 *list = 0;
    u32 out_size = 0;
    s32 result;
    u8 tag = 0;
    u32 i;

    FUN_00294c1c(&array_slot, 2);
    array = (GtSaveHArray *)array_slot;

    if (argc < 4) {
        void *err_slot = 0;
        FUN_00281b1c(&err_slot, 0xD);
        if (out != (void *)&err_slot)
            FUN_00257ad8(out, err_slot);
        FUN_002579ec(&err_slot);
        return FUN_002579ec(&array_slot);
    }

    save_arg_to_string_wrap_a(&self_val, (void *)self);
    if (self_val == 0)
        FUN_00257b7c(gt_save_str_004a6370);
    instance = save_util_get_thread(self_val);
    FUN_002579ec(&self_val);

    if (GT_LOAD_P(GtHObject, args[0]) == 0)
        FUN_00257b7c(gt_save_str_004a6324);
    GT_LOAD_FN(GtFn_GtHObjectVtbl_to_string, GT_LOAD_P(const GtHObjectVtbl, GT_LOAD_P(GtHObject, args[0])->vtbl)->to_string)(&str[0], GT_LOAD_P(GtHObject, args[0]));
    if (GT_LOAD_P(GtHObject, args[1]) == 0)
        FUN_00257b7c(gt_save_str_004a6324);
    GT_LOAD_FN(GtFn_GtHObjectVtbl_to_string, GT_LOAD_P(const GtHObjectVtbl, GT_LOAD_P(GtHObject, args[1])->vtbl)->to_string)(&str[1], GT_LOAD_P(GtHObject, args[1]));
    if (GT_LOAD_P(GtHObject, args[2]) == 0)
        FUN_00257b7c(gt_save_str_004a6324);
    GT_LOAD_FN(GtFn_GtHObjectVtbl_to_string, GT_LOAD_P(const GtHObjectVtbl, GT_LOAD_P(GtHObject, args[2])->vtbl)->to_string)(&str[2], GT_LOAD_P(GtHObject, args[2]));

    if (GT_LOAD_P(GtHObject, args[3]) == 0)
        FUN_00257b7c(gt_save_str_004a6324);
    bind_check = (u32)(GT_LOAD_FN(GtFn_GtHObjectVtbl_to_int, GT_LOAD_P(const GtHObjectVtbl, GT_LOAD_P(GtHObject, args[3])->vtbl)->to_int)(GT_LOAD_P(GtHObject, args[3])) != 0);

    GT_STORE_P(load_args.game_name , GT_LOAD_P(void, str[0]));
    GT_STORE_P(load_args.save_name , GT_LOAD_P(void, str[1]));
    GT_STORE_P(load_args.file_name , GT_LOAD_P(void, str[2]));

    if (GT_LOAD_P(GtHObject, args[4]) == 0)
        FUN_00257b7c(gt_save_str_004a6324);
    GT_STORE_P(load_args.data_buf , (void *)GT_LOAD_FN(GtFn_GtHObjectVtbl_data, GT_LOAD_P(const GtHObjectVtbl, GT_LOAD_P(GtHObject, args[4])->vtbl)->data)(GT_LOAD_P(GtHObject, args[4]), 0));
    if (GT_LOAD_P(GtHObject, args[4]) == 0)
        FUN_00257b7c(gt_save_str_004a6324);
    load_args.data_buf_size = GT_LOAD_FN(GtFn_GtHObjectVtbl_size, GT_LOAD_P(const GtHObjectVtbl, GT_LOAD_P(GtHObject, args[4])->vtbl)->size)(GT_LOAD_P(GtHObject, args[4]));

    if (argc == 6 && GT_LOAD_P(GtHObject, args[5]) != 0) {
        s32 count = (s32)GT_LOAD_FN(GtFn_GtHObjectVtbl_length, GT_LOAD_P(const GtHObjectVtbl, GT_LOAD_P(GtHObject, args[5])->vtbl)->length)(GT_LOAD_P(GtHObject, args[5]));
        list = (u8 *)FUN_0036061c((u32)(count + 1) * 0x14u);
        for (i = 0; i < (u32)count; i++) {
            GtHObject *elem = 0;
            void *tmp = 0;
            if (GT_LOAD_P(GtHObject, args[5]) == 0)
                FUN_00257b7c(gt_save_str_004a6324);
            GT_LOAD_FN(GtFn_GtHObjectVtbl_at, GT_LOAD_P(const GtHObjectVtbl, GT_LOAD_P(GtHObject, args[5])->vtbl)->at)((GT_PTR32(GtHObject) *) &elem, GT_LOAD_P(GtHObject, args[5]), (s32)i);
            if (elem == 0)
                FUN_00257b7c(gt_save_str_004a6324);
            GT_LOAD_FN(GtFn_GtHObjectVtbl_to_string, GT_LOAD_P(const GtHObjectVtbl, elem->vtbl)->to_string)(&tmp, elem);
            FUN_002579ec(&elem);
            FUN_00378830(list + i * 0x14u, tmp, 0x14);
            gt_save_release_string(tmp, &tag);
        }
        list[count * 0x14] = 0;
    }

    out_size = 0;
    result = save_load_sync(instance, (u32)mode, &load_args, list, &out_size,
                            (u8)bind_check);
    FUN_00360654(list);

    {
        void *res_slot = 0;
        void *size_slot = 0;
        FUN_00281b1c(&res_slot, (u32)result);
        if ((void *)GT_LOAD_P(GT_PTR32(GtHObject), array->begin) != (void *)&res_slot)
            FUN_00257ad8(GT_LOAD_P(GT_PTR32(GtHObject), array->begin), res_slot);
        FUN_002579ec(&res_slot);

        FUN_00281b1c(&size_slot, out_size);
        if ((void *)&GT_LOAD_P(GT_PTR32(GtHObject), array->begin)[1] != (void *)&size_slot)
            FUN_00257ad8(&GT_LOAD_P(GT_PTR32(GtHObject), array->begin)[1], size_slot);
        FUN_002579ec(&size_slot);
    }

    if (out != (void *)&array_slot)
        FUN_00257ad8(out, array_slot);

    gt_save_release_string(GT_LOAD_P(void, str[2]), &tag);
    gt_save_release_string(GT_LOAD_P(void, str[1]), &tag);
    gt_save_release_string(GT_LOAD_P(void, str[0]), &tag);
    return FUN_002579ec(&array_slot);
}
