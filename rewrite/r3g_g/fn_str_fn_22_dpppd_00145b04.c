/* GT PSP EBOOT 0x00145b04 - leaf helper */
#include "r3g_g.h"

float fn_str_fn_22_dpppd_00145b04(float fvalue, s32 value2)
{
  if ((&r3g_data_004da60a)[value2] != '\0')
  {
    if (fvalue < 0.0f)
    {
      fvalue = -fvalue;
    }
    if (fvalue < (((float) ((u8) (&r3g_data_004da60e)[value2])) * 0.2777778f))
    {
      return (((float) ((u8) (&r3g_data_004da60c)[value2])) * 0.01f) + ((fvalue * (1.0f - (((float) ((u8) (&r3g_data_004da60c)[value2])) * 0.01f))) / (((float) ((u8) (&r3g_data_004da60e)[value2])) * 0.2777778f));
    }
  }
  return 1.0f;
}
