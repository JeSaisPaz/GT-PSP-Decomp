/* GT PSP EBOOT 0x00352674 - multiply the matrix block's active matrix by a word-aligned matrix */
#include "gen_bulk2_33_d.h"

void gen_33_d_00352674(void *block, const void *matrix)
{
  gen_33_d_mul_active(block, matrix);
}
