/* GT PSP EBOOT 0x003477b4 - multiply two quaternions into out */
#include "r7_geom.h"

void geom_quat_mul_out_003477b4(GtQuat * out, GtQuat * a, GtQuat * b)
{
  float b_z;
  float a_z;
  float b_x;
  float b_y;
  float a_x;
  float b_w;
  float a_y;
  float a_w;
  a_y = a->y;
  b_w = b->w;
  a_x = a->x;
  a_w = a->w;
  b_x = b->x;
  b_y = b->y;
  a_z = a->z;
  b_z = b->z;
  out->w = (((b_w * a_w) - (a_x * b_x)) - (b_y * a_y)) - (a_z * b_z);
  out->x = (((b_w * a_x) + (a_w * b_x)) - (b_y * a_z)) + (a_y * b_z);
  out->y = (((b_w * a_y) + (a_w * b_y)) + (b_x * a_z)) - (a_x * b_z);
  out->z = (((a_x * b_y) - (b_x * a_y)) + (b_w * a_z)) + (a_w * b_z);
  return;
}
