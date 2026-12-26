/* GT PSP EBOOT 0x003281c0 - leaf helper */
#include "gen_bulk2_2c_q.h"

u32 *gen_2c_q_003281c0(GenObj_2c_q_arg0_99596e *value, u32 value2)
{
  s32 state;
  u32 *cursor;
  u32 *handle;
  gen_callee_003304e0(gt_u32_from_ptr(value));
  state = gen_callee_003279bc(value, value2);
  handle = 0;
  if ((-1) < state)
  {
    cursor = GT_LOAD_P(u32, *((GT_PTR32(u32) *) (((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((state * 8) + GT_LOAD_P(void, value->f_44)))))))))))))) + 4)));
    handle = cursor + 1;
    if (((*cursor) & 1) == 0)
    {
      *cursor = (*cursor) | 1;
      value->f_4c = value->f_4c + 1;
    }
  }
  gen_callee2_0033057c(value);
  return handle;
}
