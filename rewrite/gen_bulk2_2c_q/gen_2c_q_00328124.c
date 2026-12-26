/* GT PSP EBOOT 0x00328124 - leaf helper */
#include "gen_bulk2_2c_q.h"

u32 gen_2c_q_00328124(GenObj_2c_q_arg0_9710ad *value, u32 value2)
{
  s32 offset;
  u32 offset2;
  u32 *handle;
  u8 *entry;
  gen_callee_003304e0(gt_u32_from_ptr(value));
  offset = gen_callee_003279bc(value, value2);
  if ((-1) < offset)
  {
    entry = GT_LOAD_P(u8, value->f_44) + (offset * 8);
    handle = (u32 *) gt_ptr_from_u32(*((u32 *) (((void *) entry) + 4)));
    offset2 = *handle;
    if ((offset2 & 1) == 0)
    {
      offset = value->f_34;
    }
    else
    {
      offset2 = offset2 - 1;
      *handle = offset2;
      value->f_4c = value->f_4c + (-1);
      offset = value->f_34;
    }
    value->f_34_u32 = (offset + offset2) + 0xc;
    gen_callee2_00327a34(value, entry);
    gen_callee_00327f20(value, handle);
  }
  return gen_callee2_0033057c(value);
}
