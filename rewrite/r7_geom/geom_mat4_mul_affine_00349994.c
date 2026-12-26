/* GT PSP EBOOT 0x00349994 - multiply 4x4 matrix by affine 3x4 matrix */
#include "r7_geom.h"

void geom_mat4_mul_affine_00349994(float * out, float * a, float * b)
{
  float *cursor;
  float t;
  float b4;
  float b2;
  float b5;
  float a8;
  float a3;
  float a10;
  float a9;
  float a2;
  float a11;
  float b8;
  float a1;
  float b6;
  float a0;
  float a7;
  float b10;
  float a6;
  float b1;
  float a4;
  float a5;
  float b9;
  float tmp[16];
  cursor = tmp;
  b4 = b[4];
  b5 = b[5];
  t = *b;
  b1 = b[1];
  b8 = b[8];
  b9 = b[9];
  a0 = *a;
  a4 = a[4];
  a1 = a[1];
  a5 = a[5];
  a2 = a[2];
  a6 = a[6];
  a3 = a[3];
  a7 = a[7];
  b10 = b[10];
  b2 = b[2];
  b6 = b[6];
  a8 = a[8];
  a9 = a[9];
  a10 = a[10];
  a11 = a[0xb];
  tmp[0] = ((a0 * t) + (a4 * b1)) + (a8 * b2);
  tmp[1] = ((a1 * t) + (a5 * b1)) + (a9 * b2);
  tmp[2] = ((a2 * t) + (a6 * b1)) + (a10 * b2);
  tmp[3] = ((a3 * t) + (a7 * b1)) + (a11 * b2);
  tmp[4] = ((a0 * b4) + (a4 * b5)) + (a8 * b6);
  tmp[5] = ((a1 * b4) + (a5 * b5)) + (a9 * b6);
  tmp[6] = ((a2 * b4) + (a6 * b5)) + (a10 * b6);
  tmp[7] = ((a3 * b4) + (a7 * b5)) + (a11 * b6);
  tmp[8] = ((a0 * b8) + (a4 * b9)) + (a8 * b10);
  tmp[9] = ((a1 * b8) + (a5 * b9)) + (a9 * b10);
  tmp[10] = ((a2 * b8) + (a6 * b9)) + (a10 * b10);
  tmp[0xb] = ((a3 * b8) + (a7 * b9)) + (a11 * b10);
  tmp[0xc] = a[0xc];
  tmp[0xf] = a[0xf];
  tmp[0xd] = a[0xd];
  tmp[0xe] = a[0xe];
  do
  {
    t = cursor[1];
    b4 = cursor[2];
    b2 = cursor[3];
    *out = *cursor;
    cursor = cursor + 4;
    out[1] = t;
    out[2] = b4;
    out[3] = b2;
    out = out + 4;
  }
  while (cursor != (tmp + 0x10));
  return;
}
