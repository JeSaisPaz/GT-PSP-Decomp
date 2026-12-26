/* GT PSP EBOOT 0x00213cd8 - leaf helper */
#include "p2r2_b08_00.h"
void gen_p2r2_b08_00_00213cd8(Arg0Object_8b2626 *object, u32 value2, void *value3, void *value4, void *value5, void *value6)
{
  if (GT_LOAD_P(LocalView_p2r2_b08_00_NestedView_00213cd8_1, object->ptr_0)->s32_0 == 0)
  {
    FUN_420f_00162b20(value2, value3, value4, value5, value6);
    return;
  }
  FUN_420f_00162b20(value2, value5, value6, value3, value4);
  return;
}
