/* GT PSP EBOOT 0x0003ab00 - Return a race label from a code or string argument. */
#include "specdb.h"

void mspecdb_get_race_label(void *ret, s32 argc, void *argv)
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
        if (!is_type) {
            char buf[128];
            u64 code;
            obj = GT_LOAD_P(void, ((GT_PTR32(void) *)argv)[0]);
            if (obj == NULL) {
                spec_vm_assert("HObject");
                return;
            }
            code = SPEC_HV_TO_U64(obj);
            gt_memset(buf, 0, 0x80);
            specdb_core_code_to_name((u32)code, (u32)(code >> 32), buf, 0x80);
            specdb_ret_string(ret, buf);
        } else if ((void *)argv != ret) {
            spec_vm_assign_ref(ret, obj);
        }
    }
}
