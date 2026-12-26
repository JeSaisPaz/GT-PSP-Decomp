/* GT PSP EBOOT 0x000382fc - Return a car variation index. */
#include "specdb.h"

void mspecdb_get_car_variation(void *ret, s32 argc, void *argv)
{
    if (argc > 0) {
        u32 ctx[98];
        u64 code;
        spec_car_spec_ctor(ctx);
        code = mspecdb_helper_37848((GT_PTR32(void) *)argv);
        spec_car_spec_bind_code(ctx, 0, (u32) code, (u32) (code >> 32));
        specdb_ret_int(ret, spec_car_spec_count(ctx));
        spec_car_spec_dtor(ctx);
    }
}
