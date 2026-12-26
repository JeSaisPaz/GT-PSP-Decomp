/* GT PSP EBOOT 0x001b6138 - leaf helper */
#include "p2_b06_01.h"
u32 gen_p2_b06_01_001b6138(void *value, Arg1Object_682b06 *object2)
{
  Frame_001b6138 frame;
  u32 result;
  s32 state;
  void *aux_ptr;
  aux_ptr = GT_LOAD_P(void, object2->voidptr_0);
  state = 0;
  if (aux_ptr != 0)
  {
    result = thunk_FUN_001b5e60(value, 0);
    state = FUN_2973_00272f20(aux_ptr, result);
    if (state == 0)
    {
      FUN_00272aa0(frame.slot_30);
      if (frame.slot_30[0] != 0)
      {
        FUN_f599_00257ad8(value, frame.slot_30[0]);
      }
      FUN_4202_002579ec(frame.slot_30);
      return (u8) (frame.slot_30[0] != 0);
    }
    state = object2->s32_0;
  }
  FUN_f599_00257ad8(value, state);
  return (u8) (1);
}
