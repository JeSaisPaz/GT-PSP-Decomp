/* GT PSP EBOOT 0x0010bda4 - leaf helper */
#include "p2r3_b04_00.h"
void gen_p2r3_b04_00_0010bda4(float value_float, Arg1Object_3bfbe2 *value2, void *value3, void *value4, Arg4Object_c95e7a *object5)
{
  u32 value = gt_fpu_bits(value_float);
  LocalView_p2r3_b04_00_0010bda4_tmp *object_ptr;
  s32 offset;
  if ((value3 != 0) && (object5 != 0))
  {
    if (value2->s8_2 == '\0')
    {
      (void) object_ptr;
    }
    else
    {
      value2->u8_2 = 0;
      FUN_002b4870(value3);
      value2->u8_29 = 0xff;
      value2->u8_28 = 0xff;
      offset = 0;
      value2->u8_2a = 0;
      value2->u32_8 = 0;
      value2->u32_18 = 0;
      object_ptr = (void *) value2;
      do
      {
        offset = offset + 1;
        object_ptr->u32_80 = 0xdeadbeef;
        object_ptr = ((void *) object_ptr) + 4;
      }
      while (offset != 2);
      (void) object_ptr;
    }
    /* slot 8 returns a count: blez skips the calls */
    if (GT_LOAD_FN(Vcall_0010bda4_1, GT_LOAD_P(Vtable_0010bda4_object5, object5->ptr_0)->ptr_8)(object5) > 0)
    {
      FUN_0010b90c(value_float, value2, value3, value4);
      FUN_0010bc28(gt_fpu_from_bits(value), value2, value3, value4, object5);
      return;
    }
  }
  return;
}
