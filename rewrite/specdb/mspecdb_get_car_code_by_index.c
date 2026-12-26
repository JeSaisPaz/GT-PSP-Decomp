/* GT PSP EBOOT 0x00037fe8 - Return a car code object for a label index. */
#include "specdb.h"

void mspecdb_get_car_code_by_index(void *ret, s32 argc, void *argv)
{
    if (argc > 0) {
        char buf[256];
        void *obj;
        u32 index;
        specdb_fill_car_label_buffer(buf);
        obj = GT_LOAD_P(void, ((GT_PTR32(void) *)argv)[0]);
        if (obj == NULL) {
            spec_vm_assert(s_HObject_00497d48);
            return;
        }
        index = SPEC_HV_TO_INDEX(obj);
        specdb_core_format_by_index(index, buf, 0x100);
        u64 code = specdb_core_code_from_string(buf);
        specdb_ret_u64(ret, code);
    }
}
