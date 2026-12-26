/* GT PSP EBOOT 0x0003cc7c - Return the high (table) part of a code. */
#include "specdb.h"

void mspecdb_extract_table_number(void *ret, s32 argc, void *argv)
{
    if (argc > 0) {
        void *obj = GT_LOAD_P(void, ((GT_PTR32(void) *)argv)[0]);
        u64 code;
        u32 value;
        if (obj == NULL) {
            spec_vm_assert("HObject");
            return;
        }
        code = SPEC_HV_TO_U64(obj);
        value = specdb_code_split_hi((u32)code, (u32)(code >> 32));
        specdb_ret_int2(ret, value);
    }
}
