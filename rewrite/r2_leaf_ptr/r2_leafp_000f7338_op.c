/* GT PSP EBOOT 0x000f7338 - affine blend from indexed endpoints */
#include "r2_leaf_ptr.h"

void r2_leafp_000f7338_op(float param, float *out, float *start, float *end, s32 index)
{
  float inv = GenDivF(1.0f, GenSubF(end[index], start[index]));
  float weight_start = GenMulF(inv, GenSubF(param, start[index]));
  float weight_end = GenMulF(inv, GenSubF(end[index], param));

  out[0] = (index != 0) ? GenAddF(GenMulF(weight_end, start[0]), GenMulF(weight_start, end[0])) : param;
  out[1] = (index != 1) ? GenAddF(GenMulF(weight_end, start[1]), GenMulF(weight_start, end[1])) : param;
  out[2] = (index != 2) ? GenAddF(GenMulF(weight_end, start[2]), GenMulF(weight_start, end[2])) : param;
}
