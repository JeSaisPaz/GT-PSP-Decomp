/* GT PSP EBOOT 0x0003a7cc - Return a course code value from a code or string argument. */
#include "specdb.h"

void mspecdb_get_course_code(void *ret, s32 argc, void *argv)
{
    if (argc > 0) {
        void *obj = GT_LOAD_P(void, ((GT_PTR32(void) *)argv)[0]);
        u32 type_id;
        u32 is_type;
        if (obj == NULL) {
            spec_vm_assert("HObject");
            return;
        }
        type_id = spec_vm_type_id();
        is_type = spec_vm_is_type(obj, type_id);
        obj = GT_LOAD_P(void, ((GT_PTR32(void) *)argv)[0]);
        if (!is_type) {
            u64 code = SPEC_HV_TO_U64(obj);
            specdb_ret_u64(ret, code);
        } else {
            u8 marker[4];
            void *hstr GT_SLOT_INIT;
            u64 code;
            SPEC_HV_GET_STRING(&hstr, obj);
            code = specdb_core_racecode_from_string(hstr);
            specdb_ret_u64(ret, code);
            SPEC_VM_RELEASE_HSTRING(hstr, marker);
        }
    }
}
