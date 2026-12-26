/* GT PSP EBOOT 0x00214088 - leaf helper */
#include "p2r2_b08_00.h"
void gen_p2r2_b08_00_00214088(Arg0Object_efebfc *object, u32 value2, void *value3, void *value4)
{
  if (GT_LOAD_P(LocalView_p2r2_b08_00_NestedView_00214088_1, object->ptr_0)->s32_0 == 0)
  {
    FUN_02e9_0016635c(value2, 0, 0, value3, value4);
    return;
  }
  FUN_02e9_0016635c(value2, 0, 0, value4, value3);
  return;
}
