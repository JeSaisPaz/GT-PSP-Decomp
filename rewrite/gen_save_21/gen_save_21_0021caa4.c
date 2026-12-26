/* GT PSP EBOOT 0x0021caa4 - leaf helper */
#include "gen_save_21.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_save_21_0021caa4(GenObj_save_21_arg0_e950fb *value, u32 value2)
{
  void *handle;
  gen_callee_1c56ee_0021c858(value);
  handle = gen_callee_ceec7f_002b5ef0(value2);
  GT_STORE_P(value->f_14_ptr1 , handle);
  return (u8) (handle != 0);
}
