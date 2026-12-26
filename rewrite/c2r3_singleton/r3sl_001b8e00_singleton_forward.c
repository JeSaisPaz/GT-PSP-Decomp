/* GT PSP EBOOT 0x001b8e00 - get the guarded static class descriptor and register its script names. */
#include "c2r3_singleton.h"
void r3sl_001b8e00_singleton_forward(void)
{
    R3StaticClass *type = static_class_003fb624();
    register_names_001b8cdc(type);
}
