/* GT PSP EBOOT 0x00347114 - build transform matrix from quaternion and translation */
#include "r7_geom.h"

void geom_mat4_from_quat_tr_00347114(float tx, float ty, float tz, GtQuat * q, GtMat4 * out)
{
  float qy;
  float two_x;
  float qw;
  float qz;
  float qx;
  float two_wz;
  float two_y;
  float two_zz;
  qz = q->z;
  qy = q->y;
  qx = q->x;
  two_y = qy + qy;
  two_x = qx + qx;
  qw = q->w;
  two_zz = qz * (qz + qz);
  two_wz = qw * (qz + qz);
  out->v[15] = 1.0f;
  out->v[0] = (1.0f - (qy * two_y)) - two_zz;
  out->v[4] = (two_x * qy) - two_wz;
  out->v[8] = (two_x * qz) + (qw * two_y);
  out->v[12] = tx;
  out->v[1] = (two_x * qy) + two_wz;
  out->v[5] = (1.0f - two_zz) - (qx * two_x);
  out->v[9] = (qz * two_y) - (two_x * qw);
  out->v[13] = ty;
  out->v[2] = (two_x * qz) - (qw * two_y);
  out->v[6] = (two_x * qw) + (qz * two_y);
  out->v[10] = (1.0f - (qx * two_x)) - (qy * two_y);
  out->v[14] = tz;
  out->v[3] = 0.0f;
  out->v[7] = 0.0f;
  out->v[11] = 0.0f;
  return;
}
