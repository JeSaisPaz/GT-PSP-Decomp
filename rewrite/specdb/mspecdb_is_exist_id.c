/* GT PSP EBOOT 0x00037b54 - Test whether a car id exists in SpecDB. */
#include "specdb.h"

void mspecdb_is_exist_id(void *ret, s32 argc, void *argv)
{
    if (argc > 0) {
        void *obj = GT_LOAD_P(void, ((GT_PTR32(void) *)argv)[0]);
        u64 code;
        if (obj == NULL) {
            spec_vm_assert("HObject");
            return;
        }
        code = SPEC_HV_TO_U64(obj);
        specdb_ret_int(ret, specdb_core_exists_code((u32)code, (u32)(code >> 32)));
    }
}
