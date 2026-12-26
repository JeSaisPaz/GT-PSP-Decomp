/* GT PSP EBOOT 0x001073d0 - clear byte at +0xe4 */
#include "c1_core.h"

void core_leaves_001073d0(GtCoreU8_e4 *self)
{
    self->value = 0;
}
