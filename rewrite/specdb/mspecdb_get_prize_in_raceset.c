/* GT PSP EBOOT 0x0003b2e8 - Return the prize for a race-set position. */
#include "specdb.h"

void mspecdb_get_prize_in_raceset(void *ret, s32 argc, void *argv)
{
    if (argc > 1) {
        u8 marker[4];
        u32 race[8];
        void *obj = GT_LOAD_P(void, ((GT_PTR32(void) *)argv)[0]);
        void *label GT_SLOT_INIT;
        spec_race_ctx_ctor(race);
        if (obj == NULL) {
            spec_vm_assert("HObject");
            spec_race_ctx_dtor(race);
            return;
        }
        SPEC_HV_GET_STRING(&label, obj);
        if (spec_race_ctx_load_label(race, label) != 0) {
            void *second_arg = GT_LOAD_P(void, ((GT_PTR32(void) *)argv)[1]);
            u32 index;
            if (second_arg == NULL) {
                spec_vm_assert("HObject");
                SPEC_VM_RELEASE_HSTRING(label, marker);
                spec_race_ctx_dtor(race);
                return;
            }
            index = SPEC_HV_TO_INT(second_arg);
            specdb_ret_int(ret, spec_race_ctx_prize(race, index));
        }
        SPEC_VM_RELEASE_HSTRING(label, marker);
        spec_race_ctx_dtor(race);
    }
}
