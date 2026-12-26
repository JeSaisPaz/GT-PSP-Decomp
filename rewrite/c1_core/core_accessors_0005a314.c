/* GT PSP EBOOT 0x0005a314 - member forward +0x0 */
#include "c1_core.h"

extern void ext_000629b4(float, float, float, float, float);

void core_accessors_0005a314(GtCoreU32_0 *self, float a, float b, float c, float d, float e)
{
    (void) self;
    ext_000629b4(a, b, c, d, e);
    return;
}
