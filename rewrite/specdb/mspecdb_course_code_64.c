/* GT PSP EBOOT 0x0003a924 - Convert a numeric course argument into a code object. */
#include "specdb.h"

void mspecdb_course_code_64(void *ret, s32 argc, void *argv)
{
    if (argc > 0) {
        void *obj = GT_LOAD_P(void, ((GT_PTR32(void) *)argv)[0]);
        u32 value;
        u64 code;
        if (obj == NULL) {
            spec_vm_assert(s_HObject_00497d48);
            return;
        }
        value = SPEC_HV_TO_INT(obj);
        code = specdb_course_code_pack(value);
        specdb_ret_u64(ret, code);
    }
}
