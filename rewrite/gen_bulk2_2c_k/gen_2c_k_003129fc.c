/* GT PSP EBOOT 0x003129fc - leaf helper */
#include "gen_bulk2_2c_k.h"

u32 gen_2c_k_003129fc(GenObj_2c_k_arg0_ca5c6d *object, u32 value2, void *value3, u32 value4)
{
  u32 result;
  void *handle;
  u32 state;
  (void) value2;
  result = GT_LOAD_FN(GenVfn_003129fc_1, GT_LOAD_P(GenVt_003129fc_object, object->f_0)->f_a0)(object, gt_ptr_from_u32(value2), value3);
  handle = gen_callee2_00313a98(result);
  state = gen_callee_00331f60(handle);
  if (state < value4)
  {
    gen_callee_00377b6c(value3, handle);
  }
  gen_callee2_00313aa8(result);
  return (u8) (state < value4);
}
