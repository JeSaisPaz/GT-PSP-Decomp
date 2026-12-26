/* GT PSP EBOOT 0x002b1620 - query source object twice and dispatch slot 0x108. */
#include "r5u_b6.h"

void r5u_b6_002b1620(R5uB6Arg_002b1620 *param, GT_PTR32(R5uB6Obj_002b1620) *slot)
{
 R5uB6Obj_002b1620 *object;
 u32 value1;
 u32 value2;
 object = GT_LOAD_P(R5uB6Obj_002b1620, *slot);
 if (object == 0)
 {
  return;
 }
 value1 = GT_LOAD_FN(GtFn_R5uB6VtObj_002b1620_f_dc, GT_LOAD_P(R5uB6VtObj_002b1620, object->f_0)->f_dc)(object, 0, gt_ptr_from_u32(*((u32 *) (((void *) param) + 0x0))));
 object = GT_LOAD_P(R5uB6Obj_002b1620, *slot);
 if (object == 0)
 {
  r5u_callee_00257b7c(r5u_str_004afec4);
 }
 value2 = GT_LOAD_FN(GtFn_R5uB6VtObj_002b1620_f_d8, GT_LOAD_P(R5uB6VtObj_002b1620, object->f_0)->f_d8)(object);
 GT_LOAD_FN(GtFn_R5uB6VtArg_002b1620_f_108, GT_LOAD_P(R5uB6VtArg_002b1620, param->f_0)->f_108)(param, value1, value2);
}
