/* GT PSP EBOOT 0x003459b8 - range-reduced sine polynomial */
#include "r7_geom.h"

float geom_sin_approx_003459b8(float angle)
{
  float sq;
  float reduced;
  reduced = r7_absf((r7_absf(angle) + (((float) ((s32) (r7_absf(angle) * 0.15915494f))) * (-6.2831855f))) - 3.1415927f) - 1.5707964f;
  sq = reduced * reduced;
  return reduced + ((reduced * sq) * ((sq * ((sq * ((sq * 2.6018993e-06f) - 0.00019807417f)) + 0.0083330255f)) - 0.16666657f));
}
