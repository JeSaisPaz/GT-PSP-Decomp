/* GT PSP EBOOT 0x001b1bd8 - leaf helper */
#include "p2_b06_00.h"
s32 gen_p2_b06_00_001b1bd8(Arg0Object_4e40db *value, s32 value2)
{
  LocalView_p2_b06_00_001b1bd8_tmp *object_ptr;
  s32 offset;
  if (GT_LOAD_P(LocalView_p2_b06_00_001b1bd8_tmp, value->ptr_124) != 0)
  {
    offset = 0;
    object_ptr = GT_LOAD_P(void, GT_LOAD_P(LocalView_p2_b06_00_001b1bd8_tmp, value->ptr_124)->voidptr_f4);
    while (object_ptr != 0)
    {
      if ((object_ptr->u32_e0 & 0x1000) == 0)
      {
        if (value2 <= offset)
        {
          return offset;
        }
        offset = offset + 1;
      }
      object_ptr = FUN_e85b_00164a38(object_ptr);
    }

  }
  return -1;
}
