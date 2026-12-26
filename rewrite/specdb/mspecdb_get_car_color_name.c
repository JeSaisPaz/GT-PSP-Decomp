/* GT PSP EBOOT 0x00038390 - Return a car colour name, or "no such car color". */
#include "specdb.h"

void mspecdb_get_car_color_name(void *ret, s32 argc, void *argv)
{
    if (argc > 1) {
        u32 ctx[98];
        void *obj;
        u64 code;
        u32 index;
        const char *name;
        spec_car_spec_ctor(ctx);
        code = mspecdb_helper_37848((GT_PTR32(void) *)argv);
        spec_car_spec_bind_code(ctx, 0, (u32) code, (u32) (code >> 32));
        obj = GT_LOAD_P(void, ((GT_PTR32(void) *)argv)[1]);
        if (obj == NULL) {
            spec_vm_assert(s_HObject_00497d48);
            return;
        }
        index = SPEC_HV_TO_INT(obj);
        (void)spec_car_spec_select_index(ctx, index);
        name = spec_car_spec_get_name_a(ctx);
        if (name == NULL)
            name = s_no_such_car_color_00498434;
        specdb_ret_string(ret, name);
        spec_car_spec_dtor(ctx);
    }
}
