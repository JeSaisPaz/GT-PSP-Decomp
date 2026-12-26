/* GT PSP EBOOT 0x00213bd0 - leaf helper */
#include "p2r2_b08_00.h"
void gen_p2r2_b08_00_00213bd0(Arg0Object_04680a *object, u32 value2)
{
  FUN_00213b28(object, value2);
  object->s32_4 = 0;
  object->s32_8 = 0;
  object->s32_c = 0;
  GT_LOAD_P(LocalView_p2r2_b08_00_NestedView_00213bd0_1, object->ptr_0)->u32_10 = 0;
  GT_LOAD_P(LocalView_p2r2_b08_00_NestedView_00213bd0_1, object->ptr_0)->u32_c = 0;
  return;
}
