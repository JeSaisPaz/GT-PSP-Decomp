/* GT PSP EBOOT 0x001ccb80 - get the guarded static class descriptor and register its script names. */
#include "c2r3_singleton.h"
void r3sl_001ccb80_singleton_forward(void)
{
    R3StaticClass *type = static_class_003ff524();
    register_names_001cca5c(type);
}
