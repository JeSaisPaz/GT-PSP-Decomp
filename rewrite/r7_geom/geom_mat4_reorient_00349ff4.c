/* GT PSP EBOOT 0x00349ff4 - in-place 4x4 basis update */
#include "r7_geom.h"

void geom_mat4_reorient_00349ff4(float * m)
{
  float m12;
  float m14;
  float m13;
  float m9;
  float m8;
  float m4;
  m4 = m[4];
  m8 = m[8];
  m12 = m[0xc];
  m13 = m[0xd];
  m9 = m[9];
  m14 = m[0xe];
  m[4] = m[1];
  m[8] = m[2];
  m[0xe] = ((m12 * (-m8)) - (m13 * m9)) - (m14 * m[10]);
  m[0xc] = (((-(*m)) * m12) - (m[1] * m13)) - (m[2] * m14);
  m[1] = m4;
  m[9] = m[6];
  m[0xd] = ((m12 * (-m4)) - (m13 * m[5])) - (m14 * m[6]);
  m[2] = m8;
  m[6] = m9;
  return;
}
