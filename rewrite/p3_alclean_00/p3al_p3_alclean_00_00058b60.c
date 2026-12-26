/* GT PSP EBOOT 0x00058b60 - leaf helper */
#include "p3_alclean_00.h"
u32 p3al_p3_alclean_00_00058b60(Arg0Object_542829 *object, s32 value2)
{
  u32 word;
  word = 0xffffffff;
  if ((-1) < value2)
  {
    word = 0xffffffff;
    if (value2 < ((s32 *) GT_LOAD_P(LocalView_p3_alclean_00_NestedView_00058b60_1, object->ptr_0))[1])
    {
      word = *((u32 *) (((value2 * 0x188) + GT_LOAD_P(void, GT_LOAD_P(LocalView_p3_alclean_00_NestedView_00058b60_1, object->ptr_0)->voidptr_0)) + 0x1c));
    }
  }
  return word;
}
