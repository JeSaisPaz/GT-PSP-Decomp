/* GT PSP EBOOT 0x0003b73c - Return a race-set's opponent car labels from a code. */
#include "specdb.h"

void mspecdb_get_opponent_cars(void *ret, s32 argc, void *argv)
{
    if (argc > 1) {
        void *obj = GT_LOAD_P(void, ((GT_PTR32(void) *)argv)[0]);
        u32 type_id;
        u32 is_type;
        u64 code;
        u32 race[8];

        if (obj == NULL) {
            spec_vm_assert("HObject");
            return;
        }
        type_id = spec_vm_type_id();
        is_type = spec_vm_is_type(obj, type_id);
        if (!is_type) {
            obj = GT_LOAD_P(void, ((GT_PTR32(void) *)argv)[0]);
            if (obj == NULL) {
                spec_vm_assert("HObject");
                return;
            }
            code = SPEC_HV_TO_U64(obj);
        } else {
            u8 marker[4];
            void *hstr GT_SLOT_INIT;
            SPEC_HV_GET_STRING(&hstr, obj);
            code = specdb_race_code_lookup(hstr);
            SPEC_VM_RELEASE_HSTRING(hstr, marker);
        }
        spec_race_ctx_ctor(race);
        if (spec_race_ctx_load_code(race, 0, (u32) code, (u32) (code >> 32)) != 0) {
            void *second_arg = GT_LOAD_P(void, ((GT_PTR32(void) *)argv)[1]);
            void *arr GT_SLOT_INIT;
            u32 count;
            if (second_arg == NULL) {
                spec_vm_assert("HObject");
                spec_race_ctx_dtor(race);
                return;
            }
            count = SPEC_HV_TO_INT(second_arg);
            mspecdb_helper_get_car_label_list((GT_PTR32(void) *) &arr, race, (s32)count);
            spec_vm_assign_ref(ret, arr);
            spec_vm_release_ref(&arr);
        }
        spec_race_ctx_dtor(race);
    }
}
