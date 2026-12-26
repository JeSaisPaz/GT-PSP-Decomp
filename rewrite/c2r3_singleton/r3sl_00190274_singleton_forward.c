/* GT PSP EBOOT 0x00190274 - get the guarded static class descriptor and register its script names. */
#include "c2r3_singleton.h"
void r3sl_00190274_singleton_forward(void)
{
    R3StaticClass *type = static_class_003ec9b0();
    register_names_001900bc(type);
}
