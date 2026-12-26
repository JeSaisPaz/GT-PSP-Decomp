/* GT PSP EBOOT 0x003cf11c - leaf helper */
#include "gen_bulk2_38_f.h"

void gen_38_f_003cf11c(GenObj_38_f_arg0_586e7e *value, u32 value2, u32 value3)
{
  u32 result;
  u32 result2;
  u32 *handle;
  gen_callee_002f4904(GT_LOAD_P(GenObj_38_f_GenObjNest_003cf11c_1, value->f_4)->f_0, 0);
  handle = (void *) GT_LOAD_P(GenObj_38_f_GenObjNest_003cf11c_1, value->f_4);
  result2 = *handle;
  result = gen_callee_003cedc4(value2, (s32) value->f_14);
  gen_callee_002f6170(result2, value3, handle, result);
  return;
}
