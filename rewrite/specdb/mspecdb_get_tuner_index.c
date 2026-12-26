/* GT PSP EBOOT 0x0003c6b8 - Return the tuner table index for a tuner label. */
#include "specdb.h"

void mspecdb_get_tuner_index(void *ret, s32 argc, void *argv)
{
    if (argc > 0) {
        u8 marker[4];
        void *obj = GT_LOAD_P(void, ((GT_PTR32(void) *)argv)[0]);
        void *hstr GT_SLOT_INIT;
        s32 index;
        if (obj == NULL) {
            spec_vm_assert("HObject");
            return;
        }
        SPEC_HV_GET_STRING(&hstr, obj);
        index = specdb_tuner_index_from_label(hstr);
        specdb_ret_int(ret, (u32)index);
        SPEC_VM_RELEASE_HSTRING(hstr, marker);
    }
}
