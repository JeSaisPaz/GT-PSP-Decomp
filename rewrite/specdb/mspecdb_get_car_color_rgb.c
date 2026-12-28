/* GT PSP EBOOT 0x000384b4 - Return a car colour as a float RGBA object. */
#include "specdb.h"

void mspecdb_get_car_color_rgb(void *ret, s32 argc, void *argv)
{
    if (argc > 1) {
        u32 ctx[98];
        __attribute__((aligned(16))) u32 rgba[5];
        void *obj;
        void *outobj GT_SLOT_INIT;
        u64 code;
        u32 index;
        u32 color;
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
        color = spec_car_spec_get_prop(ctx);
        rgba[0] = 0x3f800000u;
        rgba[1] = 0x3f800000u;
        rgba[2] = 0x3f800000u;
        rgba[3] = 0x3f800000u;
        rgba[4] = 0xffffffffu;
        spec_rgba_from_color(rgba, color | 0xff000000u);
        spec_vec_object(&outobj, rgba);
        spec_vm_assign_ref(ret, outobj);
        spec_vm_release_ref(&outobj);
        spec_car_spec_dtor(ctx);
    }
}
