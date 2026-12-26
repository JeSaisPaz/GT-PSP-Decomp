/* GT PSP EBOOT 0x001b5d00 - get the guarded static class descriptor and register its script names. */
#include "c2r3_singleton.h"
void r3sl_001b5d00_singleton_forward(void)
{
    R3StaticClass *type = static_class_003fa5f4();
    register_names_001b5b48(type);
}
