/* GT PSP EBOOT 0x00164668 - leaf helper */
#include "b05_ui_r2_00.h"
u32 gen_b05_ui_r2_00_00164668(s32 value, Arg1Object_9eba0d *object2, u32 value3)
{
  void *aux_ptr;
  u32 result;
  if ((value == 0) || ((aux_ptr = FUN_001b9608(value), aux_ptr == 0)))
  {
    return 0;
  }
  if ((*((s32 *) (((u8 *) GT_LOAD_P(void, object2->voidptr_0)) + (-0xc)))) == 0)
  {
    result = FUN_001b0754(aux_ptr, value, value3);
    return result;
  }
  result = FUN_001af688(aux_ptr, object2, gt_ptr_from_u32(value3));
  return result;
}
