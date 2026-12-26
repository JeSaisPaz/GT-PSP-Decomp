/* GT PSP EBOOT 0x0003b10c - Return a race-set course value when the race exists. */
#include "specdb.h"

void mspecdb_get_course_in_raceset(void *ret, s32 argc, void *argv)
{
    if (argc > 0) {
        u8 marker[4];
        u32 race[8];
        void *obj = GT_LOAD_P(void, ((GT_PTR32(void) *)argv)[0]);
        void *label GT_SLOT_INIT;
        u64 code;
        spec_race_ctx_ctor(race);
        if (obj == NULL) {
            spec_vm_assert("HObject");
            spec_race_ctx_dtor(race);
            return;
        }
        SPEC_HV_GET_STRING(&label, obj);
        if (spec_race_ctx_load_label(race, label) != 0) {
            code = spec_race_ctx_value(race);
            specdb_ret_u64(ret, code);
        }
        SPEC_VM_RELEASE_HSTRING(label, marker);
        spec_race_ctx_dtor(race);
    }
}
