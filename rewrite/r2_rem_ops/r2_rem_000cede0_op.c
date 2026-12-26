/* GT PSP EBOOT 0x000cede0 - leaf helper */
#include "r2_rem_ops.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

float r2_rem_000cede0_op(float fvalue)
{
  float fvalue2;
  if (fvalue < (-3.1415927f))
  {
    fvalue2 = fvalue + 6.2831855f;
    if (fvalue < (-9.424778f))
      goto label_1;
  }
  else
  {
    fvalue2 = fvalue;
    if ((3.1415927f <= fvalue) && ((fvalue2 = fvalue - 6.2831855f, 9.424778f < fvalue)))
    {
      label_1:
      fvalue2 = 6.2831855f;

      if (0.0f <= fvalue)
      {
        fvalue2 = -6.2831855f;
      }
      return fvalue + (fvalue2 * ((float) ((s32) ((GenAbsF(fvalue) + 3.1415927f) / 6.2831855f))));
    }
  }
  return fvalue2;
}
