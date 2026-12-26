/* GT PSP EBOOT 0x0015be5c - leaf helper */
#include "r3g_g.h"

void r3g_g_0015be5c(R4uObj_0015be5c_value *value)
{
  float fval;
  fval = 50.0f;
  value->f_3a8 = ((float) ((s32) (s8) r3g_data_004da6e8)) / 100.0f;
  value->f_3ac = ((float) ((s32) (((u32) r3g_data_004da6e9) - ((s32) (s8) r3g_data_004da6e8)))) / 100.0f;
  value->f_3b0 = ((float) r3g_data_004da6ea) / 100.0f;
  if (r3g_data_004da66f != 0)
  {
    fval = (float) r3g_data_004da66f;
  }
  value->f_3b4 = 1.0f / (fval * 0.2777778f);
  value->f_3b8 = ((float) r3g_data_004da669) / 100.0f;
  value->f_3bc = ((float) r3g_data_004da66a) / 100.0f;
  value->f_3c8 = ((float) r3g_data_004da639) * 0.017453292f;
  value->f_3c0 = ((float) r3g_data_004da63a) * 0.01f;
  value->f_3c4 = ((float) r3g_data_004da63b) * 0.01f;
  return;
}
