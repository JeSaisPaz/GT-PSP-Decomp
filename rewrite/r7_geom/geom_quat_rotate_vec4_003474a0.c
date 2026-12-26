/* GT PSP EBOOT 0x003474a0 - rotate a 4-vector by a quaternion */
#include "r7_geom.h"

void geom_quat_rotate_vec4_003474a0(GtQuat * q, GtVec4 * out, GtVec4 * v)
{
  float acc;
  float qx;
  float qy;
  float qz;
  float qw;
  qy = q->y;
  qx = q->x;
  qz = q->z;
  qw = q->w;
  acc = ((((0.5f - (qy * qy)) - (qz * qz)) * (v->x)) + (((qx * qy) - (qz * qw)) * v->y)) + (((qx * qz) + (qy * qw)) * v->z);
  out->x = acc + acc;
  acc = ((((qx * qy) + (qz * qw)) * (v->x)) + (((0.5f - (qz * qz)) - (qx * qx)) * v->y)) + (((qy * qz) - (qx * qw)) * v->z);
  out->y = acc + acc;
  acc = ((((qx * qz) - (qy * qw)) * (v->x)) + (((qx * qw) + (qy * qz)) * v->y)) + (((0.5f - (qx * qx)) - (qy * qy)) * v->z);
  out->z = acc + acc;
  out->w = v->w;
  return;
}
