/* GT PSP EBOOT 0x0038a0d8 - release the subscriber hook and reset the base object */
#include "gen_bulk2_38_a.h"

u32 gen_38_a_0038a0d8(GenObj_38_a_arg0_646f3a *object, u32 value2, u32 value3)
{
  GenObj_38_a_0038a0d8_ptr *subscriber;
  subscriber = GT_LOAD_P(GenObj_38_a_0038a0d8_ptr, object->f_38);
  GT_STORE_P(object->f_0 , gen_tbl_004badf8);
  if (subscriber != 0)
  {
    GT_LOAD_FN(GenVfn_0038a0d8_1, GT_LOAD_P(GenVt_0038a0d8_ptr, subscriber->f_0)->f_4)(subscriber, gt_ptr_from_u32(value2), gt_ptr_from_u32(value3));
  }
  GT_STORE_P(object->f_0 , gen_tbl_004b3440);
  gen_callee_002794e4(object);
  return gen_callee_00257c54(object, 0x3c, 4);
}
