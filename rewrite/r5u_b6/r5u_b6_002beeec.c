/* GT PSP EBOOT 0x002beeec - release object and clear state. */
#include "r5u_b6.h"

void r5u_b6_002beeec(R5uB6Arg_002beeec *param)
{
 if (param->f_4 != 0)
 {
  R5uB6Obj_002beeec *object;
  object = GT_LOAD_P(R5uB6Obj_002beeec, param->f_0);
  GT_LOAD_FN(GtFn_R5uB6Vt_002beeec_f_34, GT_LOAD_P(R5uB6Vt_002beeec, object->f_0)->f_34)(object, param->f_4, 0.0f, object);
  object = GT_LOAD_P(R5uB6Obj_002beeec, param->f_0);
  GT_LOAD_FN(GtFn_R5uB6Vt_002beeec_f_38, GT_LOAD_P(R5uB6Vt_002beeec, object->f_0)->f_38)(object, param->f_4);
  param->f_4 = 0;
 }
 param->f_8 = 0;
}
