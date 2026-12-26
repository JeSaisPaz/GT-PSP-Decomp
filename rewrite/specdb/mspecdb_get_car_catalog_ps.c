/* GT PSP EBOOT 0x000387ec - Format a car's catalogue power value. */
#include "specdb.h"

void mspecdb_get_car_catalog_ps(void *ret, s32 argc, void *argv)
{
    if (argc > 0) {
        char buf[128];
        u32 ctx[98];
        u64 code;
        u32 value;
        spec_car_spec_ctor(ctx);
        code = mspecdb_helper_37848((GT_PTR32(void) *)argv);
        spec_car_spec_bind_code(ctx, 0, (u32) code, (u32) (code >> 32));
        value = spec_car_spec_ps(ctx);
        if (value == 0) {
            buf[0] = '-';
            buf[1] = '\0';
        } else if (argc != 1) {
            void *obj = GT_LOAD_P(void, ((GT_PTR32(void) *)argv)[1]);
            u32 with_unit;
            if (obj == NULL) {
                spec_vm_assert(s_HObject_00497d48);
                return;
            }
            with_unit = SPEC_HV_TO_INT(obj);
            if (!with_unit)
                gt_snprintf(buf, 0x80, s_d_0049846c, (s32)value);
            else
                gt_snprintf(buf, 0x80, s_d_s_00498464, (s32)value,
                            spec_format_unit((void *)specdb_unit_table_0056550c));
        } else {
            gt_snprintf(buf, 0x80, s_d_s_00498464, (s32)value,
                        spec_format_unit((void *)specdb_unit_table_0056550c));
        }
        specdb_ret_string(ret, buf);
        spec_car_spec_dtor(ctx);
    }
}
