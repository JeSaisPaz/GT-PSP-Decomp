/* GT PSP EBOOT 0x000385bc - Return a car drivetrain label. */
#include "specdb.h"

void mspecdb_get_car_drivetrain(void *ret, s32 argc, void *argv)
{
    if (argc > 0) {
        u32 ctx[98];
        u64 code;
        u32 variation;
        spec_car_spec_ctor(ctx);
        code = mspecdb_helper_37848((GT_PTR32(void) *)argv);
        spec_car_spec_bind_code(ctx, 0, (u32) code, (u32) (code >> 32));
        if (!spec_car_spec_has_variation(ctx)) {
            specdb_ret_string(ret, s_dashes_0049845c);
        } else {
            variation = spec_car_spec_variation(ctx);
            specdb_ret_string(ret, GT_LOAD_P(const char, specdb_car_drivetrain_names_0048432c[variation]));
        }
        spec_car_spec_dtor(ctx);
    }
}
