/* GT PSP EBOOT 0x002c3d34 - leaf helper */
#include "g2x_extra.h"
void gen_g2x_extra_002c3d34(Arg0Object_edef13 *value)
{
  void *aux_ptr;
  float value_f;
  aux_ptr = ((void *) value) + 8;
  while (((u8) value->s8_568) != '\0')
  {
    if ((value->u8_565 == '\0') && (value->s32_584 != 0))
    {
      value_f = GenMulF(GenMulF(value->f32_550, value->f32_554), value->f32_558);
      fn_str_setvolume_002eca74(value_f, value_f, value->u32_598);
      fn_sgxpsp_002ecb78(value->u32_598, value->s32_588 + (value->s32_580 * value->s32_58c), value->u32_5a0, 1);
      FUN_00320a60(((void *) value) + 0x578, 1);
      if (value->s8_594 != '\0')
      {
        FUN_00330888(aux_ptr);
        value->u8_594 = 0;
        FUN_00330c1c(aux_ptr);
        FUN_b73d_00330b24(aux_ptr);
      }
      FUN_002c2f3c(GenBitsF32((u32) 0x3cbe37c6), value);
      FUN_002c393c(value, 0x400);
    }
    else
    {
      sceKernelDelayThread_0032a2b8(100000);
    }
  }

  return;
}
