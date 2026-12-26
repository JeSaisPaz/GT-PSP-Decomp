/* GT PSP EBOOT 0x001c6cf4 - leaf helper */
#include "b07_proj_r2_00.h"
u32 gen_b07_proj_r2_00_001c6cf4(void *value, Arg1Object_682b06 *object2)
{
  Frame_001c6cf4 frame;
  u32 result;
  s32 state;
  void *aux_ptr;
  aux_ptr = GT_LOAD_P(void, object2->voidptr_0);
  state = 0;
  if (aux_ptr != 0)
  {
    result = thunk_FUN_23e6_001c66cc(value, 0);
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
