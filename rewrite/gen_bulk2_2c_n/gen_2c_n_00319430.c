/* GT PSP EBOOT 0x00319430 - leaf helper */
#include "gen_bulk2_2c_n.h"

u32 gen_2c_n_00319430(GenObj_2c_n_arg0_d30c0f *value, u32 value2, u32 value3, u32 value4)
{
  s32 state;
  s32 state2;
  void *cursor;
  gen_callee_003304e0(((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) value))))))))))))) + 4);
  (void) value2;
  state = gen_callee_00319080(value, 0, value3, value4);
  if ((-1) < state)
  {
    state2 = value->f_34 + (-1);
    cursor = GT_LOAD_P(void, value->f_2c) + (state * 0x10);
    if (state != state2)
    {
      gen_callee2_00375bac(cursor, cursor + 0x10, (state2 * 0x10) + (-0x10));
      state2 = value->f_34 + (-1);
    }
    value->f_34 = state2;
  }
  return gen_callee_0033057c(((void *) value) + 4);
}
