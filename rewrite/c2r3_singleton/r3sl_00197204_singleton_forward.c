/* GT PSP EBOOT 0x00197204 - get the guarded static class descriptor and register its script names. */
#include "c2r3_singleton.h"
void r3sl_00197204_singleton_forward(void)
{
    R3StaticClass *type = static_class_003ef7c0();
    register_names_0019704c(type);
}
