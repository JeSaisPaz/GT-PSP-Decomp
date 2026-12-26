/* GT PSP EBOOT 0x0019394c - get the guarded static class descriptor and register its script names. */
#include "c2r3_singleton.h"
void r3sl_0019394c_singleton_forward(void)
{
    R3StaticClass *type = static_class_003ed9d4();
    register_names_00193794(type);
}
