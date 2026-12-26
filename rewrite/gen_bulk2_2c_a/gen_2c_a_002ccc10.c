/* GT PSP EBOOT 0x002ccc10 - leaf helper */
#include "gen_bulk2_2c_a.h"

u32 gen_2c_a_002ccc10(GenObj_2c_a_arg0_8c1689 *value)
{
  s32 state;
  GenObj_2c_a_002ccc10_tmp2 *entry;
  s32 offset;
  offset = 0;
  gen_callee_00330888(((void *) value) + 4);
  state = value->f_74;
  entry = (void *) value;
  while (1)
  {
    offset = offset + 1;
    entry->f_74 = 0;
    if (state != 0)
    {
      gen_callee_002f35a0(gt_ptr_from_u32((u32)state));
      gen_callee_00331254(state);
    }
    if (offset == 8)
      break;
    state = entry->f_78;
    entry = ((void *) entry) + 4;
  }

  return gen_callee_00330b24(((void *) value) + 4);
}
