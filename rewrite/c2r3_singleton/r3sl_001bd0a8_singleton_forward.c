/* GT PSP EBOOT 0x001bd0a8 - get the guarded static class descriptor and register its script names. */
#include "c2r3_singleton.h"
void r3sl_001bd0a8_singleton_forward(void)
{
    R3StaticClass *type = static_class_003fbce4();
    register_names_001bcf84(type);
}
