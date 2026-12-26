/* GT PSP EBOOT 0x0019d608 - get the guarded static class descriptor and register its script names. */
#include "c2r3_singleton.h"
void r3sl_0019d608_singleton_forward(void)
{
    R3StaticClass *type = static_class_003f0b68();
    register_names_0019d440(type);
}
