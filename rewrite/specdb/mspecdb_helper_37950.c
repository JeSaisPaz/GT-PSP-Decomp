/* GT PSP EBOOT 0x00037950 - Convert a script object (number or string) to a course/race code. */
#include "specdb.h"

u64 mspecdb_helper_37950(GT_PTR32(void) *argv)
{
    u8 marker[4];
    void *obj = GT_LOAD_P(void, argv[0]);
    u32 type_id;
    u32 is_type;

    if (obj == NULL) {
        spec_vm_assert("HObject");
        return ~(u64)0;
    }
    type_id = spec_vm_type_id();
    is_type = spec_vm_is_type(obj, type_id);
    obj = GT_LOAD_P(void, argv[0]);
    if (!is_type) {
        volatile u64 value;
        value = SPEC_HV_TO_U64(obj);
        return value;
    }
    {
        void *hstr GT_SLOT_INIT;
        u64 code;
        SPEC_HV_GET_STRING(&hstr, obj);
        code = specdb_core_racecode_from_string(hstr);
        SPEC_VM_RELEASE_HSTRING(hstr, marker);
        return code;
    }
}
