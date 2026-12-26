/* GT PSP EBOOT 0x00344398 - leaf helper */
#include "p2r4_b13_00.h"
LocalView_p2r4_b13_00_00344398_ptr *gen_p2r4_b13_00_00344398(Arg0Object_82677e *value, s32 value2)
{
  LocalView_p2r4_b13_00_00344398_ptr *object_ptr;
  u32 result;
  object_ptr = FUN_1469_00328b18(value->u32_28, 0x44, 0x10);
  if (object_ptr != 0)
  {
    FUN_0033ba98(((void *) object_ptr) + 4);
    FUN_5ca4_0033ba98(((u8 *) object_ptr) + 0x1a);
    object_ptr->u32_0 = 0;
    FUN_0033b838(((void *) object_ptr) + 4);
    FUN_5ca4_0033b838(((u8 *) object_ptr) + 0x1a);
    object_ptr->u8_30 = 0;
    object_ptr->u8_31 = 0;
    object_ptr->u8_32 = 0;
    object_ptr->u32_34 = 0;
    object_ptr->u32_38 = 0;
    object_ptr->u32_3c = 0;
    object_ptr->u32_40 = 0;
  }
  if (value2 != 0)
  {
    result = FUN_92ff_00328b18(value->u32_28, value2, 0x10);
    object_ptr->u32_40 = result;
  }
  return object_ptr;
}
