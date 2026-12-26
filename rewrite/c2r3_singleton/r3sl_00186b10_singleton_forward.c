/* GT PSP EBOOT 0x00186b10 - get the guarded static class descriptor and register its script names. */
#include "c2r3_singleton.h"
void r3sl_00186b10_singleton_forward(void)
{
    R3StaticClass *type = static_class_003ec630();
    register_names_00186958(type);
}
