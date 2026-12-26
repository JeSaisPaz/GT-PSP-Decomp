/* GT PSP EBOOT 0x0034d5fc - leaf helper */
#include "gen_bulk2_33_c.h"

void gen_33_c_0034d5fc(GenObj_33_c_arg0_9ac7c4 *object, u32 value2, u32 value3)
{
  u32 result;
  void *handle;
  GT_STORE_P(object->f_0 , gen_tbl_004d6c58);
  result = gen_callee_0034d508(gt_u32_from_ptr(object), gt_ptr_from_u32(value2));
  object->f_14 = result;
  handle = gen_callee_0035e344(0x28);
  gen_callee_0034e238(handle, value2, value3, result);
  GT_STORE_P(object->f_c20 , handle);
  object->f_c = 0;
  object->f_4 = 0;
  object->f_8 = 0;
  return;
}
