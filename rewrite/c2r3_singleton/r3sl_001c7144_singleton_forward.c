/* GT PSP EBOOT 0x001c7144 - get the guarded static class descriptor and register its script names. */
#include "c2r3_singleton.h"
void r3sl_001c7144_singleton_forward(void)
{
    R3StaticClass *type = static_class_003fe1d0();
    register_names_001c6f8c(type);
}
