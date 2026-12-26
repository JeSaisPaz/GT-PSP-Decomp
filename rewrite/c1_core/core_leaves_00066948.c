/* GT PSP EBOOT 0x00066948 - member address +0x44 */
#include "c1_core.h"

u8 * core_leaves_00066948(GtCoreOpaque *self)
{
    return self->bytes + 0x44;
}
