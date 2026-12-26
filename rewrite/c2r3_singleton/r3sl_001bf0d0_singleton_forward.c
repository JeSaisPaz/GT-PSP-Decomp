/* GT PSP EBOOT 0x001bf0d0 - get the guarded static class descriptor and register its script names. */
#include "c2r3_singleton.h"
void r3sl_001bf0d0_singleton_forward(void)
{
    R3StaticClass *type = static_class_003fc754();
    register_names_001befac(type);
}
