/* GT PSP EBOOT 0x0000010c - leaf helper */
#include "gen_front_00.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 module_start_0000010c(u32 value, u32 value2)
{
  u32 result;
  gen_callee_00476940(0x5050010);
  gen_callee_00476958(0x30306);
  result = gen_callee_00476a18(gen_str_00483c78, gt_u32_from_ptr((const void *)gen_func_00000220), gen_data_004d859c, gen_data_004d8598 << 10, gen_data_004d8594 | 0x80000000, 0);
  gen_callee_004769d0(result, value, value2);
  return 0;
}
