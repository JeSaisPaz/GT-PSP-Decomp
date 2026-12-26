/* GT PSP EBOOT 0x0003c2c8 - Return the tuner id for a tuner label string. */
#include "specdb.h"

void mspecdb_get_tuner_id(void *ret, s32 argc, void *argv)
{
    if (argc > 0) {
        u8 marker[4];
        void *obj = GT_LOAD_P(void, ((GT_PTR32(void) *)argv)[0]);
        void *hstr GT_SLOT_INIT;
        u32 id;
        if (obj == NULL) {
            spec_vm_assert("HObject");
            return;
        }
        SPEC_HV_GET_STRING(&hstr, obj);
        id = specdb_tuner_id_from_label(hstr);
        specdb_ret_int(ret, id);
        SPEC_VM_RELEASE_HSTRING(hstr, marker);
    }
}
