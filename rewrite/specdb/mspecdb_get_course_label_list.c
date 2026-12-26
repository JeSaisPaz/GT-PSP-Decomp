/* GT PSP EBOOT 0x0003a3e0 - Return the array of all course labels. */
#include "specdb.h"

u32 mspecdb_get_course_label_list(void *ret, s32 argc, void *argv)
{
    char buf[64];
    void *arr GT_SLOT_INIT;
    u32 count;
    u32 i;

    (void)argc;
    (void)argv;
    count = specdb_core_count_table34();
    spec_vm_array_create(&arr, count);
    for (i = 0; i < count; i++) {
        if (specdb_course_label_format(i, buf, 0x40) >= 0) {
            u8 marker[4];
            void *hstr GT_SLOT_INIT;
            void *strobj GT_SLOT_INIT;
            u8 *elems;
            spec_vm_hstring_from_cstr(&hstr, buf, marker);
            spec_vm_string_object(&strobj, &hstr);
            elems = (u8 *)spec_ptr_read((const u8 *)arr + 0x14);
            spec_vm_assign_ref(elems + i * sizeof(GT_PTR32(void)), strobj);
            spec_vm_release_ref(&strobj);
            SPEC_VM_RELEASE_HSTRING(hstr, marker);
        }
    }
    spec_vm_assign_ref(ret, arr);
    return spec_vm_release_ref(&arr);
}
