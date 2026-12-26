/* GT PSP EBOOT 0x00214010 - leaf helper */
#include "p2r2_b08_00.h"
void gen_p2r2_b08_00_00214010(Arg0Object_f116fa *object, u32 value2, void *value3, void *value4, void *value5, void *value6)
{
  if (GT_LOAD_P(LocalView_p2r2_b08_00_NestedView_00214010_1, object->ptr_0)->s32_0 == 0)
  {
    FUN_257a_0016635c(value2, value3, value4, value5, value6);
    return;
  }
  FUN_b5f3_0016635c(value2, value4, value3, value6, value5);
  return;
}
