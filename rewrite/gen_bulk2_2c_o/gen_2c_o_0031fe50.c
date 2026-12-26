/* GT PSP EBOOT 0x0031fe50 - leaf helper */
#include "gen_bulk2_2c_o.h"

u32 gen_2c_o_0031fe50(u32 value)
{
  s32 state;
  GenObj_2c_o_0031fe50_ptr *entry;
  u32 word;
  u64 result;
  gen_callee2_003304e0(gen_arru8_00564c98);
  result = gen_callee_0032a05c();
  entry = GT_LOAD_P(void, gen_ptr_00564c90);
  do
  {
    if (entry == 0)
    {
      word = 0;
      label_1:
      gen_callee3_0033057c(gen_arru8_00564c98);

      return word;
    }
    state = gen_callee_0031fda8(entry->f_0, value, (s32) result, (s32) (((u64) result) >> 0x20));
    if (state != 0)
    {
      word = 1;
      goto label_1;
    }
    entry = GT_LOAD_P(GenObj_2c_o_0031fe50_ptr, entry->f_8);
  }
  while (1);
}
