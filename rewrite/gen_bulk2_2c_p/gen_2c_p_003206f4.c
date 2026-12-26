/* GT PSP EBOOT 0x003206f4 - apply a decoder change and notify when its state actually changed */
#include "gen_bulk2_2c_p.h"

void gen_2c_p_003206f4(GenObj_2c_p_arg0_b9aa46 *object, s32 mode)
{
  s32 updated_state;
  s32 initial_state;
  u8 *sync_context;

  sync_context = (u8 *)object + 0x1c;
  gen_callee_003304e0(sync_context);
  if (mode != 0)
  {
    gen_callee_00320a60(object, mode);
  }
  updated_state = object->f_18;
  initial_state = object->f_c;
  gen_callee_0033057c(sync_context);
  if (updated_state == initial_state)
  {
    return;
  }
  gen_callee_00324c74((u8 *)object + 0x70);
  return;
}
