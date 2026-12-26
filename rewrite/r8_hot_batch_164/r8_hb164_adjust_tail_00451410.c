/* GT PSP EBOOT 0x00451410 - tail call with this shifted by -8 */
#include "r8_hot_batch_164.h"

u32 r8_hb164_adjust_tail_00451410(u8 *obj)
{
    return r8_ext_0045141c(obj - 8);
}
