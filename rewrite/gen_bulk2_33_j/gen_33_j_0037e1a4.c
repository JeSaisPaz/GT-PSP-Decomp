/* GT PSP EBOOT 0x0037e1a4 - leaf helper */
#include "gen_bulk2_33_j.h"

u64 gen_33_j_0037e1a4(s32 value)
{
  u32 result;
  u32 result2;
  s32 offset;
  u64 result3;
  result2 = gen_data_004b29a4;
  result = gen_data_004b29a0;
  result3 = (((u64) gen_u64_004b299c) << 32) | ((u32) gen_data_004b2998);
  if (value < 0x18)
  {
    return *((u64 *) (((void *) gen_arru64_00493640) + (value * 8)));
  }
  offset = 0;
  do
  {
    result3 = gen_callee_0036d394((s32) result3, (s32) (((u64) result3) >> 0x20), result, result2);
    offset = offset + 1;
  }
  while (value != offset);
  return result3;
}
