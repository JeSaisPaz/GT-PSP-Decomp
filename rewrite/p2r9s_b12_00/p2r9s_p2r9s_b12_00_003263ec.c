/* GT PSP EBOOT 0x003263ec - leaf helper */
#include "p2r9s_b12_00.h"
void p2r9s_p2r9s_b12_00_003263ec(u32 value, u32 value2, u32 value3, u32 value4, s32 value5)
{
  u32 callback[2];
  if (value5 == 0)
  {
    thunk_FUN_0044bc50(value, value2, value3, gen_func_003263d0);
    return;
  }
  callback[0] = value4;
  callback[1] = (u32) value5;
  FUN_0044bd6c(value, value2, value3, gen_func_003263d0, callback);
  return;
}
