/* GT PSP EBOOT 0x002bc448 - store range and dispatch state change. */
#include "r5u_b6.h"

void r5u_b6_002bc448(R5uB6Arg_002bc448 *param, u32 value1, u32 value2, u32 value3)
{
 R5uB6State_002bc448 *state;
 state = GT_LOAD_P(R5uB6State_002bc448, GT_LOAD_P(R5uB6Obj_002bc448, param->f_8)->f_54);
 state->f_28 = value1;
 state->f_2c = value2;
 state->f_30 = 0;
 param->f_d = 1;
 GT_LOAD_FN(GtFn_R5uB6Vt_002bc448_f_c, GT_LOAD_P(R5uB6Vt_002bc448, param->f_0)->f_c)(param, value3, 0, gt_ptr_from_u32(value3));
 if (param->f_c == 0)
 {
  R5uB6Obj_002bc448 *object;
  object = GT_LOAD_P(R5uB6Obj_002bc448, param->f_8);
  GT_LOAD_FN(GtFn_R5uB6VtObj_002bc448_f_8, GT_LOAD_P(R5uB6VtObj_002bc448, object->f_0)->f_8)(object);
 }
}
