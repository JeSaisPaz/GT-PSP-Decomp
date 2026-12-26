/* GT PSP EBOOT 0x00349bc4 - multiply a 4x3 and a 3x3 matrix into self */
#include "r7_geom.h"

void geom_mat4x3_mul_00349bc4(float * self, float * other)
{
  float *cursor;
  float r0;
  float r4;
  float r2;
  float l2;
  float l3;
  float l9;
  float r5;
  float l8;
  float l11;
  float l10;
  float r8;
  float l1;
  float r6;
  float l0;
  float l7;
  float r10;
  float l6;
  float r1;
  float l4;
  float l5;
  float r9;
  float tmp[12];
  cursor = tmp;
  r4 = other[4];
  r5 = other[5];
  r0 = *other;
  r1 = other[1];
  r8 = other[8];
  r9 = other[9];
  l0 = *self;
  l4 = self[4];
  l1 = self[1];
  l5 = self[5];
  l2 = self[2];
  l6 = self[6];
  l3 = self[3];
  l7 = self[7];
  r10 = other[10];
  r2 = other[2];
  r6 = other[6];
  l8 = self[8];
  l9 = self[9];
  l10 = self[10];
  l11 = self[0xb];
  tmp[0] = ((l0 * r0) + (l4 * r1)) + (l8 * r2);
  tmp[1] = ((l1 * r0) + (l5 * r1)) + (l9 * r2);
  tmp[2] = ((l2 * r0) + (l6 * r1)) + (l10 * r2);
  tmp[3] = ((l3 * r0) + (l7 * r1)) + (l11 * r2);
  tmp[4] = ((l0 * r4) + (l4 * r5)) + (l8 * r6);
  tmp[5] = ((l1 * r4) + (l5 * r5)) + (l9 * r6);
  tmp[6] = ((l2 * r4) + (l6 * r5)) + (l10 * r6);
  tmp[7] = ((l3 * r4) + (l7 * r5)) + (l11 * r6);
  tmp[8] = ((l0 * r8) + (l4 * r9)) + (l8 * r10);
  tmp[9] = ((l1 * r8) + (l5 * r9)) + (l9 * r10);
  tmp[10] = ((l2 * r8) + (l6 * r9)) + (l10 * r10);
  tmp[0xb] = ((l3 * r8) + (l7 * r9)) + (l11 * r10);
  do
  {
    r0 = cursor[1];
    r4 = cursor[2];
    r2 = cursor[3];
    *self = *cursor;
    cursor = cursor + 4;
    self[1] = r0;
    self[2] = r4;
    self[3] = r2;
    self = self + 4;
  }
  while (cursor != (tmp + 0xc));
  return;
}
