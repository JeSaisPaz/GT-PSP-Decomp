/* GT PSP EBOOT 0x00326634 - leaf helper */
#include "p2r9s_b12_00.h"
void p2r9s_p2r9s_b12_00_00326634(u32 value, u32 value2, u32 value3, u32 value4, s32 value5)
{
  u32 callback[2];
  if (value5 == 0)
  {
    thunk_FUN_0044c034(value, value2, value3, gen_func_003263d0);
    return;
  }
  callback[0] = value4;
  callback[1] = (u32) value5;
  FUN_0044c1e0(value, value2, value3, gen_func_003263d0, callback);
  return;
}
