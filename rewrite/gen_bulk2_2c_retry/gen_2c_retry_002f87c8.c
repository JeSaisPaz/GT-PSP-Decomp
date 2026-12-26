/* GT PSP EBOOT 0x002f87c8 - leaf helper */
#include "gen_bulk2_2c_retry.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_2c_retry_002f87c8(GenObj_2c_retry_arg0_433ca4 *value, u8 value2, void *value3)
{
  u16 word;
  GenObj_2c_retry_002f87c8_tmp *entry;
  u32 result;
  GenObj_2c_retry_002f87c8_ptr *entry2;
  u32 state;
  s32 offset;
  s32 offset2;
  state = (u32) value->f_16;
  if (state != 0)
  {
    offset2 = 0;
    offset = 0;
    do
    {
      entry2 = ((void *) GT_LOAD_P(GenObj_2c_retry_002f87c8_ptr, value->f_1c)) + offset;
      if ((value3 == 0) || ((entry = gen_callee_713444_00331fd8(GT_LOAD_P(GenObj_2c_retry_002f87c8_tmp, entry2->f_0), value3), entry == 0)))
      {
        result = gen_callee_03a356_002f88c8(value, (s32) entry2->f_a);
        entry = gen_callee_be6c99_002f88b8(result, 0x47);
        if (entry == 0)
        {
          word = value->f_16;
        }
        else
        {
          entry->f_d = value2;
          word = value->f_16;
        }
        state = (u32) word;
      }
      offset2 = offset2 + 1;
      offset = offset + 0xc;
    }
    while (offset2 < ((s32) state));
  }
  return;
}
