/* GT PSP EBOOT 0x0020ca3c - leaf helper */
#include "p2_b08_00.h"
void gen_p2_b08_00_0020ca3c(Arg0Object_e92a84 *value)
{
  u32 word;
  u32 data_word;
  LocalView_p2_b08_00_0020ca3c_tmp3 *object_ptr;
  data_word = value->u32_60;
  word = data_word & 0xfff7ffff;
  value->u32_60 = word;
  if ((data_word & 0x40000) != 0)
  {
    return;
  }
  object_ptr = GT_LOAD_P(LocalView_p2_b08_00_0020ca3c_tmp3, value->ptr_74);
  value->u32_60 = word | 0x40000;
  if ((object_ptr == 0) || (object_ptr->s32_4 == 0))
  {
    object_ptr = 0;
  }
  FUN_0020c820(value, object_ptr);
  return;
}
