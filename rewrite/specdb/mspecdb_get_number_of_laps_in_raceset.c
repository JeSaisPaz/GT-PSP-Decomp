/* GT PSP EBOOT 0x0003b1fc - Return the lap count for a race-set race. */
#include "specdb.h"

void mspecdb_get_number_of_laps_in_raceset(void *ret, s32 argc, void *argv)
{
    if (argc > 0) {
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
        if (spec_race_ctx_load_label(race, label) != 0)
            specdb_ret_int(ret, spec_race_ctx_laps(race));
        SPEC_VM_RELEASE_HSTRING(label, marker);
        spec_race_ctx_dtor(race);
    }
}
