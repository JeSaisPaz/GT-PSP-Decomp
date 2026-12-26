/* GT PSP EBOOT 0x00039648 - Return a car's model code string. */
#include "specdb.h"

void mspecdb_get_car_model_code(void *ret, s32 argc, void *argv)
{
    if (argc > 0) {
        u32 ctx[98];
        u64 code;
        const char *text;
        spec_car_spec_ctor(ctx);
        code = mspecdb_helper_37848((GT_PTR32(void) *)argv);
        spec_car_spec_bind_code(ctx, 0, (u32) code, (u32) (code >> 32));
        text = spec_car_spec_get_code(ctx);
        specdb_ret_string(ret, text);
        spec_car_spec_dtor(ctx);
    }
}
