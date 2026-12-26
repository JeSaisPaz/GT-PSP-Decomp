/* GT PSP EBOOT 0x0037164c - leaf helper */
#include "p2r9s_b13_01.h"
u32 p2r9s_p2r9s_b13_01_0037164c(Arg0Object_1463b8 *object, Arg1Object_95fa9e *value2)
{
  Frame_0037164c frame;
  s32 state;
  u32 status;
  do
  {
    state = FUN_0036f94c(value2, frame.slot_9f0);
    status = 4;
    if (((u32) value2->s32_4d0) != object->u32_10)
    {
      status = 0;
    }
    if (state != 0)
    {
      return 2;
    }
    if (GT_LOAD_FN(GenCode, frame.slot_40) != 0)
    {
      state = ((u32 (*)(u32, u32, u32, u32, void *, void *)) ((__INTPTR_TYPE__) (*GT_LOAD_FN(GenCode, frame.slot_40))))(1, status | 2, object->u32_0, object->u32_4, object, value2);
      if (state == 7)
      {
        return 7;
      }
      if (state != 8)
      {
        return 2;
      }
    }
    if (status != 0)
    {
      FUN_73c9_00373b04(value2);
    }
    FUN_6c6e_00371204(value2, frame.slot_9f0);
  }
  while (1);
}
