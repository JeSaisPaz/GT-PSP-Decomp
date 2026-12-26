/* GT PSP EBOOT 0x002d6be0 - leaf helper */
#include "gen_bulk2_2c_retry.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

s32 gen_2c_retry_002d6be0(u32 value, s32 value2, s32 value3)
{
  GenObj_2c_retry_002d6be0_tmp *entry;
  s32 offset;
  s32 state;
  void *handle;
  s32 offset2;
  entry = gen_callee_04bcc4_002d5e74(value, gen_str_0048ccdc);
  offset = 0;
  if ((entry != 0) && ((offset = 0, 0 < value3)))
  {
    do
    {
      state = gen_callee_7c3eb5_002d6ac8(value);
      offset2 = value3 - offset;
      if (state <= offset2)
      {
        offset2 = gen_callee_7c3eb5_002d6ac8(value);
      }
      if (offset2 < 1)
        break;
      handle = gen_callee_3c5347_002d6968(value);
      gen_callee_c98aaf_00375a88(handle, value2 + offset, offset2);
      offset = offset + offset2;
      gen_callee_54e9b4_002d6778(value, offset2);
      entry->f_15 = 1;
    }
    while (offset < value3);
  }
  return offset;
}
