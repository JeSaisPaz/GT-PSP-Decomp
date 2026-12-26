/* GT PSP EBOOT 0x00161ed4 - leaf helper */
#include "b05_ui_r2_00.h"
void gen_b05_ui_r2_00_00161ed4(Arg0Object_774af4 *value, u32 value2)
{
  switch (value2)
  {
    case 0:
      value->f32_dc = GenBitsF32((u32) 0x42340000);
      value->f32_d8 = GenBitsF32((u32) 0x3f000000);
      value->f32_d4 = GenBitsF32((u32) 0);
      return;

    case 1:
      value->f32_dc = GenBitsF32((u32) 0x41b40000);
      value->f32_d8 = GenBitsF32((u32) 0x3f800000);
      value->f32_d4 = GenBitsF32((u32) 0);
      return;

    case 2:
      value->f32_d4 = GenBitsF32((u32) 0x3f000000);
      value->f32_d8 = GenBitsF32((u32) 0x3f800000);
      value->f32_dc = GenBitsF32((u32) 0);
      return;

    default:
      value->f32_dc = GenBitsF32((u32) 0xc1b40000);
      value->f32_d8 = GenBitsF32((u32) 0x3f800000);
      value->f32_d4 = GenBitsF32((u32) 0x3f800000);
      return;

    case 4:
      value->f32_dc = GenBitsF32((u32) 0xc2340000);
      value->f32_d4 = GenBitsF32((u32) 0x3f800000);
      value->f32_d8 = GenBitsF32((u32) 0x3f000000);
      return;

    case 5:
      value->f32_dc = GenBitsF32((u32) 0xc2340000);
      value->f32_d4 = GenBitsF32((u32) 0x3f800000);
      value->f32_d8 = GenBitsF32((u32) 0);
      return;

    case 6:
      value->f32_dc = GenBitsF32((u32) 0x42340000);
      value->f32_d4 = GenBitsF32((u32) 0x3f000000);
      value->f32_d8 = GenBitsF32((u32) 0);
      return;

    case 7:
      value->f32_dc = GenBitsF32((u32) 0x42340000);
      value->f32_d4 = GenBitsF32((u32) 0);
      value->f32_d8 = GenBitsF32((u32) 0);
      return;

    case 8:
      value->f32_dc = GenBitsF32((u32) 0xc1b40000);
      value->f32_d8 = GenBitsF32((u32) 0x3f000000);
      value->f32_d4 = GenBitsF32((u32) 0x3f000000);
      return;

  }

}
