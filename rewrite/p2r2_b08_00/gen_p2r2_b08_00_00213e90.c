/* GT PSP EBOOT 0x00213e90 - leaf helper */
#include "p2r2_b08_00.h"
void gen_p2r2_b08_00_00213e90(Arg0Object_c8b63b *object, u32 value2, void *value3, void *value4)
{
  if (GT_LOAD_P(LocalView_p2r2_b08_00_NestedView_00213e90_1, object->ptr_0)->s32_0 == 0)
  {
    FUN_602a_001632c8(value2, value3, value4);
    return;
  }
  FUN_650c_001632c8(value2, value4, value3);
  return;
}
