/* GT PSP EBOOT 0x0003ac3c - Build and validate an MRaceSpec object for a code pair. */
#include "specdb.h"

void mspecdb_get_race_spec(void *ret, s32 argc, void *argv)
{
    if (argc > 0) {
        void *slot GT_SLOT_INIT;
        void *obj;
        u64 code;
        u32 variant;
        u32 which;
        u32 valid;
        void *obj1;
        void *obj2;

        code = mspecdb_helper_37848((GT_PTR32(void) *)argv);
        obj1 = GT_LOAD_P(void, ((GT_PTR32(void) *)argv)[1]);
        if (obj1 == NULL) {
            spec_vm_assert(s_HObject_00497d48);
            return;
        }
        variant = SPEC_HV_TO_INT(obj1);
        obj2 = GT_LOAD_P(void, ((GT_PTR32(void) *)argv)[2]);
        if (obj2 == NULL) {
            spec_vm_assert(s_HObject_00497d48);
            return;
        }
        which = SPEC_HV_TO_INT(obj2);
        code = mspecdb_extract_code_pair((u32)code, (u32)(code >> 32),
                                        (s32)variant, (s32)which);
        specdb_mracespec_object(&slot);
        obj = slot;
        if (obj == NULL) {
            spec_vm_assert(s_MRaceSpec_004984c8);
            return;
        }
        valid = (u32) specdb_mracespec_validate(obj, 0, (u32)code, (u32)(code >> 32));
        if (valid != 0 && (void *)ret != &slot)
            spec_vm_assign_ref(ret, slot);
        spec_vm_release_ref(&slot);
    }
}
