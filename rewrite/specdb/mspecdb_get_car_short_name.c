/* GT PSP EBOOT 0x000381c8 - Return a car's short StrDB label. */
#include "specdb.h"

void mspecdb_get_car_short_name(void *ret, s32 argc, void *argv)
{
    if (argc > 0) {
        char buf[256];
        void *obj;
        u64 code;
        specdb_fill_car_label_buffer(buf);
        (void)mspecdb_helper_37848((GT_PTR32(void) *)argv);
        obj = GT_LOAD_P(void, ((GT_PTR32(void) *)argv)[0]);
        if (obj == NULL) {
            spec_vm_assert(s_HObject_00497d48);
            return;
        }
        code = SPEC_HV_TO_U64(obj);
        specdb_core_code_strdb_short((u32)code, (u32)(code >> 32), buf, 0x100);
        specdb_ret_string(ret, buf);
    }
}
