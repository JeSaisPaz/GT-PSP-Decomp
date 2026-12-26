/* GT PSP EBOOT 0x0014B158 - fill the ten reciprocal table entries for values 50 down to 5. */
#include "r3_leaves.h"

void leaf_0014b158_init_reciprocal_table(void)
{
    u32 n = 50u;
    u32 slot = 0u;

    while (n != 0u) {
        r3_hot_data_004eef2c[slot] = r3_fn_0014b130(n);
        n -= 5u;
        ++slot;
    }
}
