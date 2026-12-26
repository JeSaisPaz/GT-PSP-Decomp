/* GT PSP EBOOT 0x001b1d48 - leaf helper */
#include "p2_b06_00.h"
LocalView_p2_b06_00_001b1d48_tmp *gen_p2_b06_00_001b1d48(Arg0Object_0a1e31 *value, s32 value2)
{
  u8 word;
  LocalView_p2_b06_00_001b1d48_tmp *object_ptr;
  s32 offset;
  object_ptr = 0;
  if (GT_LOAD_P(LocalView_p2_b06_00_001b1d48_tmp, value->ptr_124) != 0)
  {
    object_ptr = GT_LOAD_P(void, GT_LOAD_P(LocalView_p2_b06_00_001b1d48_tmp, value->ptr_124)->voidptr_f4);
    offset = 0;
    while ((object_ptr != 0) && (((object_ptr->u32_e0 & 0x1000) != 0) || ((word = offset != value2, offset = offset + 1, word))))
    {
      object_ptr = FUN_91c7_00164a38(object_ptr);
    }

  }
  return object_ptr;
}
