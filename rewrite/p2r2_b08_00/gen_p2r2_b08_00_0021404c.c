/* GT PSP EBOOT 0x0021404c - leaf helper */
#include "p2r2_b08_00.h"
void gen_p2r2_b08_00_0021404c(Arg0Object_4c908d *object, u32 value2, void *value3, void *value4)
{
  if (GT_LOAD_P(LocalView_p2r2_b08_00_NestedView_0021404c_1, object->ptr_0)->s32_0 == 0)
  {
    FUN_7f4e_0016635c(value2, value3, value4, 0, 0);
    return;
  }
  FUN_7f4e_0016635c(value2, value4, value3, 0, 0);
  return;
}
