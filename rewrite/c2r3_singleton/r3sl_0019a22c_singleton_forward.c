/* GT PSP EBOOT 0x0019a22c - get the guarded static class descriptor and register its script names. */
#include "c2r3_singleton.h"
void r3sl_0019a22c_singleton_forward(void)
{
    R3StaticClass *type = static_class_003f0318();
    register_names_0019a074(type);
}
