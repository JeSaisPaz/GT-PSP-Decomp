/* GT PSP EBOOT 0x00324470 - leaf helper */
#include "gen_bulk2_2c_p.h"

u32 gen_2c_p_00324470(GenObj_2c_p_arg0_a84e94 *value)
{
  s32 offset;
  s32 offset2;
  void *handle;
  gen_callee_003233cc(value);
  gen_callee_00323384(value);
  gen_callee_00323460(value);
  offset2 = value->f_64;
  handle = GT_LOAD_P(void, value->f_5c);
  while (offset2 != 0)
  {
    offset = gen_callee_0032411c(value, handle, offset2);
    offset2 = offset2 - offset;
    handle = ((u8 *) handle) + offset;
    if (offset < 0)
    {
      return 0;
    }
  }

  offset2 = gen_callee3_003233a0(value, 0x100);
  if (offset2 == 0)
  {
    return 0;
  }
  gen_callee2_0032340c(value, 0x100);
  gen_callee_00323780(value);
  offset2 = gen_callee_00323c28(value);
  if (offset2 == 0)
  {
    return 0;
  }
  return 1;
}
