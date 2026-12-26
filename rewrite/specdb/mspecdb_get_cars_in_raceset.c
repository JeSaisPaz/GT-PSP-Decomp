/* GT PSP EBOOT 0x0003b654 - Return the car label array for a race-set race. */
#include "specdb.h"

void mspecdb_get_cars_in_raceset(void *ret, s32 argc, void *argv)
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
        if (spec_race_ctx_load_label(race, label) != 0) {
            void *arr GT_SLOT_INIT;
            mspecdb_helper_get_car_label_list((GT_PTR32(void) *) &arr, race, 0);
            spec_vm_assign_ref(ret, arr);
            spec_vm_release_ref(&arr);
        }
        SPEC_VM_RELEASE_HSTRING(label, marker);
        spec_race_ctx_dtor(race);
    }
}
