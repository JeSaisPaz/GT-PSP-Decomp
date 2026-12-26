/* GT PSP EBOOT 0x003526e0 - multiply the matrix block's active matrix by a 16-byte-aligned matrix */
#include "gen_bulk2_33_d.h"

void gen_33_d_003526e0(void *block, const void *matrix)
{
  gen_33_d_mul_active(block, matrix);
}
