/* GT PSP EBOOT 0x000a029c - word +0x1e4 plus 1036 */
#include "c1_core.h"

u32 core_accessors_000a029c(GtCoreU32_1e4 *self)
{
    return self->value + 0x40cu;
}
