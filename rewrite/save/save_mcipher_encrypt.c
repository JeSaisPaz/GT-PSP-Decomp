/* GT PSP EBOOT 0x0024012C - MCipher.encrypt script native. */
#include "save.h"

void save_mcipher_encrypt(void *out, s32 argc, GT_PTR32(GtHObject) *args)
{
    const u8 *src;
    u32 len;
    u32 total;
    void *buf;
    u32 key;
    s32 ok;
    void *result_slot = 0;

    if (argc <= 0)
        return;

    if (GT_LOAD_P(GtHObject, args[0]) == 0)
        FUN_00257b7c(gt_save_str_004a9d5c);
    src = GT_LOAD_FN(GtFn_GtHObjectVtbl_data, GT_LOAD_P(const GtHObjectVtbl, GT_LOAD_P(GtHObject, args[0])->vtbl)->data)(GT_LOAD_P(GtHObject, args[0]), 0);
    if (GT_LOAD_P(GtHObject, args[0]) == 0)
        FUN_00257b7c(gt_save_str_004a9d5c);
    len = GT_LOAD_FN(GtFn_GtHObjectVtbl_size, GT_LOAD_P(const GtHObjectVtbl, GT_LOAD_P(GtHObject, args[0])->vtbl)->size)(GT_LOAD_P(GtHObject, args[0]));

    total = save_payload_len_plus8(len);
    buf = FUN_003275e0(total);
    key = 0x3039;
    if (argc > 1) {
        if (GT_LOAD_P(GtHObject, args[1]) == 0)
            FUN_00257b7c(gt_save_str_004a9d5c);
        key = (u32)GT_LOAD_FN(GtFn_GtHObjectVtbl_to_int, GT_LOAD_P(const GtHObjectVtbl, GT_LOAD_P(GtHObject, args[1])->vtbl)->to_int)(GT_LOAD_P(GtHObject, args[1]));
    }

    ok = save_container_write_wrap((u8 *)buf, total, src, len, key);
    if (ok != 0) {
        FUN_00240d9c(&result_slot, buf, total, 1);
        if (out != (void *)&result_slot)
            FUN_00257ad8(out, result_slot);
        FUN_002579ec(&result_slot);
    }
}
