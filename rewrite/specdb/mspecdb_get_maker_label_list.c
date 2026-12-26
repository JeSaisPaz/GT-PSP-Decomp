/* GT PSP EBOOT 0x0003bf50 - Return the array of maker label strings. */
/* gt-byte-format: gtdb */
#include "specdb.h"

u32 mspecdb_get_maker_label_list(void *ret, s32 argc, void *argv)
{
    u32 count = 0;
    const u8 *table;
    void *arr GT_SLOT_INIT;
    u32 i;

    (void)argc;
    (void)argv;
    table = (const u8 *)specdb_maker_table(&count);
    spec_vm_array_create(&arr, count);
    for (i = 0; i < count; i++) {
        const char *name = specdb_maker_name_from_id(spec_rd32(table + i * 8));
        u8 marker[4];
        void *hstr GT_SLOT_INIT;
        void *strobj GT_SLOT_INIT;
        u8 *elems = (u8 *)spec_ptr_read((const u8 *)arr + 0x14);
        spec_vm_hstring_from_cstr(&hstr, name, marker);
        spec_vm_string_object(&strobj, &hstr);
        spec_vm_assign_ref(elems + i * sizeof(GT_PTR32(void)), strobj);
        spec_vm_release_ref(&strobj);
        SPEC_VM_RELEASE_HSTRING(hstr, marker);
    }
    spec_vm_assign_ref(ret, arr);
    return spec_vm_release_ref(&arr);
}
