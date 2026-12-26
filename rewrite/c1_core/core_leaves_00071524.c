/* GT PSP EBOOT 0x00071524 - member address +0x814 */
#include "c1_core.h"

u8 * core_leaves_00071524(GtCoreOpaque *self)
{
    return self->bytes + 0x814;
}
