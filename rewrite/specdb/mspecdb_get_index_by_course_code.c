/* GT PSP EBOOT 0x00039c54 - Resolve a course code value to its index. */
#include "specdb.h"

void mspecdb_get_index_by_course_code(void *ret, s32 argc, void *argv)
{
    if (argc > 0) {
        void *obj = GT_LOAD_P(void, ((GT_PTR32(void) *)argv)[0]);
        u64 code;
        if (obj == NULL) {
            spec_vm_assert("HObject");
            return;
        }
        code = SPEC_HV_TO_U64(obj);
        specdb_ret_int(ret, specdb_course_code_from_cstr((u32)code, (u32)(code >> 32)));
    }
}
