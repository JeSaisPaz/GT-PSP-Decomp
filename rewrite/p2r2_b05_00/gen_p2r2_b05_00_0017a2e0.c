/* GT PSP EBOOT 0x0017a2e0 - leaf helper */
#include "p2r2_b05_00.h"
void gen_p2r2_b05_00_0017a2e0(Arg0Object_110af5 *value)
{
  value->u8_205 = 0;
  if (gen_data_00565524 == 10)
  {
    value->f32_238 = GenBitsF32((u32) 0x40c00000);
  }
  else
  {
    if (((s32) gen_data_00565524) < 0xb)
    {
      if (gen_data_00565524 == 0)
      {
        value->f32_238 = GenBitsF32((u32) 0x40e00000);
        goto label_1;
      }
    }
    else
      if (((s32) gen_data_00565524) < 0xd)
    {
      value->f32_238 = GenBitsF32((u32) 0x40a00000);
      goto label_1;
    }
    value->f32_238 = GenBitsF32((u32) 0x41340000);
  }
  label_1:
  value->u32_234 = 0;

  value->f32_238 = GenMulF(value->f32_238, GenMulF(value->f32_200, 0.5f));
  if (value->s32_1ec == 3)
  {
    value->u8_206 = 0x14;
    return;
  }
  value->u8_206 = 0;
  return;
}
