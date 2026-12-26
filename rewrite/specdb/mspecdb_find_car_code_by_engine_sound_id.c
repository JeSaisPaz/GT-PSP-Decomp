/* GT PSP EBOOT 0x0003bd7c - Return car labels whose engine-sound id matches. */
#include "specdb.h"

void mspecdb_find_car_code_by_engine_sound_id(void *ret, s32 argc, void *argv)
{
    if (argc > 0) {
        char buf[128];
        u32 ctx[98];
        void *arr GT_SLOT_INIT;
        void *obj = GT_LOAD_P(void, ((GT_PTR32(void) *)argv)[0]);
        u32 target;
        u32 count;
        u32 i;

        spec_vm_array_empty(&arr);
        spec_car_spec_ctor(ctx);
        if (obj == NULL) {
            spec_vm_assert("HObject");
            spec_car_spec_dtor(ctx);
            spec_vm_release_ref(&arr);
            return;
        }
        target = SPEC_HV_TO_INT(obj);
        count = specdb_core_count_table0();
        for (i = 0; i < count; i++) {
            specdb_core_format_by_index(i, buf, 0x80);
            spec_car_spec_bind_label(ctx, buf);
            if (spec_car_spec_label_value(ctx) == target) {
                u8 marker[4];
                void *hstr GT_SLOT_INIT;
                void *strobj GT_SLOT_INIT;
                spec_vm_hstring_from_cstr(&hstr, buf, marker);
                spec_vm_string_object(&strobj, &hstr);
                specdb_array_push(arr, &strobj);
                spec_vm_release_ref(&strobj);
                SPEC_VM_RELEASE_HSTRING(hstr, marker);
            }
        }
        spec_vm_assign_ref(ret, arr);
        spec_car_spec_dtor(ctx);
        spec_vm_release_ref(&arr);
    }
}
