/* GT PSP EBOOT 0x00300908 - leaf helper */
#include "gen_bulk2_2c_retry.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_2c_retry_00300908(GenObj_2c_retry_arg0_58e900 *object, s32 value2, s32 value3, void *value4)
{
  s32 state;
  if (value3 < 0)
  {
    state = gen_callee_3e60cf_002fd804(GT_LOAD_P(GenObj_2c_retry_GenObjNest_00300908_1, object->f_0), value2, value3);
    if (state != 0)
    {
      gen_callee_4a7cd6_003006c0(GT_LOAD_P(GenObj_2c_retry_GenObjNest_00300908_1, object->f_0), GT_LOAD_P(GenObj_2c_retry_GenObjNest_00300908_1, object->f_0)->f_0 + (value2 * 0xf0), state, value4);
      return;
    }
  }
  else
    if (value2 < value3)
  {
    state = gen_callee_3e60cf_002fd804(GT_LOAD_P(GenObj_2c_retry_GenObjNest_00300908_1, object->f_0), value2, value3);
    if (state != 0)
    {
      gen_callee_238da3_003007d0((void *) GT_LOAD_P(GenObj_2c_retry_GenObjNest_00300908_1, object->f_0), GT_LOAD_P(GenObj_2c_retry_GenObjNest_00300908_1, object->f_0)->f_0 + (value2 * 0xf0), value3, state, value4);
      return;
    }
  }
  else
  {
    state = gen_callee_d62f8f_002fd804(GT_LOAD_P(GenObj_2c_retry_GenObjNest_00300908_1, object->f_0), value3, value2);
    if (state != 0)
    {
      gen_callee_459457_002ffce4((void *) GT_LOAD_P(GenObj_2c_retry_GenObjNest_00300908_1, object->f_0), value2, GT_LOAD_P(GenObj_2c_retry_GenObjNest_00300908_1, object->f_0)->f_0 + (value3 * 0xf0), state, value4);
      return;
    }
  }
  return;
}
