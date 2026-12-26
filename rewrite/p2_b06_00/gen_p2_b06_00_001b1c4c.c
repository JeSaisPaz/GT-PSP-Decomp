/* GT PSP EBOOT 0x001b1c4c - leaf helper */
#include "p2_b06_00.h"
void gen_p2_b06_00_001b1c4c(Arg0Object_7d6f18 *value, s32 value2)
{
  LocalView_p2_b06_00_001b1c4c_tmp *object_ptr;
  if (GT_LOAD_P(LocalView_p2_b06_00_001b1c4c_tmp, value->ptr_124) != 0)
  {
    for (object_ptr = GT_LOAD_P(void, GT_LOAD_P(LocalView_p2_b06_00_001b1c4c_tmp, value->ptr_124)->voidptr_f4); object_ptr != 0; object_ptr = FUN_91c7_00164a38(object_ptr))
    {
      if ((object_ptr->u32_e0 & 0x1000) == 0)
      {
        FUN_001647d8(object_ptr, 0);
      }
    }

  }
  if (value2 == 0)
  {
    return;
  }
  FUN_579e_001647d8(value2, 1);
  return;
}
