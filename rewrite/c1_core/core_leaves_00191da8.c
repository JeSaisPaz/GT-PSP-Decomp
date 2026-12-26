/* GT PSP EBOOT 0x00191da8 - member address +0x180 */
#include "c1_core.h"

u8 * core_leaves_00191da8(GtCoreOpaque *self)
{
    return self->bytes + 0x180;
}
