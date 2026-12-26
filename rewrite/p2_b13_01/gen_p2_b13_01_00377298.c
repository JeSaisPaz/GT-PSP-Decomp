/* GT PSP EBOOT 0x00377298 - leaf helper */
#include "p2_b13_01.h"
u32 gen_p2_b13_01_00377298(Arg0Object_faeac1 *object)
{
  s32 state;
  u32 word;
  state = FUN_73c9_003770cc(object);
  word = 0xffffffff;
  if (state == 0)
  {
    object->u32_4 = object->u32_4 + (-1);
    word = (u32) GT_LOAD_P(LocalView_p2_b13_01_NestedView_00377298_1, object->ptr_0)->u8_0;
    GT_STORE_P(object->ptr_0 , GT_LOAD_P(LocalView_p2_b13_01_NestedView_00377298_1, object->ptr_0) + 1);
  }
  return word;
}
