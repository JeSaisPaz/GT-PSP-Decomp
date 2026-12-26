/* GT PSP EBOOT 0x003713bc - leaf helper */
#include "p2r9s_b13_01.h"
u32 p2r9s_p2r9s_b13_01_003713bc(Arg0Object_af6a9d *object, u32 value2)
{
  Frame_003713bc frame;
  s32 state;
  s32 status;
  u32 result;
  u32 call_result;
  FnPtr_003713bc_ptr word;
  word = (FnPtr_003713bc_ptr) ((__INTPTR_TYPE__) object->u32_c);
  call_result = object->u32_10;
  do
  {
    state = FUN_61ae_0036f94c(value2, frame.slot_a00);
    result = 10;
    if (state != 0)
    {
      if (state != 5)
      {
        return 2;
      }
      result = 0x1a;
    }
    status = (*word)(1, result, object->u32_0, object->u32_4, object, value2, call_result);
    if (status != 0)
    {
      return 2;
    }
    if (state == 5)
    {
      return 5;
    }
    if (GT_LOAD_FN(GenCode, frame.slot_50) != 0)
    {
      state = ((u32 (*)(u32, u32, u32, u32, void *, u32)) ((__INTPTR_TYPE__) (*GT_LOAD_FN(GenCode, frame.slot_50))))(1, 10, object->u32_0, object->u32_4, object, value2);
      if (state == 7)
      {
        return 7;
      }
      if (state != 8)
      {
        return 2;
      }
    }
    FUN_00371204(value2, frame.slot_a00);
  }
  while (1);
}
