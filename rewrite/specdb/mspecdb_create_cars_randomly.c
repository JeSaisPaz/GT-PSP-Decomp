/* GT PSP EBOOT 0x0003ad54 - Select a random set of car codes from a script array. */
/* gt-byte-format: gtdb */
#include "specdb.h"

void mspecdb_create_cars_randomly(void *ret, s32 argc, void *argv)
{
    if (argc > 1) {
        void *second_arg = GT_LOAD_P(void, ((GT_PTR32(void) *)argv)[1]);
        void *src;
        void *outarr GT_SLOT_INIT;
        u64 *pairs;
        u64 *out64;
        u32 *out32;
        u32 requested;
        u32 input_count;
        u32 accepted = 0;
        u32 i;
        u32 ok;

        if (second_arg == NULL) {
            spec_vm_assert("HObject");
            return;
        }
        requested = SPEC_HV_TO_INT(second_arg);
        spec_vm_array_create(&outarr, requested);
        src = GT_LOAD_P(void, ((GT_PTR32(void) *)argv)[0]);
        if (src == NULL) {
            spec_vm_assert("HObject");
            return;
        }
        input_count = SPEC_HV_ARRAY_COUNT(src);
        pairs = (u64 *)specdb_alloc_36061c(input_count * 8);
        for (i = 0; i < input_count; i++) {
            void *elem = NULL;
            u32 type_id;
            u32 is_type;
            u64 code;

            SPEC_HV_ARRAY_GET(&elem, src, i);
            if (elem == NULL) {
                spec_vm_assert("HObject");
                continue;
            }
            type_id = spec_vm_type_id();
            is_type = spec_vm_is_type(elem, type_id);
            if (!is_type) {
                code = SPEC_HV_TO_U64(elem);
            } else {
                void *hstr GT_SLOT_INIT;
                u8 marker[4];
                SPEC_HV_GET_STRING(&hstr, elem);
                code = ~(u64)0;
                if (spec_rd32((const u8 *)hstr - 0xc) != 0) {
                    void *arrstr GT_SLOT_INIT;
                    u8 marker2[4];
                    void *src0 = GT_LOAD_P(void, ((GT_PTR32(void) *)argv)[0]);
                    if (src0 == NULL) {
                        spec_vm_assert("HObject");
                        SPEC_VM_RELEASE_HSTRING(hstr, marker);
                        spec_vm_release_ref(&elem);
                        continue;
                    }
                    SPEC_HV_GET_STRING(&arrstr, src0);
                    code = specdb_core_code_from_string(arrstr);
                    SPEC_VM_RELEASE_HSTRING(arrstr, marker2);
                }
                SPEC_VM_RELEASE_HSTRING(hstr, marker);
            }
            if ((u32)code != 0xffffffffu || (u32)(code >> 32) != 0xffffffffu) {
                pairs[accepted] = code;
                accepted++;
            }
            spec_vm_release_ref(&elem);
        }
        out64 = (u64 *)specdb_alloc_36061c(requested * 8);
        out32 = (u32 *)specdb_alloc_36061c(requested * 4);
        ok = specdb_select_pairs(pairs, accepted, out64, out32, requested, 0);
        if (ok != 0 && requested > 0) {
            u8 *elems = (u8 *)spec_ptr_read((const u8 *)outarr + 0x14);
            for (i = 0; i < requested; i++) {
                void *tmp GT_SLOT_INIT;
                specdb_make_object_48c18(&tmp, 0, (u32) (out64[i]), (u32) ((out64[i]) >> 32), out32[i]);
                spec_vm_assign_ref(elems + i * sizeof(GT_PTR32(void)), tmp);
                spec_vm_release_ref(&tmp);
            }
        }
        if (out32)
            specdb_free_35dfc0(out32);
        if (out64)
            specdb_free_35dfc0(out64);
        if (pairs)
            specdb_free_35dfc0(pairs);
        spec_vm_assign_ref(ret, outarr);
        spec_vm_release_ref(&outarr);
    }
}
