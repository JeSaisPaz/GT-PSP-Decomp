/* GT PSP EBOOT 0x002f0bf8 - leaf helper */
#include "g2x_extra.h"
void gen_g2x_extra_002f0bf8(s32 value, s32 value2)
{
  if ((value == 1) && (value2 == 0xffff))
  {
    gen_data_005430bc = 0x3f800000;
    gen_data_00543080 = 0x3f800000;
    gen_data_00543090 = 0;
    gen_data_005430a0 = 0;
    gen_data_005430b0 = 0;
    gen_data_00543084 = 0;
    gen_data_00543094 = 0x3f800000;
    gen_data_005430a4 = 0;
    gen_data_005430b4 = 0;
    gen_data_00543088 = 0;
    gen_data_00543098 = 0;
    gen_data_005430a8 = 0x3f800000;
    gen_data_005430b8 = 0;
    gen_data_0054308c = 0;
    gen_data_0054309c = 0;
    gen_data_005430ac = 0;
  }
  return;
}
