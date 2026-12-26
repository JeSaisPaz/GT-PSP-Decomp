/* GT PSP EBOOT 0x00196818 - get the guarded static class descriptor and register its script names. */
#include "c2r3_singleton.h"
void r3sl_00196818_singleton_forward(void)
{
    R3StaticClass *type = static_class_003ef384();
    register_names_00196660(type);
}
