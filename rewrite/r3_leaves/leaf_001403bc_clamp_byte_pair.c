/* GT PSP EBOOT 0x001403BC - clamp two byte records with 0x140388(value, 5, 50, 5). */
#include "r3_leaves.h"

void leaf_001403bc_clamp_byte_pair(u8 *a, u8 *b)
{
    *a = (u8)r3_fn_00140388((u32)*a, 5u, 50u, 5u);
    *b = (u8)r3_fn_00140388((u32)*b, 5u, 50u, 5u);
}
