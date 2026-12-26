/* GT PSP EBOOT 0x001435f0 - leaf helper */
#include "r3g_g.h"

void r3g_g_001435f0(void)
{
  float fval;
  r3g_data_004eeea8 = (float) r3g_data_004da06e;
  fval = (((float) r3g_data_004da06d) + r3g_data_004eeea8) + r3g_data_004eeea8;
  r3g_data_004eeec4 = ((float) r3g_data_004da067) * fval;
  r3g_data_004eeee4 = (float) (((u32) r3g_data_004da06c) * 10);
  r3g_data_004eeeb0 = (float) (((u32) r3g_data_004da06b) * 10);
  r3g_data_004eeed4 = (float) (((u32) r3g_data_004da06a) * 10);
  r3g_data_004eeeac = (float) (((u32) r3g_data_004da069) * 10);
  r3g_data_004eeee8 = ((float) r3g_data_004da068) * 0.1f;
  r3g_data_004eeeec = (float) (((u32) r3g_data_004da066) * 5);
  r3g_data_004eeeb4 = (float) (((u32) r3g_data_004da065) * 5);
  r3g_data_004eef04 = ((float) r3g_data_004da064) * 100.0f;
  r3g_data_004eef00 = ((float) r3g_data_004da063) / 100000.0f;
  r3g_data_004eeefc = ((float) r3g_data_004da062) / 100.0f;
  r3g_data_004eeef8 = (float) r3g_data_004da061;
  r3g_data_004eeeb8 = (r3g_data_004eeec4 * ((float) r3g_data_004da060)) / 100.0f;
  r3g_data_004eeebc = (r3g_data_004eeec4 * ((float) r3g_data_004da05f)) / 100.0f;
  r3g_data_004eeea4 = (float) r3g_data_004da06d;
  r3g_data_004eeef0 = ((float) r3g_data_004da05e) / r3g_data_004eeea8;
  r3g_data_004eeec0 = 6000.0f / fval;
  r3g_data_004eeef4 = ((float) r3g_data_004da05a) / 100.0f;
  r3g_data_004eeedc = ((float) r3g_data_004da059) / 980.0f;
  r3g_data_004eeee0 = ((float) r3g_data_004da058) / 980.0f;
  r3g_data_004eeed8 = ((float) r3g_data_004da057) / 100.0f;
  r3g_data_004eeecc = ((float) r3g_data_004da056) / 980.0f;
  r3g_data_004eeed0 = ((float) r3g_data_004da055) / 980.0f;
  r3g_data_004eeec8 = ((float) r3g_data_004da054) / 100.0f;
  return;
}
