/* GT PSP EBOOT 0x001c7f68 - member address +0xc */
#include "c1_core.h"

u8 * core_leaves_001c7f68(GtCoreOpaque *self)
{
    return self->bytes + 0xc;
}
