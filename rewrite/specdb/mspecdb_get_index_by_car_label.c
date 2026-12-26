/* GT PSP EBOOT 0x00039acc - Return the car label index for a string argument. */
#include "specdb.h"

void mspecdb_get_index_by_car_label(void *ret, s32 argc, void *argv)
{
    if (argc > 0) {
        u8 marker[4];
        void *obj = GT_LOAD_P(void, ((GT_PTR32(void) *)argv)[0]);
        void *hstr GT_SLOT_INIT;
        u32 index;
        if (obj == NULL) {
            spec_vm_assert("HObject");
            return;
        }
        SPEC_HV_GET_STRING(&hstr, obj);
        index = specdb_car_label_lookup(hstr);
        specdb_ret_int(ret, index);
        SPEC_VM_RELEASE_HSTRING(hstr, marker);
    }
}
