/* GT PSP EBOOT 0x0003cd84 - Count car labels belonging to a tuner label. */
#include "specdb.h"

void mspecdb_get_tuner_car_label_count(void *ret, s32 argc, void *argv)
{
    if (argc > 0) {
        char buf[64];
        u8 marker[4];
        void *obj = GT_LOAD_P(void, ((GT_PTR32(void) *)argv)[0]);
        void *target GT_SLOT_INIT;
        void *arr GT_SLOT_INIT;
        u32 count;
        u32 matches = 0;
        u32 i;

        if (obj == NULL) {
            spec_vm_assert("HObject");
            return;
        }
        SPEC_HV_GET_STRING(&target, obj);
        count = specdb_core_count_table0();
        spec_vm_array_create(&arr, count);
        for (i = 0; i < count; i++) {
            if (specdb_core_format_by_index(i, buf, 0x40) >= 0) {
                u64 code = specdb_core_code_from_string(buf);
                void *tmp GT_SLOT_INIT;
                const char *name;
                spec_vm_int64_object(&tmp, code);
                name = mspecdb_helper_377f8(1, (GT_PTR32(void) *)&tmp);
                if (gt_strcmp((const char *)target, name) == 0)
                    matches++;
                spec_vm_release_ref(&tmp);
            }
        }
        specdb_ret_int(ret, matches);
        spec_vm_release_ref(&arr);
        SPEC_VM_RELEASE_HSTRING(target, marker);
    }
}
