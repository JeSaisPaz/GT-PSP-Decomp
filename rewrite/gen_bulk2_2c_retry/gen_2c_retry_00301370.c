/* GT PSP EBOOT 0x00301370 - leaf helper */
#include "gen_bulk2_2c_retry.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_2c_retry_00301370(GenObj_2c_retry_arg0_b92b5f *value)
{
  GenObj_2c_retry_00301370_ptr *entry;
  s32 offset;
  if (((value->f_1fc & 0x3fffffff) >> 0x19) != 0)
  {
    offset = 0;
    entry = (void *) (((void *) value) + 0x1c0);
    do
    {
      offset = offset + 1;
      gen_callee_dd4ba2_003516c0(((void *) value) + (((u32) entry->f_0) * 0x10), ((void *) value) + (((u32) entry->f_1) * 0x10));
      entry = ((void *) entry) + 2;
    }
    while (offset < ((s32) ((value->f_1fc & 0x3fffffff) >> 0x19)));
  }
  return;
}
