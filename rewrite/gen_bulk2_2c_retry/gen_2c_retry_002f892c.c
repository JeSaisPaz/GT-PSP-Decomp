/* GT PSP EBOOT 0x002f892c - leaf helper */
#include "gen_bulk2_2c_retry.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_2c_retry_002f892c(GenObj_2c_retry_arg0_65e6e1 *object, GenObj_2c_retry_arg1_43530d *object2)
{
  u32 result;
  result = (u32) (((u32) object->f_4) < ((u32) object2->f_4));
  if (((u32) object->f_4) == object2->f_4)
  {
    result = 0;
    if (GT_LOAD_P(u8, object->f_0) != 0)
    {
      result = gen_callee_83afe4_00331fd8(GT_LOAD_P(u8, object->f_0), GT_LOAD_P(u8, object2->f_0));
      result = result >> 0x1f;
    }
  }
  return result;
}
