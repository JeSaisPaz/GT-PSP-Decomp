/* GT PSP EBOOT 0x001b1cd4 - leaf helper */
#include "p2r5_b06_00.h"
s32 p2r5_p2r5_b06_00_001b1cd4(Arg0Object_a099f7 *value, void *value2)
{
  LocalView_p2r5_b06_00_001b1cd4_tmp *object_ptr;
  s32 offset;
  if (GT_LOAD_P(LocalView_p2r5_b06_00_001b1cd4_tmp, value->ptr_124) != 0)
  {
    object_ptr = GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r5_b06_00_001b1cd4_tmp, value->ptr_124)->voidptr_f4);
    offset = -1;
    if (object_ptr != 0)
    {
      while (((object_ptr->u32_e0 & 0x1000) != 0) || ((offset = offset + 1, object_ptr != value2)))
      {
        object_ptr = FUN_91c7_00164a38(object_ptr);
        if (object_ptr == 0)
        {
          return offset;
        }
      }

      return offset;
    }
  }
  return -1;
}
