/* GT PSP EBOOT 0x001a0c9c - get the guarded static class descriptor and register its script names. */
#include "c2r3_singleton.h"
void r3sl_001a0c9c_singleton_forward(void)
{
    R3StaticClass *type = static_class_003f2dc0();
    register_names_001a0ae4(type);
}
