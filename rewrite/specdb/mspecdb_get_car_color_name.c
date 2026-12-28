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
#if GT_GUEST_LAYOUT
        (void)spec_car_spec_select_index(ctx, index);
#else
        /* A colour a car of a mod no longer has, after an update of the mod, is its first (the save keeps the number). */
        if (!spec_car_spec_select_index(ctx, index) && (u32)code >= 0x4000u)
            (void)spec_car_spec_select_index(ctx, 0);
#endif
        name = spec_car_spec_get_name_a(ctx);
        if (name == NULL)
            name = s_no_such_car_color_00498434;
#if !GT_GUEST_LAYOUT
        {
            /* A car of a mod that is not there is shown without a colour (runtime/mod/tables/garage_park.hpp). */
            u32 gt_native_garage(u32 op, const void *object, const void *in, u32 in_size, const void *vacant, void *out);
            u32 words[2] = {(u32)code, (u32)(code >> 32)};
            char missing[0x100];
            missing[0] = 0;
            gt_native_garage(6, 0, words, sizeof words, 0, missing);
            if (missing[0] != 0)
                name = " ";
        }
#endif
        specdb_ret_string(ret, name);
        spec_car_spec_dtor(ctx);
    }
}
