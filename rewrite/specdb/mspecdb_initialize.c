/* GT PSP EBOOT 0x00037600 - Initialize the SpecDB singleton from an optional path argument. */
#include "specdb.h"

void mspecdb_initialize(void *ret, s32 argc, void *argv)
{
    u8 marker[4];
    void *holder = (void *)(specdb_vm_static_string_00570fd0 + 0x0c);
    void *path = NULL;

    (void)ret;
    if (argc > 0 && GT_LOAD_P(void, ((GT_PTR32(void) *)argv)[0]) != NULL) {
        void *hstr GT_SLOT_INIT;
        SPEC_HV_GET_STRING(&hstr, GT_LOAD_P(void, ((GT_PTR32(void) *)argv)[0]));
        spec_vm_hstring_assign((GT_PTR32(void) *) &holder, (GT_PTR32(void) *) &hstr);
        SPEC_VM_RELEASE_HSTRING(hstr, marker);
        path = holder;
    }
    specdb_core_initialize(path);
    SPEC_VM_RELEASE_HSTRING(holder, marker);
}
