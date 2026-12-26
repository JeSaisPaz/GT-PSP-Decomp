/* GT PSP EBOOT 0x002ce848 - leaf helper */
#include "gen_bulk2_2c_a.h"

u32 gen_2c_a_002ce848(GenObj_2c_a_arg0_6d94fc *value)
{
  GenObj_2c_a_002ce848_tmp *entry;
  entry = GT_LOAD_P(GenObj_2c_a_002ce848_tmp, value->f_78);
  gen_callee_003304e0(((void *) entry) + 0x40b0);
  gen_callee_002b5cb0(entry->f_29c);
  gen_callee_002ce2d4(entry, value);
  gen_callee_002b5cfc(entry->f_29c);
  return gen_callee_0033057c(((void *) entry) + 0x40b0);
}
