/* GT PSP EBOOT 0x00346b04 - 3x3 matrix times vector */
#include "r7_geom.h"

void geom_mat3_transform_vec3_00346b04(GtVec3 * out, GtMat3 * m, GtVec3 * v)
{
  out->x = (((m->v[0]) * (v->x)) + (m->v[3] * v->y)) + (m->v[6] * v->z);
  out->y = ((m->v[1] * (v->x)) + (m->v[4] * v->y)) + (m->v[7] * v->z);
  out->z = ((m->v[2] * (v->x)) + (m->v[5] * v->y)) + (m->v[8] * v->z);
  return;
}
