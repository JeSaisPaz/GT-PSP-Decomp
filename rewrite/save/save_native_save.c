/* GT PSP EBOOT 0x00219910 - MSaveDataUtilPSP save native. */
#include "save.h"

void save_native_save(s32 mode, void *out, GtHObject *self, s32 argc, GT_PTR32(GtHObject) *args)
{
    void *self_val = 0;
    GtSaveUtilInstance *instance;
    GT_PTR32(void) str[6] = {0, 0, 0, 0, 0, 0};
    void *num = 0;
    GtSaveSyncArgs sync_args;
    GtSaveFileArgs files;
    u8 *list = 0;
    u8 tag = 0;
    s32 result;
    void *result_slot = 0;
    u32 i;

    if (argc < 9) {
        void *err_slot = 0;
        FUN_00281b1c(&err_slot, 0xD);
        if (out != (void *)&err_slot)
            FUN_00257ad8(out, err_slot);
        FUN_002579ec(&err_slot);
        return;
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
    GT_LOAD_FN(GtFn_GtHObjectVtbl_to_string, GT_LOAD_P(const GtHObjectVtbl, GT_LOAD_P(GtHObject, args[3])->vtbl)->to_string)(&str[3], GT_LOAD_P(GtHObject, args[3]));
    if (GT_LOAD_P(GtHObject, args[4]) == 0)
        FUN_00257b7c(gt_save_str_004a6324);
    GT_LOAD_FN(GtFn_GtHObjectVtbl_to_string, GT_LOAD_P(const GtHObjectVtbl, GT_LOAD_P(GtHObject, args[4])->vtbl)->to_string)(&str[4], GT_LOAD_P(GtHObject, args[4]));
    if (GT_LOAD_P(GtHObject, args[5]) == 0)
        FUN_00257b7c(gt_save_str_004a6324);
    GT_LOAD_FN(GtFn_GtHObjectVtbl_to_string, GT_LOAD_P(const GtHObjectVtbl, GT_LOAD_P(GtHObject, args[5])->vtbl)->to_string)(&str[5], GT_LOAD_P(GtHObject, args[5]));

    FUN_00281940(&num, &args[6]);
    if (num == 0)
        FUN_00257b7c(gt_save_str_004a6410);

    GT_STORE_P(sync_args.game_name , GT_LOAD_P(void, str[0]));
    GT_STORE_P(sync_args.save_name , GT_LOAD_P(void, str[1]));
    GT_STORE_P(sync_args.file_name , GT_LOAD_P(void, str[2]));
    GT_STORE_P(sync_args.sfo_title , GT_LOAD_P(void, str[3]));
    GT_STORE_P(sync_args.sfo_savedata_title , GT_LOAD_P(void, str[4]));
    GT_STORE_P(sync_args.sfo_detail , GT_LOAD_P(void, str[5]));
    sync_args.parental_level = (u8)FUN_002815e8(num);

    if (GT_LOAD_P(GtHObject, args[7]) == 0)
        FUN_00257b7c(gt_save_str_004a6324);
    GT_STORE_P(sync_args.data_buf , (void *)GT_LOAD_FN(GtFn_GtHObjectVtbl_data, GT_LOAD_P(const GtHObjectVtbl, GT_LOAD_P(GtHObject, args[7])->vtbl)->data)(GT_LOAD_P(GtHObject, args[7]), 0));
    if (GT_LOAD_P(GtHObject, args[7]) == 0)
        FUN_00257b7c(gt_save_str_004a6324);
    sync_args.data_buf_size = GT_LOAD_FN(GtFn_GtHObjectVtbl_size, GT_LOAD_P(const GtHObjectVtbl, GT_LOAD_P(GtHObject, args[7])->vtbl)->size)(GT_LOAD_P(GtHObject, args[7]));

    if (GT_LOAD_P(GtHObject, args[8]) == 0) {
        list = 0;
    } else {
        s32 count = (s32)GT_LOAD_FN(GtFn_GtHObjectVtbl_length, GT_LOAD_P(const GtHObjectVtbl, GT_LOAD_P(GtHObject, args[8])->vtbl)->length)(GT_LOAD_P(GtHObject, args[8]));
        list = (u8 *)FUN_0036061c((u32)(count + 1) * 0x14u);
        for (i = 0; i < (u32)count; i++) {
            GtHObject *elem = 0;
            void *tmp = 0;
            if (GT_LOAD_P(GtHObject, args[8]) == 0)
                FUN_00257b7c(gt_save_str_004a6324);
            GT_LOAD_FN(GtFn_GtHObjectVtbl_at, GT_LOAD_P(const GtHObjectVtbl, GT_LOAD_P(GtHObject, args[8])->vtbl)->at)((GT_PTR32(GtHObject) *) &elem, GT_LOAD_P(GtHObject, args[8]), (s32)i);
            if (elem == 0)
                FUN_00257b7c(gt_save_str_004a6324);
            GT_LOAD_FN(GtFn_GtHObjectVtbl_to_string, GT_LOAD_P(const GtHObjectVtbl, elem->vtbl)->to_string)(&tmp, elem);
            FUN_002579ec(&elem);
            FUN_00378830(list + i * 0x14u, tmp, 0x14);
            gt_save_release_string(tmp, &tag);
        }
        list[count * 0x14] = 0;
    }

    memset(&files, 0, sizeof(files));
    if (argc >= 10) {
        if (argc >= 13) {
            if (GT_LOAD_P(GtHObject, args[12]) == 0)
                FUN_00257b7c(gt_save_str_004a6324);
            GT_STORE_P(files.snd0_buf , (void *)GT_LOAD_FN(GtFn_GtHObjectVtbl_data, GT_LOAD_P(const GtHObjectVtbl, GT_LOAD_P(GtHObject, args[12])->vtbl)->data)(GT_LOAD_P(GtHObject, args[12]), 0));
            if (GT_LOAD_P(GtHObject, args[12]) == 0)
                FUN_00257b7c(gt_save_str_004a6324);
            files.snd0_size = GT_LOAD_FN(GtFn_GtHObjectVtbl_size, GT_LOAD_P(const GtHObjectVtbl, GT_LOAD_P(GtHObject, args[12])->vtbl)->size)(GT_LOAD_P(GtHObject, args[12]));
        }
        if (argc >= 12) {
            if (GT_LOAD_P(GtHObject, args[11]) == 0)
                FUN_00257b7c(gt_save_str_004a6324);
            GT_STORE_P(files.icon1_buf , (void *)GT_LOAD_FN(GtFn_GtHObjectVtbl_data, GT_LOAD_P(const GtHObjectVtbl, GT_LOAD_P(GtHObject, args[11])->vtbl)->data)(GT_LOAD_P(GtHObject, args[11]), 0));
            if (GT_LOAD_P(GtHObject, args[11]) == 0)
                FUN_00257b7c(gt_save_str_004a6324);
            files.icon1_size = GT_LOAD_FN(GtFn_GtHObjectVtbl_size, GT_LOAD_P(const GtHObjectVtbl, GT_LOAD_P(GtHObject, args[11])->vtbl)->size)(GT_LOAD_P(GtHObject, args[11]));
        }
        if (argc >= 11) {
            if (GT_LOAD_P(GtHObject, args[10]) == 0)
                FUN_00257b7c(gt_save_str_004a6324);
            GT_STORE_P(files.pic1_buf , (void *)GT_LOAD_FN(GtFn_GtHObjectVtbl_data, GT_LOAD_P(const GtHObjectVtbl, GT_LOAD_P(GtHObject, args[10])->vtbl)->data)(GT_LOAD_P(GtHObject, args[10]), 0));
            if (GT_LOAD_P(GtHObject, args[10]) == 0)
                FUN_00257b7c(gt_save_str_004a6324);
            files.pic1_size = GT_LOAD_FN(GtFn_GtHObjectVtbl_size, GT_LOAD_P(const GtHObjectVtbl, GT_LOAD_P(GtHObject, args[10])->vtbl)->size)(GT_LOAD_P(GtHObject, args[10]));
        }
        if (GT_LOAD_P(GtHObject, args[9]) == 0)
            FUN_00257b7c(gt_save_str_004a6324);
        GT_STORE_P(files.icon0_buf , (void *)GT_LOAD_FN(GtFn_GtHObjectVtbl_data, GT_LOAD_P(const GtHObjectVtbl, GT_LOAD_P(GtHObject, args[9])->vtbl)->data)(GT_LOAD_P(GtHObject, args[9]), 0));
        if (GT_LOAD_P(GtHObject, args[9]) == 0)
            FUN_00257b7c(gt_save_str_004a6324);
        files.icon0_size = GT_LOAD_FN(GtFn_GtHObjectVtbl_size, GT_LOAD_P(const GtHObjectVtbl, GT_LOAD_P(GtHObject, args[9])->vtbl)->size)(GT_LOAD_P(GtHObject, args[9]));
    }

    result = save_save_sync(instance, (u32)mode, &sync_args, &files, list);
    FUN_00360654(list);

    FUN_00281b1c(&result_slot, (u32)result);
    if (out != (void *)&result_slot)
        FUN_00257ad8(out, result_slot);
    FUN_002579ec(&result_slot);
    FUN_002579ec(&num);

    gt_save_release_string(GT_LOAD_P(void, str[5]), &tag);
    gt_save_release_string(GT_LOAD_P(void, str[4]), &tag);
    gt_save_release_string(GT_LOAD_P(void, str[3]), &tag);
    gt_save_release_string(GT_LOAD_P(void, str[2]), &tag);
    gt_save_release_string(GT_LOAD_P(void, str[1]), &tag);
    gt_save_release_string(GT_LOAD_P(void, str[0]), &tag);
}
