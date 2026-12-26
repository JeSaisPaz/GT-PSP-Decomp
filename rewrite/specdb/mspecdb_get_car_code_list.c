/* GT PSP EBOOT 0x00037e74 - Return the list of all car code objects. */
#include "specdb.h"

u32 mspecdb_get_car_code_list(void *ret, s32 argc, void *argv)
{
    char buf[64];
    void *arr GT_SLOT_INIT;
    u32 count;
    u32 i;

    (void)argc;
    (void)argv;
    count = specdb_core_count_table0();
    spec_vm_array_create(&arr, count);
    for (i = 0; i < count; i++) {
        if (specdb_core_format_by_index(i, buf, 0x40) >= 0) {
            void *tmp GT_SLOT_INIT;
            u8 *elems;
            u64 code;
            code = specdb_core_code_from_string(buf);
            spec_vm_int64_object(&tmp, code);
            elems = (u8 *)spec_ptr_read((const u8 *)arr + 0x14);
            spec_vm_assign_ref(elems + i * sizeof(GT_PTR32(void)), tmp);
            spec_vm_release_ref(&tmp);
        }
    }
    spec_vm_assign_ref(ret, arr);
    return spec_vm_release_ref(&arr);
}
