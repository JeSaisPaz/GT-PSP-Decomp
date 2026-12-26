/* GT PSP EBOOT 0x001b1b3c - leaf helper */
#include "p2_b06_00.h"
s32 gen_p2_b06_00_001b1b3c(Arg0Object_130732 *value, s32 value2)
{
  s32 offset;
  s32 state;
  LocalView_p2_b06_00_001b1b3c_tmp3 *object_ptr;
  if (GT_LOAD_P(LocalView_p2_b06_00_001b1b3c_tmp3, value->ptr_124) != 0)
  {
    offset = FUN_001fc8bc(gt_ptr_from_u32(*((u32 *) (((u8 *) value) + 0x124))));
    offset = offset + (-1);
    for (object_ptr = GT_LOAD_P(void, GT_LOAD_P(LocalView_p2_b06_00_001b1b3c_tmp3, value->ptr_124)->voidptr_f8); object_ptr != 0; object_ptr = FUN_91c7_00161bcc(object_ptr))
    {
      if ((object_ptr->u32_e0 & 0x1000) == 0)
      {
        if ((offset <= value2) && ((state = FUN_73c9_001620e8(object_ptr), state == 0)))
        {
          return offset;
        }
        offset = offset + (-1);
      }
    }

  }
  return -1;
}
