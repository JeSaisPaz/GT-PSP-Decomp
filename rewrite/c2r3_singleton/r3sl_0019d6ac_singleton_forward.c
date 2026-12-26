/* GT PSP EBOOT 0x0019d6ac - get the guarded static class descriptor and register its script names. */
#include "c2r3_singleton.h"
void r3sl_0019d6ac_singleton_forward(void)
{
    R3StaticClass *type = static_class_003f0be8();
    register_names_0019d31c(type);
}
