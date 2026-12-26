/* GT PSP EBOOT 0x000b27dc - segment/polygon intersection helper */
#include "r2_tail_ops.h"

u32 r2_tail_000b27dc_op(float *seg_a, float *seg_b, R2TailPoly *poly)
{
  u32 count = poly->count;
  float ax, ay, dx, dy;
  float t_enter, t_exit;
  u32 i;

  ax = seg_a[0];
  ay = seg_a[1];
  dx = GenSubF(seg_b[0], ax);
  dy = GenSubF(seg_b[1], ay);
  if (count == 0)
    return 1;
  t_enter = 0.0f;
  t_exit = 1.0f;
  for (i = 0; i < count; i++)
  {
    u32 next = (i == count - 1) ? 0 : i + 1;
    float px = poly->vertex[i].x;
    float py = poly->vertex[i].y;
    float qx = poly->vertex[next].x;
    float qy = poly->vertex[next].y;
    float ny = GenNegF(GenSubF(qy, py));
    float ex = GenSubF(qx, px);
    float den = GenAddF(GenMulF(dx, ny), GenMulF(dy, ex));
    float num = GenAddF(GenMulF(ny, GenSubF(px, ax)), GenMulF(ex, GenSubF(py, ay)));
    float u;

    if (den == 0.0f)
    {
      if (num <= 0.0f)
        return 0;
      continue;
    }
    u = GenDivF(num, den);
    if (den < 0.0f)
    {
      if (t_enter < u)
        t_enter = u;
    }
    else
    {
      if (u < t_exit)
        t_exit = u;
    }
    u = GenSubF(t_enter, t_exit);
    if (-0.01f <= u)
      return 0;
  }
  return 1;
}
