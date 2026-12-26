/* GT PSP EBOOT 0x00039b94 - Return the car label index for a car code. */
#include "specdb.h"

void mspecdb_get_index_by_car_code(void *ret, s32 argc, void *argv)
{
    if (argc > 0) {
        char buf[256];
        void *obj;
        u64 code;
        u32 index;
        buf[0] = '\0';
        gt_memset(buf + 1, 0, 0xff);
        obj = GT_LOAD_P(void, ((GT_PTR32(void) *)argv)[0]);
        if (obj == NULL) {
            spec_vm_assert("HObject");
            return;
        }
        code = SPEC_HV_TO_U64(obj);
        specdb_core_code_to_name((u32)code, (u32)(code >> 32), buf, 0x100);
        index = specdb_car_label_lookup(buf);
        specdb_ret_int(ret, index);
    }
}
