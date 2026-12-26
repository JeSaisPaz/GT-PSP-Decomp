/* GT PSP EBOOT 0x00038cc8 - Format a car's catalogue torque rpm label. */
#include "specdb.h"

void mspecdb_get_car_catalog_tq_rpm(void *ret, s32 argc, void *argv)
{
    if (argc > 0) {
        char buf[128];
        u32 ctx[98];
        u64 code;
        const char *name;
        spec_car_spec_ctor(ctx);
        code = mspecdb_helper_37848((GT_PTR32(void) *)argv);
        spec_car_spec_bind_code(ctx, 0, (u32) code, (u32) (code >> 32));
        name = spec_car_spec_get_name_c(ctx);
        if (gt_strcmp(name, s_minus_00498460) == 0) {
            buf[0] = '-';
            buf[1] = '-';
            buf[2] = '-';
            buf[3] = '\0';
        } else if (argc != 1) {
            void *obj = GT_LOAD_P(void, ((GT_PTR32(void) *)argv)[1]);
            u32 with_unit;
            if (obj == NULL) {
                spec_vm_assert(s_HObject_00497d48);
                return;
            }
            with_unit = SPEC_HV_TO_INT(obj);
            if (!with_unit)
                gt_snprintf(buf, 0x80, s_s_00498478, name);
            else
                gt_snprintf(buf, 0x80, s_s_s_00498470, name,
                            spec_format_unit_b((void *)specdb_unit_table_0056550c));
        } else {
            gt_snprintf(buf, 0x80, s_s_s_00498470, name,
                        spec_format_unit_b((void *)specdb_unit_table_0056550c));
        }
        specdb_ret_string(ret, buf);
        spec_car_spec_dtor(ctx);
    }
}
