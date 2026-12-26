/* GT PSP EBOOT 0x00038b34 - Format a car's catalogue torque value. */
#include "specdb.h"

void mspecdb_get_car_catalog_tq(void *ret, s32 argc, void *argv)
{
    if (argc > 0) {
        char buf[128];
        u32 ctx[98];
        u64 code;
        u32 value;
        spec_car_spec_ctor(ctx);
        code = mspecdb_helper_37848((GT_PTR32(void) *)argv);
        spec_car_spec_bind_code(ctx, 0, (u32) code, (u32) (code >> 32));
        value = spec_car_spec_tq(ctx);
        if (value == 0) {
            buf[0] = '-';
            buf[1] = '-';
            buf[2] = '-';
            buf[3] = '\0';
        } else {
            specdb_format_int_2ba514(value, 0, 2, buf, 0x80);
            if (argc != 1) {
                void *obj = GT_LOAD_P(void, ((GT_PTR32(void) *)argv)[1]);
                u32 with_unit;
                if (obj == NULL) {
                    spec_vm_assert(s_HObject_00497d48);
                    return;
                }
                with_unit = SPEC_HV_TO_INT(obj);
                if (with_unit == 1) {
                    const char *unit = spec_format_unit_c((void *)specdb_unit_table_0056550c);
                    gt_snprintf(buf, 0x80, s_s_s_00498470, buf, unit);
                }
            }
        }
        specdb_ret_string(ret, buf);
        spec_car_spec_dtor(ctx);
    }
}
