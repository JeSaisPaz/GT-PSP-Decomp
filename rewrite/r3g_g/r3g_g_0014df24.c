/* GT PSP EBOOT 0x0014df24 - leaf helper */
#include "r3g_g.h"

void r3g_g_0014df24(void)
{
  r3g_data_004da10c = 100.0f / (((float) r3g_data_004da244) * 60.0f);
  r3g_data_004da120 = 100.0f / (((float) r3g_data_004da249) * 60.0f);
  r3g_data_004da110 = 100.0f / (((float) r3g_data_004da245) * 60.0f);
  r3g_data_004da114 = 100.0f / (((float) r3g_data_004da246) * 60.0f);
  r3g_data_004da118 = 100.0f / (((float) r3g_data_004da247) * 60.0f);
  r3g_data_004da11c = 100.0f / (((float) r3g_data_004da248) * 60.0f);
  if (1.0f < r3g_data_004da10c)
  {
    r3g_data_004da10c = 1.0f;
  }
  if (1.0f < r3g_data_004da110)
  {
    r3g_data_004da110 = 1.0f;
  }
  if (1.0f < r3g_data_004da114)
  {
    r3g_data_004da114 = 1.0f;
  }
  if (1.0f < r3g_data_004da118)
  {
    r3g_data_004da118 = 1.0f;
  }
  if (1.0f < r3g_data_004da11c)
  {
    r3g_data_004da11c = 1.0f;
  }
  if (1.0f < r3g_data_004da120)
  {
    r3g_data_004da120 = 1.0f;
  }
  r3g_data_004ef018 = ((float) (((u32) r3g_data_004da3f2) * 10)) * 0.2777778f;
  r3g_data_004da108 = ((float) r3g_data_004da230) * 0.01f;
  r3g_data_004ef010 = ((float) (((u32) r3g_data_004da3f3) * 10)) * 0.2777778f;
  r3g_data_004ef014 = ((float) r3g_data_004da3f1) * 0.01f;
  r3g_data_004eefec = gt_fpu_from_bits(0x3de3c879);
  r3g_data_004eeff0 = gt_fpu_from_bits(0x3e2ad65b);
  r3g_data_004eeff4 = gt_fpu_bits(r3g_data_004da114);
  r3g_data_004eeff8 = gt_fpu_bits(r3g_data_004da118);
  r3g_data_004eeffc = gt_fpu_bits(r3g_data_004da11c);
  r3g_data_004ef000 = gt_fpu_bits(r3g_data_004da120);
  if (r3g_data_004ef018 < 2.777778f)
  {
    r3g_data_004ef018 = 2.777778f;
  }
  if (r3g_data_004ef010 < 2.777778f)
  {
    r3g_data_004ef010 = 2.777778f;
  }
  r3g_data_004ef004 = ((float) r3g_data_004da3f6) * 0.017453292f;
  r3g_data_004ef008 = ((float) r3g_data_004da3f4) * 0.01f;
  if (r3g_data_004ef004 == 0.0f)
  {
    r3g_data_004ef004 = 0.7853982f;
  }
  r3g_data_004eef90 = ((float) r3g_data_004da68c) * 0.1f;
  r3g_data_004ef00c = ((float) r3g_data_004da3f7) * 0.017453292f;
  r3g_data_004eef88 = ((float) r3g_data_004da689) * 0.1f;
  r3g_data_004eef8c = ((float) r3g_data_004da688) * 0.1f;
  r3g_callee_0014d944(&r3g_data_004ef23c, &r3g_data_004da24c);
  r3g_callee_0014d944(&r3g_data_004ef12c, &r3g_data_004da2a0);
  r3g_callee_0014d944(&r3g_data_004ef01c, &r3g_data_004da2f4);
  r3g_data_004da12c = ((float) r3g_data_004da400) * 0.017453292f;
  r3g_data_004da128 = ((float) r3g_data_004da401) * 0.017453292f;
  r3g_data_004da124 = ((float) r3g_data_004da402) * 0.017453292f;
  if (r3g_data_004da405 == 0)
  {
    r3g_data_004da104 = 0.00012207031f;
  }
  else
  {
    r3g_data_004da104 = 900.0f / (((float) (((u32) r3g_data_004da405) * 0x3c)) * 8192.0f);
  }
  if (r3g_data_004da406 == 0)
  {
    r3g_data_004da100 = 0.00012207031f;
  }
  else
  {
    r3g_data_004da100 = 900.0f / (((float) (((u32) r3g_data_004da406) * 0x3c)) * 8192.0f);
  }
  r3g_data_004eef94 = ((float) r3g_data_004da40d) * 0.00017453292f;
  r3g_data_004eef98 = r3g_data_004da40c;
  r3g_callee_0015ca48(&r3g_data_004eefdc, r3g_data_004da23e, r3g_data_004da23f);
  r3g_callee_0015ca48(&r3g_data_004eefcc, r3g_data_004da240, r3g_data_004da241);
  r3g_callee_0015ca48(&r3g_data_004eefbc, r3g_data_004da242, r3g_data_004da243);
  r3g_callee_0015ca48(&r3g_data_004eefac, r3g_data_004da410, r3g_data_004da411);
  r3g_callee_0015ca48(&r3g_data_004eef9c, r3g_data_004da414, r3g_data_004da415);
  return;
}
