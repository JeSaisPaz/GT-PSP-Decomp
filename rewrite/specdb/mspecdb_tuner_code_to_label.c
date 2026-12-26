/* GT PSP EBOOT 0x0003a058 - Strip the tuner_ prefix from a tuner code string. */
/* gt-byte-format: gtdb */
#include "specdb.h"

void mspecdb_tuner_code_to_label(void *ret, s32 argc, void *argv)
{
    if (argc > 0) {
        u8 marker_prefix[4];
        u8 marker_input[4];
        u8 marker_sub[4];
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
            u32 input_len = spec_rd32((const u8 *)input - 0xc);
            void *sub GT_SLOT_INIT;
            if (input_len < prefix_len)
                specdb_panic("basic_string::substr");
            specdb_hstring_substr(&sub, &input, prefix_len, -1);
            specdb_ret_hstring_slot(ret, &sub);
            SPEC_VM_RELEASE_HSTRING(sub, marker_sub);
        } else {
            specdb_ret_hstring_slot(ret, &input);
        }
        SPEC_VM_RELEASE_HSTRING(input, marker_input);
        SPEC_VM_RELEASE_HSTRING(prefix, marker_prefix);
    }
}
