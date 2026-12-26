/* GT PSP EBOOT 0x001a4a68 - member address +0xa0 */
#include "c1_core.h"

u8 * core_leaves_001a4a68(GtCoreOpaque *self)
{
    return self->bytes + 0xa0;
}
