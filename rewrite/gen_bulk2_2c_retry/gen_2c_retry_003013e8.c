/* GT PSP EBOOT 0x003013e8 - leaf helper */
#include "gen_bulk2_2c_retry.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_2c_retry_003013e8(GenObj_2c_retry_arg0_c880d8 *value)
{
  void *cursor;
  s32 offset;
  if (value->f_7e != 0)
  {
    offset = 0;
    cursor = ((void *) value) + 0x80;
    do
    {
      gen_callee_600ad3_00301370(cursor);
      offset = offset + 1;
      cursor = cursor + 0x200;
    }
    while (offset < ((s32) ((u32) value->f_7e_u16)));
  }
  return;
}
