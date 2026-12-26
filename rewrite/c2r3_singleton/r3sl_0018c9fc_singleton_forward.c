/* GT PSP EBOOT 0x0018c9fc - get the guarded static class descriptor and register its script names. */
#include "c2r3_singleton.h"
void r3sl_0018c9fc_singleton_forward(void)
{
    R3StaticClass *type = static_class_003ec8a8();
    register_names_0018c8d8(type);
}
