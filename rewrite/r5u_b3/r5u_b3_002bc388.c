/* GT PSP EBOOT 0x002bc388 - teardown chain with sub object */
#include "r5u_b3.h"

void *r5u_b3_002bc388(R5uB3Obj_002bc388 *object, u32 value2)
{
  GT_LOAD_FN(GtFn_R5uB3Vt_002bc388_f_c, GT_LOAD_P(R5uB3Vt_002bc388, object->f_0)->f_c)(object, gt_ptr_from_u32(value2));
  GT_LOAD_FN(GtFn_R5uB3Vt_002bc388_f_10, GT_LOAD_P(R5uB3Vt_002bc388, object->f_0)->f_10)(object, gt_ptr_from_u32(*((u32 *) (((void *) object) + 0x0))));
  r5u_callee_00311b10(GT_LOAD_P(R5uB3Sub_002bc388, object->f_8), &object->f_10, -1);
  return GT_LOAD_FN(GtFn_R5uB3SubVt_002bc388_f_8, GT_LOAD_P(R5uB3SubVt_002bc388, GT_LOAD_P(R5uB3Sub_002bc388, object->f_8)->f_0)->f_8)(GT_LOAD_P(R5uB3Sub_002bc388, object->f_8));
}
