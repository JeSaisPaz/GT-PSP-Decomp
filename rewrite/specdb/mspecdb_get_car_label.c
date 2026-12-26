/* GT PSP EBOOT 0x00037bd8 - Return a car's full label, or "no such car". */
#include "specdb.h"

void mspecdb_get_car_label(void *ret, s32 argc, void *argv)
{
    if (argc > 0) {
        char buf[256];
        void *obj;
        u64 code;
        specdb_fill_car_label_buffer(buf);
        obj = GT_LOAD_P(void, ((GT_PTR32(void) *)argv)[0]);
        if (obj == NULL) {
            spec_vm_assert(s_HObject_00497d48);
            return;
        }
        code = SPEC_HV_TO_U64(obj);
        specdb_core_code_to_name((u32)code, (u32)(code >> 32), buf, 0x100);
        specdb_ret_string(ret, buf);
    }
}
