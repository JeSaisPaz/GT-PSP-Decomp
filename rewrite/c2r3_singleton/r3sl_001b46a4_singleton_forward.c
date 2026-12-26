/* GT PSP EBOOT 0x001b46a4 - get the guarded static class descriptor and register its script names. */
#include "c2r3_singleton.h"
void r3sl_001b46a4_singleton_forward(void)
{
    R3StaticClass *type = static_class_003fa51c();
    register_names_001b4580(type);
}
