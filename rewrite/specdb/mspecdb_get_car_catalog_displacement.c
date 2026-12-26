/* GT PSP EBOOT 0x00039494 - Format a car's catalogue displacement. */
#include "specdb.h"

void mspecdb_get_car_catalog_displacement(void *ret, s32 argc, void *argv)
{
    if (argc > 0) {
        char buf[128];
        u32 ctx[98];
        u64 code;
        const char *value;
        spec_car_spec_ctor(ctx);
        code = mspecdb_helper_37848((GT_PTR32(void) *)argv);
        spec_car_spec_bind_code(ctx, 0, (u32) code, (u32) (code >> 32));
        value = spec_car_spec_get_name_d(ctx);
        if (gt_strcmp(value, s_minus_00498460) == 0) {
            buf[0] = '-';
            buf[1] = '-';
            buf[2] = '-';
            buf[3] = '\0';
        } else {
            u32 stripped = 0;
            if (argc != 1) {
                void *obj = GT_LOAD_P(void, ((GT_PTR32(void) *)argv)[1]);
                u32 flag;
                if (obj == NULL) {
                    spec_vm_assert(s_HObject_00497d48);
                    return;
                }
                flag = SPEC_HV_TO_INT(obj);
                if (!flag) {
                    const char *p = gt_strstr(value, s_cc_0049848c);
                    if (p != NULL) {
                        u32 len = (u32)(p - value);
                        (void)gt_strncpy(buf, value, len);
                        buf[len] = '\0';
                        stripped = 1;
                    }
                }
            }
            if (!stripped)
                gt_snprintf(buf, 0x80, s_s_00498478, value);
        }
        specdb_ret_string(ret, buf);
        spec_car_spec_dtor(ctx);
    }
}
