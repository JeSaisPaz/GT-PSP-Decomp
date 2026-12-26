/* GT PSP EBOOT 0x00360c80 - leaf helper */
#include "p2r7_b13_00.h"
u32 p2r7_p2r7_b13_00_00360c80(Arg0Object_fa9303 *object)
{
  s32 result;
  result = FUN_003582b0(gen_arrs32_0056e1d4);
  return *((u32 *) ((result * 4) + GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r7_b13_00_NestedView_00360c80_1, object->ptr_0)->voidptr_4)));
}
