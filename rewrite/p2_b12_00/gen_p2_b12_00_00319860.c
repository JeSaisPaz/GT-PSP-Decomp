/* GT PSP EBOOT 0x00319860 - leaf helper */
#include "p2_b12_00.h"
#include "../include/gt_fpu.h"
s32 gen_p2_b12_00_00319860(u32 value, u32 value2)
{
  LocalView_p2_b12_00_00319860_ptr *object_ptr;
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
        value2 = (u32) gt_fpu_trunc_w((float) object_ptr->f32_8);
        break;

      case 5:
        value2 = (u32) FUN_2dd3_0036ddc8(gt_fpu_bits(object_ptr->f32_8), object_ptr->u32_c);

    }

  }
  return value2;
}
