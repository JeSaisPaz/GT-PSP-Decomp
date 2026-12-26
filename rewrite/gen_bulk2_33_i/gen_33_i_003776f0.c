/* GT PSP EBOOT 0x003776f0 - leaf helper */
#include "gen_bulk2_33_i.h"

s32 gen_33_i_003776f0(GenObj_33_i_arg0_06a8a2 *value, u32 value2, u32 value3)
{
  void *handle;
  s32 offset;
  handle = gen_callee_003756c4();
  offset = gen_callee_0037e344(handle, (s32) value->f_e, value2, value3);
  if (offset < 0)
  {
    value->f_c = value->f_c & 0xefff;
    return offset;
  }
  value->f_50 = offset + value->f_50;
  return offset;
}
