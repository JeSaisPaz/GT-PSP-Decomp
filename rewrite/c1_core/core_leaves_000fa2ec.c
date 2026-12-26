/* GT PSP EBOOT 0x000fa2ec - clear byte at +0x9 */
#include "c1_core.h"

void core_leaves_000fa2ec(GtCoreU8_9 *self)
{
    self->value = 0;
}
