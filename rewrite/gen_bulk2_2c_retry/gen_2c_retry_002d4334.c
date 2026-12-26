/* GT PSP EBOOT 0x002d4334 - leaf helper */
#include "gen_bulk2_2c_retry.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_2c_retry_002d4334(GenObj_2c_retry_arg0_f8fd28 *value, GenObj_2c_retry_arg1_0691be *value2, s32 value3, u32 value4)
{
  void *cursor;
  s32 offset;
  value2 = ((void *) value2) + (value3 * 8);
  offset = 0;
  cursor = ((void *) value) + 4;
  value->f_28 = value2->f_c;
  value->f_24 = value2->f_10;
  do
  {
    offset = offset + 1;
    gen_callee_7e8501_002d3ca0(cursor);
    cursor = cursor + 0x10;
  }
  while (offset != 2);
  gen_callee_50480d_002d4308(value, value4);
  return;
}
