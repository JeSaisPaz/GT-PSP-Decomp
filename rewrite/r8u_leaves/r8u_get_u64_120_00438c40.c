/* GT PSP EBOOT 0x00438c40 - reads the field at +0x120 */
#include "r8u_leaves.h"

u64 r8u_get_u64_120_00438c40(const R8uViewU64At120 *self)
{
    return self->f_120;
}
