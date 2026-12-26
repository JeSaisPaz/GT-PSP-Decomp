/* GT PSP EBOOT 0x001dc188 - leaf helper */
#include "p2r9g_b07_00.h"
void p2r9g_p2r9g_b07_00_001dc188(Arg0Object_36a95c *value)
{
  u32 dec_x;
  u32 dec_y;
  u32 sel_x;
  u32 sel_y;
  float inv_x;
  float inv_y;
  float span_x;
  float span_y;
  dec_x = (u32) value->u8_208 - 1;
  sel_x = value->u8_20a;
  if ((s32) dec_x < (s32) sel_x)
  {
    value->u8_20a = (u8) dec_x;
    sel_x = dec_x;
  }
  inv_x = GenDivF(1.0f, (float) value->u8_208);
  dec_y = (u32) value->u8_209 - 1;
  sel_y = value->u8_20b;
  if ((s32) dec_y < (s32) sel_y)
  {
    value->u8_20b = (u8) dec_y;
    sel_y = dec_y;
  }
  inv_y = GenDivF(1.0f, (float) value->u8_209);
  value->f32_1e8 = GenMulF(inv_x, (float) (sel_x & 0xff));
  span_x = GenMulF(inv_x, (float) (value->u8_20a + 1));
  value->f32_1f0 = span_x;
  value->f32_1f8 = span_x;
  span_y = GenMulF(inv_y, (float) (value->u8_209 + 1));
  value->f32_200 = GenMulF(inv_x, (float) value->u8_20a);
  value->f32_204 = span_y;
  value->f32_1ec = GenMulF(inv_y, (float) (sel_y & 0xff));
  value->f32_1f4 = GenMulF(inv_y, (float) value->u8_20b);
  value->f32_1fc = span_y;
  FUN_001dc0e4(value);
  return;
}
