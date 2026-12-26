/* GT PSP EBOOT 0x0003d4ac - Return car labels belonging to a tuner label. */
#include "specdb.h"

void mspecdb_get_tuner_car_label_list(void *ret, s32 argc, void *argv)
{
    if (argc > 0) {
        char buf[64];
        u8 marker[4];
        void *target_obj = GT_LOAD_P(void, ((GT_PTR32(void) *)argv)[0]);
        void *target GT_SLOT_INIT;
        void *arr GT_SLOT_INIT;
        u32 count;
        u32 matches = 0;
        u32 i;

        if (target_obj == NULL) {
            spec_vm_assert("HObject");
            return;
        }
        SPEC_HV_GET_STRING(&target, target_obj);
        count = specdb_core_count_table0();
        spec_vm_array_create(&arr, count);
        for (i = 0; i < count; i++) {
            if (specdb_core_format_by_index(i, buf, 0x40) >= 0) {
                u64 code = specdb_core_code_from_string(buf);
                void *tmp GT_SLOT_INIT;
                const char *tuner;
                spec_vm_int64_object(&tmp, code);
                tuner = mspecdb_helper_377f8(1, (GT_PTR32(void) *)&tmp);
                if (gt_strcmp((const char *)target, tuner) == 0) {
                    u8 marker2[4];
                    void *hstr GT_SLOT_INIT;
                    void *strobj GT_SLOT_INIT;
                    u8 *elems = (u8 *)spec_ptr_read((const u8 *)arr + 0x14);
                    spec_vm_hstring_from_cstr(&hstr, buf, marker2);
                    spec_vm_string_object(&strobj, &hstr);
                    spec_vm_assign_ref(elems + matches * sizeof(GT_PTR32(void)), strobj);
                    spec_vm_release_ref(&strobj);
                    SPEC_VM_RELEASE_HSTRING(hstr, marker2);
                    matches++;
                }
                spec_vm_release_ref(&tmp);
            }
        }
        {
            void *def GT_SLOT_INIT;
            u8 *elems = (u8 *)spec_ptr_read((const u8 *)arr + 0x14);
            void *end = spec_ptr_read((const u8 *)arr + 0x18);
            u32 oldlen = (u32)((u8 *)end - elems) / (u32)sizeof(GT_PTR32(void));
            spec_vm_default_object(&def);
            if (matches < oldlen)
                spec_vector_erase_range((u8 *)arr + 0x14, elems + matches * sizeof(GT_PTR32(void)), end);
            else
                spec_vector_fill_insert((u8 *)arr + 0x14, end, matches - oldlen, &def);
            spec_vm_release_ref(&def);
        }
        spec_vm_assign_ref(ret, arr);
        spec_vm_release_ref(&arr);
        SPEC_VM_RELEASE_HSTRING(target, marker);
    }
}
