/* GT PSP EBOOT 0x0003a228 - Add the tuner_ prefix to a tuner label when missing. */
#include "specdb.h"

void mspecdb_tuner_label_to_code(void *ret, s32 argc, void *argv)
{
    if (argc > 0) {
        u8 marker_prefix[4];
        u8 marker_input[4];
        u8 marker_out[4];
        void *prefix GT_SLOT_INIT;
        void *input GT_SLOT_INIT;
        const char *prefix_text = "tuner_";
        u32 prefix_len;
        void *obj = GT_LOAD_P(void, ((GT_PTR32(void) *)argv)[0]);
        s32 cmp;
        spec_vm_hstring_from_cstr(&prefix, prefix_text, marker_prefix);
        if (obj == NULL) {
            spec_vm_assert("HObject");
            SPEC_VM_RELEASE_HSTRING(prefix, marker_prefix);
            return;
        }
        SPEC_HV_GET_STRING(&input, obj);
        prefix_len = gt_strlen((const char *)prefix);
        cmp = specdb_hstring_compare(&input, (const char *)prefix, 0, prefix_len);
        if (cmp == 0) {
            specdb_ret_hstring_slot(ret, &input);
        } else {
            void *joined GT_SLOT_INIT;
            specdb_hstring_concat(&joined, &prefix, &input);
            specdb_ret_hstring_slot(ret, &joined);
            SPEC_VM_RELEASE_HSTRING(joined, marker_out);
        }
        SPEC_VM_RELEASE_HSTRING(input, marker_input);
        SPEC_VM_RELEASE_HSTRING(prefix, marker_prefix);
    }
}
