/* GT PSP EBOOT 0x00319a9c - leaf helper */
#include "p2r9s_b12_00.h"
u64 p2r9s_p2r9s_b12_00_00319a9c(u32 value, u32 value2, u32 value3, u32 value4)
{
  LocalView_p2r9s_b12_00_00319a9c_ptr *object_ptr;
  u64 result;
  (void) value2;
  result = (((u64) value4) << 32) | ((u32) value3);
  object_ptr = (void *) FUN_00319eb4(gen_arru8_00564a94, value);
  if ((object_ptr != 0) && ((object_ptr = (void *) GT_LOAD_P(void, object_ptr->voidptr_0), result = (((u64) value4) << 32) | ((u32) value3), object_ptr != 0)))
  {
    result = (((u64) value4) << 32) | ((u32) value3);
    switch (object_ptr->u32_0)
    {
      case 0:
        result = (u64) ((s32) object_ptr->u32_8);
        break;

      case 1:
        result = (u64) ((u32) object_ptr->u32_8);
        break;

      case 2:

      case 3:
        result = object_ptr->u64_8;
        break;

      case 4:
        result = FUN_0036b37c(gt_fpu_from_bits(object_ptr->u32_8));
        break;

      case 5:
        result = FUN_0036b1b8(object_ptr->u32_8, object_ptr->u32_c);

    }

  }
  return result;
}
/* gt-local-literal: compiler-generated switch jump table */
