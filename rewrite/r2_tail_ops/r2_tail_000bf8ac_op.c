/* GT PSP EBOOT 0x000bf8ac - rate how close another car is ahead, behind and at each side */
#include "r2_tail_ops.h"

#define F(p, off) (*(const float *) (const void *) ((const u8 *) (p) + (off)))
/* raise the two-bit level at `shift` of the neighbour flags to `level` */
#define RAISE(shift, level) \
  do { if (((*flags >> (shift)) & 3) < (level)) *flags = (u16) ((*flags & ~(3u << (shift))) | ((u32) (level) << (shift))); } while (0)

void r2_tail_000bf8ac_op(const u8 *self, const u8 *other, u8 *out)
{
  u16 *flags = (u16 *) (void *) (out + 0x48);
  float dx = GenSubF(F(other, 0x28), F(self, 0x28));
  float dy = GenSubF(F(other, 0x2c), F(self, 0x2c));
  float dz = GenSubF(F(other, 0x30), F(self, 0x30));
  float width;
  float side;
  float ahead;
  float front;
  float back;
  if (400.0f < GenAddF(GenAddF(GenMulF(dx, dx), GenMulF(dy, dy)), GenMulF(dz, dz)))
  {
    return;
  }
  width = GenAddF(F(self, 0x4c), F(other, 0x4c));
  side = GenNegF(GenAddF(GenAddF(GenMulF(dx, F(self, 0x34)), GenMulF(dy, F(self, 0x38))), GenMulF(dz, F(self, 0x3c))));
  if ((side < GenNegF(GenAddF(width, 3.0f))) || (GenAddF(width, 3.0f) < side))
  {
    return;
  }
  front = GenAddF(F(self, 0x54), F(other, 0x60));
  ahead = GenAddF(GenAddF(GenMulF(dx, F(self, 0x40)), GenMulF(dy, F(self, 0x44))), GenMulF(dz, F(self, 0x48)));
  back = GenAddF(F(self, 0x60), F(other, 0x54));
  if (GenMulF(front, 0.9f) < ahead)
  {
    float gap = GenSubF(ahead, front);
    if (side < GenNegF(GenMulF(width, 0.75f)))
    {
      if (gap < 5.0f)
        RAISE(2, 2);
      else if (gap < 20.0f)
        RAISE(2, 1);
      return;
    }
    if (side <= GenMulF(width, 0.75f))
    {
      if (gap < 20.0f)
        RAISE(0, 2);
      if (side < GenNegF(GenMulF(width, 0.5f)))
      {
        if (gap < 5.0f)
          RAISE(2, 2);
        else if (gap < 20.0f)
          RAISE(2, 1);
      }
      if (side <= GenMulF(width, 0.5f))
      {
        return;
      }
    }
    if (gap < 5.0f)
      RAISE(4, 2);
    else if (gap < 20.0f)
      RAISE(4, 1);
  }
  else if (ahead < GenNegF(GenMulF(back, 0.9f)))
  {
    if (side < GenNegF(width))
    {
      RAISE(10, 2);
      return;
    }
    if (width < side)
    {
      RAISE(12, 2);
      return;
    }
    RAISE(14, 2);
    if (0.0f < side)
      RAISE(12, 1);
    else
      RAISE(10, 1);
  }
  else if (0.0f <= side)
  {
    RAISE(8, 2);
    if (GenMulF(front, 0.5f) < ahead)
      RAISE(4, 1);
    else if (ahead < GenNegF(GenMulF(back, 0.5f)))
      RAISE(12, 1);
  }
  else
  {
    RAISE(6, 2);
    if (GenMulF(front, 0.5f) < ahead)
      RAISE(2, 1);
    else if (ahead < GenNegF(GenMulF(back, 0.5f)))
      RAISE(10, 1);
  }
}
