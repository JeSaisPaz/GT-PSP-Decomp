/* GT PSP EBOOT 0x001073d8 - clear word at +0x5c */
#include "c1_core.h"

void core_leaves_001073d8(GtCoreU32_5c *self)
{
    self->value = 0;
}
