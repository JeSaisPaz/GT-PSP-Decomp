/* GT PSP EBOOT 0x000376d4 - Parse an HObject argument into the two SpecDB code outputs. */
#include "specdb.h"

void mspecdb_initialize_impl(s32 argc, GT_PTR32(void) *argv, void *out1, void *out2)
{
    u8 marker[4];

    if (argc > 0) {
        void *obj = GT_LOAD_P(void, argv[0]);
        u32 type_id = spec_vm_type_id();
        u32 is_type;
        if (obj == NULL) {
            spec_vm_assert("HObject");
            return;
        }
        is_type = spec_vm_is_type(obj, type_id);
        obj = GT_LOAD_P(void, argv[0]);
        if (!is_type) {
            u64 code = SPEC_HV_TO_U64(obj);
            specdb_core_parse_code64((u32)code, (u32)(code >> 32), out1, out2);
        } else {
            void *hstr GT_SLOT_INIT;
            SPEC_HV_GET_STRING(&hstr, obj);
            specdb_core_parse_hstring(hstr, out1, out2);
            SPEC_VM_RELEASE_HSTRING(hstr, marker);
        }
    }
}
