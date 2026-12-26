/* GT PSP EBOOT 0x000ab108 - leaf helper */
#include "r2_rem_ops.h"

void r2_rem_000ab108_op(GenObj_rem_arg0_2fa7c8 *value, s32 value2)
{
  void *result;
  s32 *handle;
  s32 offset;
  void *handle2;
  s32 offset2;
  void *result2;
  result = gen_callee_0036061c(value2 * 0x40);
  GT_STORE_P(value->f_c , result);
  handle = gen_callee2_0036061c((value2 * 0x440) + 4);
  *handle = value2;
  if (value2 != 0)
  {
    offset2 = 0;
    handle2 = ((void *) handle) + 4;
    do
    {
      offset2 = offset2 + 1;
      gen_callee_000a7b20(handle2);
      handle2 = ((void *) handle2) + 1088;
    }
    while (offset2 != value2);
  }
  GT_STORE_P(value->f_10 , ((void *) handle) + 4);
  result2 = gen_callee_0036061c(value2 << 2);
  GT_STORE_P(value->f_8_ptr , result2);
  value->f_20 = 1;
  value->f_4 = value2;
  if (0 < value2)
  {
    offset2 = 0;
    do
    {
      offset = offset2 * 4;
      offset2 = offset2 + 1;
      *((u32 *) (((void *) GT_LOAD_P(void, value->f_8_ptr)) + offset)) = 0;
    }
    while (value2 != offset2);
  }
  return;
}
