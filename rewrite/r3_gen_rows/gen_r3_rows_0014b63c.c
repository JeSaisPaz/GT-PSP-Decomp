/* GT PSP EBOOT 0x0014b63c - leaf helper */
#include "r3_gen_rows.h"

void gen_r3_rows_0014b63c(GenObj_r3_rows_arg0_758cef *object)
{
  u8 word;
  void *handle;
  s32 state;
  u8 result;
  u32 result2;
  void *handle2;
  result2 = object->f_0;
  handle = gen_callee_001512f4(object);
  handle2 = gen_callee_00148f78(result2, handle);
  gen_callee_00141664(object, handle2);
  word = GT_LOAD_P(GenObj_r3_rows_GenObjNest_0014b63c_1, object->f_8)->f_5f9 != '\x02';
  state = gen_callee2_00145a08(gt_ptr_from_u32(object->f_c));
  result = word;
  if ((state != 0) && ((result = 0, gen_u8_004da084 == '\0')))
  {
    result = word;
  }
  gen_callee_0015bfbc(object, handle2, result);
  return;
}
