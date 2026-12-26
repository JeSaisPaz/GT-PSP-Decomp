/* GT PSP EBOOT 0x00327a7c - leaf helper */
#include "gen_bulk2_2c_q.h"

GenObj_2c_q_00327a7c_ptr *gen_2c_q_00327a7c(GenObj_2c_q_arg0_e95eba *value)
{
  u32 result;
  GenObj_2c_q_00327a7c_ptr *entry;
  void *handle;
  void *handle2;
  s32 offset;
  offset = value->f_28;
  while (1)
  {
    if (offset == 0)
    {
      offset = 1;
    }
    value->f_28 = offset + 1;
    result = gen_callee_003279bc(value, offset);
    if (((s32) result) < 0)
      break;
    offset = value->f_28;
  }

  handle2 = GT_LOAD_P(GenObj_2c_q_00327a7c_ptr, value->f_44);
  handle = ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) handle2)))))))))))) + (-8);
  GT_STORE_P(value->f_44 , handle);
  gen_callee_00375bac(handle, handle2, (~result) * 8);
  entry = (void *) ((u8 *) GT_LOAD_P(GenObj_2c_q_00327a7c_ptr, value->f_44) + ((s32) ((~result) * 8)));
  value->f_48 = value->f_48 + 1;
  entry->f_0 = offset;
  entry->f_4 = 0;
  return entry;
}
