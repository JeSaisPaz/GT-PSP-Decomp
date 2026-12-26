/* GT PSP EBOOT 0x00379c58 - leaf helper */
#include "gen_bulk2_33_j.h"

float gen_33_j_00379c58(void *value, void *value2)
{
  void *handle;
  u64 result;
  handle = gen_callee_003756c4();
  result = gen_callee_00378abc(handle, value, value2);
  return gen_callee_0036dec8((s32) result, (s32) (((u64) result) >> 0x20));
}
