/* GT PSP EBOOT 0x0020c9ec - leaf helper */
#include "p2_b08_00.h"
void gen_p2_b08_00_0020c9ec(Arg0Object_169eed *value)
{
  u32 word;
  LocalView_p2_b08_00_0020c9ec_tmp2 *object_ptr;
  word = value->u32_60;
  value->u32_60 = word | 0x80000;
  if ((word & 0x40000) != 0)
  {
    return;
  }
  object_ptr = GT_LOAD_P(LocalView_p2_b08_00_0020c9ec_tmp2, value->ptr_74);
  value->u32_60 = word | 0xc0000;
  if ((object_ptr == 0) || (object_ptr->s32_4 == 0))
  {
    object_ptr = 0;
  }
  FUN_0020c820(value, object_ptr);
  return;
}
