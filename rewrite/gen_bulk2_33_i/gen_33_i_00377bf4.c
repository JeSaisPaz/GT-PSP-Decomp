/* GT PSP EBOOT 0x00377bf4 - leaf helper */
#include "gen_bulk2_33_i.h"

void *gen_33_i_00377bf4(void *value)
{
  void *handle;
  s32 offset;
  void *handle2;
  handle = gen_callee_003756c4();
  offset = gen_callee3_00331f60(value);
  handle2 = gen_callee2_00331dac(handle, offset + 1);
  if (handle2 != 0)
  {
    gen_callee3_00375a88(handle2, value, offset + 1);
  }
  return handle2;
}
