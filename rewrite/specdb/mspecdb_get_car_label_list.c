/* GT PSP EBOOT 0x0003b9a8 - Return the array of all car labels. */
#include "specdb.h"

u32 mspecdb_get_car_label_list(void *ret, s32 argc, void *argv)
{
    char buf[64];
    void *arr GT_SLOT_INIT;
    u32 count;
    u32 i;

    (void)argc;
    (void)argv;
    count = specdb_core_count_table0();
    spec_vm_array_empty(&arr);
    for (i = 0; i < count; i++) {
        if (specdb_core_format_by_index(i, buf, 0x40) >= 0) {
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
    return spec_vm_release_ref(&arr);
}
