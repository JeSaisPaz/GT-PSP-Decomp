/* GT PSP EBOOT 0x002fef64 - leaf helper */
#include "gen_bulk2_2c_retry.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

GenObj_2c_retry_arg1_cbb241 *gen_2c_retry_002fef64(void *value, GenObj_2c_retry_arg1_cbb241 *value2, GenObj_2c_retry_arg1_cbb241 *value3)
{
  void *handle;
  if (value2 == value3)
  {
    return value2;
  }
  if (((s32) (((u32) value2->f_2) << 0x12)) < ((s32) (((u32) value3->f_2) << 0x12)))
  {
    handle = gen_callee_dc3ee3_002fed8c(value, value3, value2);
    return handle;
  }
  handle = gen_callee_7c3210_002fed8c(value, value2, value3);
  return handle;
}
