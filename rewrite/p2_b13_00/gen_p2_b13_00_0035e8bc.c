/* GT PSP EBOOT 0x0035e8bc - leaf helper */
#include "p2_b13_00.h"
u32 gen_p2_b13_00_0035e8bc(Arg0Object_52e45d *value, u32 value2, u32 value3, u32 value4)
{
  s32 state;
  u32 result;
  state = FUN_0035e884(value, value2, value3, value4);
  result = 1;
  if (state == 0)
  {
    result = GT_LOAD_FN(Vcall_0035e8bc_1, GT_LOAD_P(Vtable_0035e8bc_obj1, ((LocalView_p2_b13_00_0035e8bc_obj1 *) GT_LOAD_P(void, value->voidptr_8))->ptr_0)->ptr_18)(GT_LOAD_P(void, value->voidptr_8), value2, value3, value4);
  }
  return result;
}
