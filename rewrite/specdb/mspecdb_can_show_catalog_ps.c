/* GT PSP EBOOT 0x00038758 - Test whether a car has a displayable power value. */
#include "specdb.h"

void mspecdb_can_show_catalog_ps(void *ret, s32 argc, void *argv)
{
    if (argc > 0) {
        u32 ctx[98];
        u64 code;
        u32 value;
        spec_car_spec_ctor(ctx);
        code = mspecdb_helper_37848((GT_PTR32(void) *)argv);
        spec_car_spec_bind_code(ctx, 0, (u32) code, (u32) (code >> 32));
        value = spec_car_spec_ps(ctx);
        specdb_ret_int(ret, value != 0);
        spec_car_spec_dtor(ctx);
    }
}
