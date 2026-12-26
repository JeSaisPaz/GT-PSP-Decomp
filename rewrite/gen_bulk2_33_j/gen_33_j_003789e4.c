/* GT PSP EBOOT 0x003789e4 - leaf helper */
#include "gen_bulk2_33_j.h"

void *gen_33_j_003789e4(void *value, s32 value2)
{
  void *cursor;
  void *handle;
  handle = 0;
  if (value2 == 0)
  {
    handle = gen_callee_00377a50((const u8 *) value, (u32) value2);
    return handle;
  }
  while (cursor = gen_callee2_00377a50(value, value2), cursor != 0)
  {
    value = cursor + 1;
    handle = cursor;
  }

  return handle;
}
