/* GT PSP EBOOT 0x0033bb28 - leaf helper */
#include "gen_bulk2_2c_u_nt.h"

u32 gen_2c_u_nt_0033bb28(GenObj_2c_u_nt_arg0_cbb241 *value, u32 value2, u32 value3)
{
  s32 state;
  u32 word;
  (void) value2;
  state = gen_callee_0033bac4(gt_u32_from_ptr(value), value2);
  word = 1;
  if ((state == 0) || (((u32) value->f_2) != (((value3 & 0xff) << 8) | ((value3 & 0xffff) >> 8))))
  {
    word = 0;
  }
  return word;
}
