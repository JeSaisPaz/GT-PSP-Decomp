/* GT PSP EBOOT 0x003fe2d4 - leaf helper */
#include "gen_bulk2_3d_m.h"

void gen_3d_m_003fe2d4(float fvalue, GenObj_3d_m_arg1_6e2ed2 *value2)
{
  if (fvalue < 0.0f)
  {
    fvalue = 0.0f;
  }
  else
    if (1.0f < fvalue)
  {
    fvalue = 1.0f;
  }
  value2->f_140 = fvalue;
  return;
}
