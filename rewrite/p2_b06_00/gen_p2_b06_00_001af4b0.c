/* GT PSP EBOOT 0x001af4b0 - leaf helper */
#include "p2_b06_00.h"
void gen_p2_b06_00_001af4b0(Arg0Object_cec01a *value, u32 value2_word)
{
  u8 value2 = (u8) value2_word;
  LocalView_p2_b06_00_001af4b0_tmp *object_ptr;
  for (object_ptr = GT_LOAD_P(LocalView_p2_b06_00_001af4b0_tmp, value->ptr_f4); object_ptr != 0; object_ptr = GT_LOAD_P(LocalView_p2_b06_00_001af4b0_tmp, object_ptr->ptr_54))
  {
    FUN_003f91d0(object_ptr, value2);
  }

  return;
}
