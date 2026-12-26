/* GT PSP EBOOT 0x00352530 - multiply the matrix block's active matrix by an unaligned matrix */
#include "gen_bulk2_33_d.h"

void gen_33_d_00352530(void *block, const void *matrix)
{
  gen_33_d_mul_active(block, matrix);
}
