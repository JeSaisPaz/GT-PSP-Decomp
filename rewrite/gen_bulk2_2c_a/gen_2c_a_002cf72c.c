/* GT PSP EBOOT 0x002cf72c - leaf helper */
#include "gen_bulk2_2c_a.h"

u32 gen_2c_a_002cf72c(GenObj_2c_a_arg0_9996aa *value, void *value2, s32 value3, u32 value4)
{
  u32 result;
  u64 key;
  *((u32 *) ((value3 * 4) + GT_LOAD_P(void, value->f_24))) = value4;
  result = value->f_1c;
  key = gen_callee_003191f4(value2);
  return gen_callee_00319348(result, 0, (u32) key, (u32) (key >> 32), (u32) value3, (u32) (value3 >> 31));
}
