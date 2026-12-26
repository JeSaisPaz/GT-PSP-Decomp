/* GT PSP EBOOT 0x00173290 - float cell at self + 4*(row*22 + col) + 0xEC. */
#include "r3_batch.h"

float batch_00173290_word_cell_ec(R3UpdateContext *self, u32 row, u32 col)
{
    return self->cells_94[row * 22u + col + 22u];
}
