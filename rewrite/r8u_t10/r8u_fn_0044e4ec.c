/* GT PSP EBOOT 0x0044e4ec - translated from EBOOT decompilation */
#include "r8u_t10.h"

float r8u_fn_0044e4ec(R8uV0044e4ec_0 * value)
{
  float tmp;
  tmp = value->f_8;
  if (tmp <= 0.0f)
  {
    tmp = gt_fpu_neg(tmp);
  }
  return tmp;
}
