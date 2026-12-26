/* GT PSP EBOOT 0x002cf6ac - leaf helper */
#include "gen_bulk2_2c_a.h"

void gen_2c_a_002cf6ac(GenObj_2c_a_arg0_3b24e0 *value, s32 value2)
{
  void *handle;
  if (value->f_18 != value2)
  {
    gen_callee_002cf638(value);
    value->f_18 = value2;
    handle = gen_callee_0036061c(value2 << 4);
    GT_STORE_P(value->f_20 , handle);
    handle = gen_callee_0035e344(0x38);
    gen_callee_00318fc8(handle, GT_LOAD_P(void, value->f_20), value2);
    GT_STORE_P(value->f_1c , handle);
    handle = gen_callee_0036061c(value2 << 2);
    GT_STORE_P(value->f_24 , handle);
  }
  return;
}
