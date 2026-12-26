/* GT PSP EBOOT 0x001f6ec0 - leaf helper */
#include "b07_proj_03.h"
s32 gen_b07_proj_03_001f6ec0(Arg0Object_4efae4 *object)
{
  if (((GT_LOAD_P(u8, object->ptr_4) - ((u8 *) GT_LOAD_P(LocalView_b07_proj_03_NestedView_001f6ec0_1, object->ptr_0))) >> 5) == 1)
  {
    return GT_LOAD_P(LocalView_b07_proj_03_NestedView_001f6ec0_1, object->ptr_0)->s32_10;
  }
  return object->s32_c;
}
