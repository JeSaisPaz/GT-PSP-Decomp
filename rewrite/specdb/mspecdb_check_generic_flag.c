/* GT PSP EBOOT 0x0003c85c - Test a generic-car copy-disable flag against a SpecDB label. */
#include "specdb.h"

void mspecdb_check_generic_flag(void *ret, s32 argc, void *argv)
{
    if (argc >= 2) {
        u8 marker[4];
        void *obj0 = GT_LOAD_P(void, ((GT_PTR32(void) *)argv)[0]);
        void *obj1 = GT_LOAD_P(void, ((GT_PTR32(void) *)argv)[1]);
        void *key GT_SLOT_INIT;
        u32 type1;
        u32 type2;
        u32 is_type;
        u32 result;

        if (obj0 == NULL) {
            spec_vm_assert(s_HObject_00497d48);
            return;
        }
        SPEC_HV_GET_STRING(&key, obj0);
        if (obj1 == NULL) {
            spec_vm_assert(s_HObject_00497d48);
            SPEC_VM_RELEASE_HSTRING(key, marker);
            return;
        }
        type1 = spec_vm_static_type_a();
        is_type = spec_vm_is_type(obj1, type1);
        if (!is_type) {
            type2 = spec_vm_static_type_b();
            is_type = spec_vm_is_type(obj1, type2);
        }
        if (!is_type) {
            u32 flag;
            obj1 = GT_LOAD_P(void, ((GT_PTR32(void) *)argv)[1]);
            if (obj1 == NULL) {
                spec_vm_assert(s_HObject_00497d48);
                SPEC_VM_RELEASE_HSTRING(key, marker);
                return;
            }
            flag = SPEC_HV_TO_INT(obj1);
            result = specdb_can_copy_disable(key, flag);
        } else {
            u64 code;
            obj1 = GT_LOAD_P(void, ((GT_PTR32(void) *)argv)[1]);
            if (obj1 == NULL) {
                spec_vm_assert(s_HObject_00497d48);
                SPEC_VM_RELEASE_HSTRING(key, marker);
                return;
            }
            code = SPEC_HV_TO_U64(obj1);
            result = specdb_disable_flag_from_code(key, code);
        }
        specdb_ret_bool(ret, result);
        SPEC_VM_RELEASE_HSTRING(key, marker);
    }
}
