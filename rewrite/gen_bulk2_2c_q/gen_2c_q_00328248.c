/* GT PSP EBOOT 0x00328248 - leaf helper */
#include "gen_bulk2_2c_q.h"

u32 gen_2c_q_00328248(GenObj_2c_q_arg0_99596e *value, u32 value2)
{
  s32 state;
  u32 *handle;
  u32 offset;
  gen_callee_003304e0(gt_u32_from_ptr(value));
  state = gen_callee_003279bc(value, value2);
  if ((-1) < state)
  {
    handle = GT_LOAD_P(u32, *((GT_PTR32(u32) *) (((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((state * 8) + GT_LOAD_P(void, value->f_44)))))))))))))) + 4)));
    offset = *handle;
    if ((offset & 1) != 0)
    {
      *handle = offset - 1;
      value->f_4c = value->f_4c + (-1);
    }
  }
  return gen_callee2_0033057c(value);
}
