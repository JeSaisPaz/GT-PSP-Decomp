/* GT PSP EBOOT 0x003541bc - leaf helper */
#include "p2_b13_00.h"
void gen_p2_b13_00_003541bc(float fvalue)
{
  float value_f;
  float scale_f;
  value_f = 0.0f;
  scale_f = value_f;
  if ((fvalue < 0.0f) || ((scale_f = gen_fdata_004b21d0, gen_fdata_004b21d0 < fvalue)))
  {
    fvalue = scale_f;
  }
  gen_fdata_00568ec4 = fvalue;
  return;
}
