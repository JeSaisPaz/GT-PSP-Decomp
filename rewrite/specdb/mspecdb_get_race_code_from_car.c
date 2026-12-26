/* GT PSP EBOOT 0x0003b40c - Extract a race code pair from a car code and selectors. */
#include "specdb.h"

void mspecdb_get_race_code_from_car(void *ret, s32 argc, void *argv)
{
    if (argc > 2) {
        u64 code = mspecdb_helper_37848((GT_PTR32(void) *)argv);
        void *obj1 = GT_LOAD_P(void, ((GT_PTR32(void) *)argv)[1]);
        void *obj2 = GT_LOAD_P(void, ((GT_PTR32(void) *)argv)[2]);
        u32 variant;
        u32 which;
        u64 pair;
        if (obj1 == NULL) {
            spec_vm_assert(s_HObject_00497d48);
            return;
        }
        variant = SPEC_HV_TO_INT(obj1);
        if (obj2 == NULL) {
            spec_vm_assert(s_HObject_00497d48);
            return;
        }
        which = SPEC_HV_TO_INT(obj2);
        pair = mspecdb_extract_code_pair((u32)code, (u32)(code >> 32),
                                         (s32)variant, (s32)which);
        if (pair != ~(u64)0)
            specdb_ret_u64(ret, pair);
    }
}
