/* GT PSP EBOOT 0x00352ec0 - leaf helper */
#include "gen_bulk2_33_e.h"

void *gen_33_e_00352ec0(GenObj_33_e_arg0_90e642 *value, s32 value2)
{
  void *handle;
  void *handle2;
  u32 word;
  void *handle3;
  handle3 = ((void *) (((void *) value) + (value2 * 0x40))) + 0x900;
  word = 1 << ((value2 + 0x10U) & 0x1f);
  handle2 = ((void *) value) + 0x8c0;
  if (value2 != 0xf)
  {
    handle2 = handle3;
    if ((word & value->f_d1c) != 0)
    {
      value->f_d1c = value->f_d1c & (~word);
      handle = gen_callee_00352e20(value, value2);
      gen_callee_00353f2c(handle3, handle);
    }
  }
  return handle2;
}
