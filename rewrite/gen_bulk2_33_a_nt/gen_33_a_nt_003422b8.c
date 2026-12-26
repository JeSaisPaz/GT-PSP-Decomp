/* GT PSP EBOOT 0x003422b8 - leaf helper */
#include "gen_bulk2_33_a_nt.h"

u64 gen_33_a_nt_003422b8(u32 *value1)
{
  u64 now = gen_callee2_0032a05c();
  return now - (((u64) value1[0x4894 / 4] << 32) | value1[0x4890 / 4]);
}
