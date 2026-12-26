/* GT PSP EBOOT 0x00113b60 - leaf helper */
#include "p2r8_b04_00.h"
void p2r8_p2r8_b04_00_00113b60(Arg0Object_a73d84 *object, u32 value2)
{
  LocalView_p2r8_b04_00_00113b60_tmp *object_ptr;
  u32 result;
  s32 state;
  state = FUN_00113888(object);
  if (((state != 1) && ((state = FUN_77e4_00113898(object), state != 1))) && ((state = GT_LOAD_FN(Vcall_00113b60_1, GT_LOAD_P(Vtable_00113b60_object, object->ptr_0)->ptr_24)(object, 0), (-1) < state)))
  {
    FUN_001138a0(object);
    result = GT_LOAD_FN(Vcall_00113b60_1, GT_LOAD_P(Vtable_00113b60_object, object->ptr_0)->ptr_24)(object, 0);
    object_ptr = FUN_000d65f4(value2, result);
    if ((object_ptr != 0) && (((u8) object_ptr->s8_b) != '\0'))
    {
      FUN_00113ab0(object);
      return;
    }
  }
  return;
}
