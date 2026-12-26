/* GT PSP EBOOT 0x001b69b4 - leaf helper */
#include "p2_b06_01.h"
LocalView_p2_b06_01_001b69b4_tmp2 *gen_p2_b06_01_001b69b4(Arg0Object_8bec15 *value)
{
  u32 word;
  LocalView_p2_b06_01_001b69b4_tmp2 *object_ptr;
  object_ptr = GT_LOAD_P(LocalView_p2_b06_01_001b69b4_tmp2, value->ptr_4c);
  if (object_ptr != 0)
  {
    word = object_ptr->u32_60;
    while (((word & 8) == 0) && ((object_ptr = GT_LOAD_P(LocalView_p2_b06_01_001b69b4_tmp2, object_ptr->ptr_4c), object_ptr != 0)))
    {
      word = object_ptr->u32_60;
    }

  }
  return object_ptr;
}
