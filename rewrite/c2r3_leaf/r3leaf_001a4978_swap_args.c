/* GT PSP EBOOT 0x001a4978 - tail call with swapped pointer arguments. */
#include "c2r3_leaf.h"
void r3leaf_001a4978_swap_args(void *first, void *second)
{
    fn_00169850(second, first);
    return;
}
