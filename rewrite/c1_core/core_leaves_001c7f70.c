/* GT PSP EBOOT 0x001c7f70 - member address +0x10 */
#include "c1_core.h"

u8 * core_leaves_001c7f70(GtCoreOpaque *self)
{
    return self->bytes + 0x10;
}
