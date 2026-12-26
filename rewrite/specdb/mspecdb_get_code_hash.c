/* GT PSP EBOOT 0x0003c7d0 - Hash an argument's 0x40 field. */
#include "specdb.h"

void mspecdb_get_code_hash(void *ret, s32 argc, void *argv)
{
    if (argc > 0) {
        void *obj = GT_LOAD_P(void, ((GT_PTR32(void) *)argv)[0]);
        u32 value;
        u32 hash;
        if (obj == NULL) {
            spec_vm_assert("HObject");
            return;
        }
        value = SPEC_HV_FIELD_40(obj);
        hash = specdb_crc32(0, &value, 4);
        specdb_ret_int(ret, hash);
    }
}
