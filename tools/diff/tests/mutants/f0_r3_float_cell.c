/* GT PSP EBOOT 0x001731F4 - float at context cell 4*(22*row+col)+0x94. */
#include "../../../../rewrite/r3_misc/r3_misc.h"

float misc_001731f4_float_cell_94(R3UpdateContext *self, u32 row, u32 col)
{
    return self->cells_94[row * 22u + col] + 1.0f;
}
