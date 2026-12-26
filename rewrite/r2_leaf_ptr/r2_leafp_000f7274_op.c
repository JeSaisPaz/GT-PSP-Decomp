/* GT PSP EBOOT 0x000f7274 - lerp point from indexed lane */
#include "r2_leaf_ptr.h"

void r2_leafp_000f7274_op(float param, float *out, float *start, float *end, s32 index)
{
  float u = GenDivF(GenSubF(param, start[index]), end[index]);

  out[0] = GenAddF(start[0], GenMulF(u, end[0]));
  out[1] = GenAddF(start[1], GenMulF(u, end[1]));
  out[2] = GenAddF(start[2], GenMulF(u, end[2]));
}
