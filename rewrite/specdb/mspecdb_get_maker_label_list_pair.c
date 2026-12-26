/* GT PSP EBOOT 0x0003c0b4 - Return maker [label, id] pair objects. */
/* gt-byte-format: gtdb */
#include "specdb.h"

u32 mspecdb_get_maker_label_list_pair(void *ret, s32 argc, void *argv)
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
        u32 id = spec_rd32(table + i * 8);
        const char *name = specdb_maker_name_from_id(id);
        u8 marker[4];
        void *hstr GT_SLOT_INIT;
        void *strobj GT_SLOT_INIT;
        void *pair GT_SLOT_INIT;
        u8 *elem;

        spec_vm_array_create(&pair, 2);
        elem = (u8 *)spec_ptr_read((const u8 *)pair + 0x14);
        spec_vm_hstring_from_cstr(&hstr, name, marker);
        spec_vm_string_object(&strobj, &hstr);
        spec_vm_assign_ref(elem, strobj);
        spec_vm_release_ref(&strobj);
        SPEC_VM_RELEASE_HSTRING(hstr, marker);
        {
            void *tmp GT_SLOT_INIT;
            spec_vm_int_object(&tmp, id);
            spec_vm_assign_ref(elem + sizeof(GT_PTR32(void)), tmp);
            spec_vm_release_ref(&tmp);
        }
        {
            u8 *outer = (u8 *)spec_ptr_read((const u8 *)arr + 0x14);
            spec_vm_assign_ref(outer + i * sizeof(GT_PTR32(void)), pair);
        }
        spec_vm_release_ref(&pair);
    }
    spec_vm_assign_ref(ret, arr);
    return spec_vm_release_ref(&arr);
}
