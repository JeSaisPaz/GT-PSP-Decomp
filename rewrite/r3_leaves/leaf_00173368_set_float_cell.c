/* GT PSP EBOOT 0x00173368 - store value at context cell 4*(row*22+col)+0x94. */
#include "r3_leaves.h"

void leaf_00173368_set_float_cell(float value, R3UpdateContext *self, u32 row, u32 col)
{
    self->cells_94[row * 22u + col] = value;
}
