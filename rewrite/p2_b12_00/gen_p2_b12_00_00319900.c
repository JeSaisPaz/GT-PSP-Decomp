/* GT PSP EBOOT 0x00319900 - leaf helper */
#include "p2_b12_00.h"
#include "../include/gt_fpu.h"
u32 gen_p2_b12_00_00319900(u32 value, u32 value2)
{
  LocalView_p2_b12_00_00319900_ptr *object_ptr;
  float value_f;
  object_ptr = FUN_00319eb4(gen_arru8_00564a94, value);
  if ((object_ptr != 0) && ((object_ptr = GT_LOAD_P(void, object_ptr->voidptr_0), object_ptr != 0)))
  {
    switch (object_ptr->u32_0)
    {
      case 0:

      case 1:

      case 2:

      case 3:
        value2 = gt_fpu_bits(object_ptr->f32_8);
        break;

      case 4:
        value_f = (float) object_ptr->f32_8;
        value2 = (u32) gt_fpu_trunc_w(value_f);
        if (2.1474836e+09f <= value_f)
      {
        value2 = (u32) (gt_fpu_trunc_w(GenSubF(value_f, 2.1474836e+09f)) | 0x80000000);
      }
        break;

      case 5:
        value2 = (u32) FUN_0036b110(gt_fpu_bits(object_ptr->f32_8), object_ptr->u32_c);

    }

  }
  return value2;
}
