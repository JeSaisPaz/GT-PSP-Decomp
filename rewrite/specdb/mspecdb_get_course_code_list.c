/* GT PSP EBOOT 0x0003a6b0 - Return the array of all course code values. */
#include "specdb.h"

u32 mspecdb_get_course_code_list(void *ret, s32 argc, void *argv)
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
            u64 code;
            void *tmp GT_SLOT_INIT;
            u8 *elems;
            code = specdb_core_racecode_from_string(buf);
            spec_vm_int64_object(&tmp, code);
            elems = (u8 *)spec_ptr_read((const u8 *)arr + 0x14);
            spec_vm_assign_ref(elems + i * sizeof(GT_PTR32(void)), tmp);
            spec_vm_release_ref(&tmp);
        }
    }
    spec_vm_assign_ref(ret, arr);
    return spec_vm_release_ref(&arr);
}
