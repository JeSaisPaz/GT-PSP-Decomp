/* GT PSP EBOOT 0x003235a4 - run and consume the decoder state machine until it becomes idle */
#include "gen_bulk2_2c_p.h"

void gen_2c_p_003235a4(GenObj_2c_p_arg0_9daef1 *object)
{
  u32 state_value;
  u32 raw_state;
  s32 forward_count;
  u32 consumed;

  state_value = (u32)object->f_3e_u16;
  do
  {
    state_value = state_value & 0xffff;
    if (state_value == 1)
    {
      gen_callee_00323474(object, object->f_3c);
      gen_callee_00323444(object, object->f_3c);
      object->f_3e_u16 = 0;
      return;
    }
    if (state_value == 0)
    {
      object->f_3e_u16 = 0;
      return;
    }
    if (state_value == 2)
    {
      gen_callee2_00323474(object, object->f_3c);
      gen_callee_00323444(object, object->f_3c);
      gen_callee_00323474(object, object->f_3c);
      gen_callee_00323444(object, object->f_3c);
      object->f_3e_u16 = 0;
      return;
    }
    gen_callee2_00323474(object, 0x10);
    gen_callee_00323444(object, 0x10);
    raw_state = (u32)object->f_3e_u16;
    forward_count = 3;
    consumed = 6;
    if (raw_state < 7)
    {
      forward_count = (s32)(raw_state - 3);
      consumed = raw_state;
    }
    gen_callee2_00323474(object, (u8)forward_count);
    state_value = (u32)object->f_3e_u16 - consumed;
    object->f_3e = (s16)state_value;
  }
  while (1);
}
