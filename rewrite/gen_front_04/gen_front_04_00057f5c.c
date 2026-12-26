/* GT PSP EBOOT 0x00057f5c - leaf helper */
#include "gen_front_04.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_front_04_00057f5c(GenObj_front_04_arg0_89822a *object)
{
  s32 state;
  s32 offset;
  offset = 0;
  gen_callee_06fda5_0005e7f4(GT_LOAD_P(s32, object->f_4));
  gen_callee_1bd57e_fix5ed7cf_0032a2b8(300000);
  GT_LOAD_P(GenObj_front_04_GenObjNest_00057f5c_1, object->f_0)->f_10 = 0xffffffff;
  while (1)
  {
    state = gen_callee_1baf59_0005ac1c(GT_LOAD_P(s32, object->f_4));
    if (state <= offset)
    {
      return 1;
    }
    state = gen_callee_e796ce_0005a4dc(GT_LOAD_P(s32, object->f_4), offset);
    if (state != 0)
      break;
    offset = offset + 1;
  }

  *((s32 *) (((void *) GT_LOAD_P(GenObj_front_04_GenObjNest_00057f5c_1, object->f_0)) + 0x10)) = offset;
  return 1;
}
