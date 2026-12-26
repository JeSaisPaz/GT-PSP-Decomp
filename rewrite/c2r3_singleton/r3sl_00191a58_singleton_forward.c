/* GT PSP EBOOT 0x00191a58 - get the guarded static class descriptor and register its script names. */
#include "c2r3_singleton.h"
void r3sl_00191a58_singleton_forward(void)
{
    R3StaticClass *type = static_class_003eca98();
    register_names_001918a0(type);
}
