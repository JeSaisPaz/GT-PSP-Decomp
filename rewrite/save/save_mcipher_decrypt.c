/* GT PSP EBOOT 0x0023FF60 - MCipher.decrypt script native. */
#include "save.h"

void save_mcipher_decrypt(void *out, s32 argc, GT_PTR32(GtHObject) *args)
{
    void *blob_slot = 0;
    GtSaveMBlob *blob;
    const u8 *src;
    u32 len;
    u32 payload_len;
    void *buf;
    u32 key;
    s32 ok;
    void *result_slot = 0;

    if (argc <= 0)
        return;

    FUN_00240ccc(&blob_slot);
    blob = (GtSaveMBlob *)blob_slot;
    if (blob == 0)
        FUN_00257b7c(gt_save_str_004a9d64);

    if (GT_LOAD_P(GtHObject, args[0]) == 0)
        FUN_00257b7c(gt_save_str_004a9d5c);
    src = GT_LOAD_FN(GtFn_GtHObjectVtbl_data, GT_LOAD_P(const GtHObjectVtbl, GT_LOAD_P(GtHObject, args[0])->vtbl)->data)(GT_LOAD_P(GtHObject, args[0]), 0);
    if (GT_LOAD_P(GtHObject, args[0]) == 0)
        FUN_00257b7c(gt_save_str_004a9d5c);
    len = GT_LOAD_FN(GtFn_GtHObjectVtbl_size, GT_LOAD_P(const GtHObjectVtbl, GT_LOAD_P(GtHObject, args[0])->vtbl)->size)(GT_LOAD_P(GtHObject, args[0]));
    GT_LOAD_FN(GtFn_GtHObjectVtbl_set_data, GT_LOAD_P(const GtHObjectVtbl, blob->vtbl)->set_data)((GtHObject *)blob, 0, src, len);

    payload_len = save_payload_len_minus8(blob->size);
    buf = FUN_003275e0(payload_len);
    key = 0x3039;
    if (argc > 1) {
        if (GT_LOAD_P(GtHObject, args[1]) == 0)
            FUN_00257b7c(gt_save_str_004a9d5c);
        key = (u32)GT_LOAD_FN(GtFn_GtHObjectVtbl_to_int, GT_LOAD_P(const GtHObjectVtbl, GT_LOAD_P(GtHObject, args[1])->vtbl)->to_int)(GT_LOAD_P(GtHObject, args[1]));
    }

    ok = save_container_read_wrap((u8 *)buf, payload_len, GT_LOAD_P(u8, blob->data), blob->size, key);
    if (ok != 0) {
        FUN_00240d9c(&result_slot, buf, payload_len, 1);
        if (out != (void *)&result_slot)
            FUN_00257ad8(out, result_slot);
        FUN_002579ec(&result_slot);
    }
    FUN_002579ec(&blob_slot);
}
