/* GT PSP EBOOT 0x001b8ff0 - leaf helper */
#include "p2_b06_01.h"
void *gen_p2_b06_01_001b8ff0(void *value, Arg1Object_d3fb6b *value2)
{
  Frame_001b8ff0 frame;
  u32 result;
  LocalView_p2_b06_01_001b8ff0_tmp2 *object_ptr;
  object_ptr = GT_LOAD_P(LocalView_p2_b06_01_001b8ff0_tmp2, value2->ptr_3c);
  if ((object_ptr == 0) || (object_ptr->s32_4 == 0))
  {
    result = FUN_73c9_00277db0(value2);
    FUN_bf3f_00381eb8(value, result, frame.slot_20);
  }
  else
  {
    if (object_ptr->s32_4 == 0)
    {
      object_ptr = 0;
    }
    FUN_7300_001b8e20(value, object_ptr, 0, gen_arru8_004a1da8);
  }
  return value;
}
