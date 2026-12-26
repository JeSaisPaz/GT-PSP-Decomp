/* GT PSP EBOOT 0x0003973c - Test a car variation flag mask. */
#include "specdb.h"

void mspecdb_get_car_variation_flag(void *ret, s32 argc, void *argv)
{
    if (argc > 1) {
        u32 ctx[98];
        void *obj;
        u64 code;
        u32 mask;
        s32 result;
        spec_car_spec_ctor(ctx);
        code = mspecdb_helper_37848((GT_PTR32(void) *)argv);
        spec_car_spec_bind_code(ctx, 0, (u32) code, (u32) (code >> 32));
        obj = GT_LOAD_P(void, ((GT_PTR32(void) *)argv)[1]);
        if (obj == NULL) {
            spec_vm_assert(s_HObject_00497d48);
            return;
        }
        mask = SPEC_HV_TO_INT(obj);
        result = spec_car_spec_find_flag(ctx, mask);
        specdb_ret_int(ret, (u32)result);
        spec_car_spec_dtor(ctx);
    }
}
