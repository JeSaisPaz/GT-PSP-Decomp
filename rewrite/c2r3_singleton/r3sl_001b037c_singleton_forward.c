/* GT PSP EBOOT 0x001b037c - get the guarded static class descriptor and register its script names. */
#include "c2r3_singleton.h"
void r3sl_001b037c_singleton_forward(void)
{
    R3StaticClass *type = static_class_003f9278();
    register_names_001b0258(type);
}
