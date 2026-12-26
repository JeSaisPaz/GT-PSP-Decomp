/* GT PSP EBOOT 0x000b2a3c - point-in-polygon edge test */
#include "r2_tail_ops.h"

u32 r2_tail_000b2a3c_op(float *point, R2TailPoly *poly)
{
  u32 count = poly->count;
  float px, py;
  u32 i;

  if (count == 0)
    return 1;
  px = point[0];
  py = point[1];
  for (i = 0; i < count; i++)
  {
    u32 next = (i + 1 == count) ? 0 : i + 1;
    float x0 = poly->vertex[i].x;
    float y0 = poly->vertex[i].y;
    float x1 = poly->vertex[next].x;
    float y1 = poly->vertex[next].y;
    float x_diff = GenSubF(x1, x0);
    float y_diff = GenSubF(y1, y0);
    float x_rel = GenSubF(x0, px);
    float y_rel = GenSubF(y0, py);
    float cross = GenSubF(GenMulF(x_diff, y_rel), GenMulF(y_diff, x_rel));

    if (cross < 0.0f)
      return 0;
  }
  return 1;
}
