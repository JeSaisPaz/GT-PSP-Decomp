/* GT PSP EBOOT 0x000b3f74 - shift the overtaking points of a car pair by their closing speed */
#include "r2_rem_ops.h"

#define F(p, off) (*(const float *) (const void *) ((const u8 *) (p) + (off)))
void r2_rem_000b3f74_op(float *line, u8 *self, u8 *other)
{
  float dx = GenSubF(F(other, 0x28), F(self, 0x28));
  float dy = GenSubF(F(other, 0x2c), F(self, 0x2c));
  float dz = GenSubF(F(other, 0x30), F(self, 0x30));
  float along = GenAddF(GenAddF(GenMulF(dx, line[8]), GenMulF(dy, line[9])), GenMulF(dz, line[10]));
  float vz = GenSubF(F(other, 0x6c), F(self, 0x6c));
  float vx = GenSubF(F(other, 0x64), F(self, 0x64));
  float vy = GenSubF(F(other, 0x68), F(self, 0x68));
  float closing;
  float lateral;
  float *points;
  if (!(GenNegF(GenSubF(GenAddF(F(other, 0x60), F(self, 0x54)), 0.5f)) <= along))
  {
    return;
  }
  if (GenAddF(GenAddF(F(other, 0x54), F(self, 0x60)), 10.0f) < along)
  {
    if (0.0f <= GenAddF(GenAddF(GenMulF(vx, line[8]), GenMulF(vy, line[9])), GenMulF(vz, line[10])))
    {
      return;
    }
  }
  closing = GenAddF(GenAddF(GenMulF(vx, line[0x12]), GenMulF(vy, line[0x16])), GenMulF(vz, line[0x1a]));
  lateral = GenAddF(GenAddF(GenMulF(vx, line[0x10]), GenMulF(vy, line[0x14])), GenMulF(vz, line[0x18]));
  if (closing == 0.0f)
  {
    return;
  }
  points = r2_f2_000b323c(GenAddF(GenAbsF(along), GenAbsF(GenAddF(GenAddF(GenMulF(dx, line[0]), GenMulF(dy, line[1])), GenMulF(dz, line[2])))), line);
  if (points != 0)
  {
    u32 count;
    u32 i;
    r2_ext_000b35d8(points, self + 0x28, other + 0x28, line + 0x10);
    count = ((u32 *) (void *) points)[0x10];
    for (i = 0; i < count; i++)
    {
      float ratio = GenDivF(points[i * 2 + 1], GenNegF(closing));
      points[i * 2] = GenAddF(points[i * 2], GenMulF(ratio, GenSubF(lateral, line[0x26])));
      points[i * 2 + 1] = GenMulF(ratio, GenNegF(line[0x28]));
    }
    if (0.0f < closing)
    {
      u32 half = count >> 1;
      for (i = 0; i < half; i++)
      {
        float *low = points + i * 2;
        float *high = points + (count - 1 - i) * 2;
        float x = low[0];
        float y = low[1];
        low[0] = high[0];
        low[1] = high[1];
        high[1] = y;
        high[0] = x;
      }
    }
  }
}
