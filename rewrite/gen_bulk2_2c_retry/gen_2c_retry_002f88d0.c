/* GT PSP EBOOT 0x002f88d0 - leaf helper */
#include "gen_bulk2_2c_retry.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_2c_retry_002f88d0(GenObj_2c_retry_arg0_56c801 *object, GenObj_2c_retry_arg0_56c801 *object2)
{
  u32 word;
  void *handle;
  word = 0;
  if (object->f_4 == object2->f_4)
  {
    handle = GT_LOAD_P(void, object2->f_0_ptr1);
    if (GT_LOAD_P(u8, object->f_0) == 0)
    {
      if (handle == 0)
      {
        word = 1;
      }
      else
      {
        word = 0;
      }
    }
    else
    {
      if ((handle != 0) && ((handle = gen_callee_83bc53_00331fd8(GT_LOAD_P(u8, object->f_0), handle), handle == 0)))
      {
        return 1;
      }
      word = 0;
    }
  }
  return word;
}
