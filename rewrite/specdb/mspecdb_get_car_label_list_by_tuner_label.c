/* GT PSP EBOOT 0x0003bb1c - Filter car label array elements by a matching tuner label. */
/* gt-byte-format: gtdb */
#include "specdb.h"

void mspecdb_get_car_label_list_by_tuner_label(void *ret, s32 argc, void *argv)
{
    if (argc > 1) {
        void *src = GT_LOAD_P(void, ((GT_PTR32(void) *)argv)[0]);
        void *target_obj = GT_LOAD_P(void, ((GT_PTR32(void) *)argv)[1]);
        u32 count;
        u8 marker[4];
        void *target GT_SLOT_INIT;
        void *out GT_SLOT_INIT;
        u32 i;

        if (src == NULL) {
            spec_vm_assert("HObject");
            return;
        }
        count = SPEC_HV_ARRAY_COUNT(src);
        if (target_obj == NULL) {
            spec_vm_assert("HObject");
            return;
        }
        SPEC_HV_GET_STRING(&target, target_obj);
        spec_vm_array_empty(&out);
        for (i = 0; i < count; i++) {
            void *elem = NULL;
            const char *name;
            u8 marker_name[4];
            void *hstr GT_SLOT_INIT;
            u32 tlen;
            u32 nlen;
            u32 minlen;

            SPEC_HV_ARRAY_GET(&elem, src, i);
            if (elem == NULL) {
                spec_vm_assert("HObject");
                continue;
            }
            name = mspecdb_helper_377f8(1, (GT_PTR32(void) *)&elem);
            spec_vm_hstring_from_cstr(&hstr, name, marker_name);
            tlen = spec_rd32((const u8 *)target - 0xc);
            nlen = spec_rd32((const u8 *)hstr - 0xc);
            minlen = tlen <= nlen ? tlen : nlen;
            if (gt_memcmp(target, hstr, minlen) == 0 && tlen == nlen)
                specdb_array_push(out, &elem);
            SPEC_VM_RELEASE_HSTRING(hstr, marker_name);
            spec_vm_release_ref(&elem);
        }
        spec_vm_assign_ref(ret, out);
        spec_vm_release_ref(&out);
        SPEC_VM_RELEASE_HSTRING(target, marker);
    }
}
