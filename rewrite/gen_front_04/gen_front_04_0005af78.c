/* GT PSP EBOOT 0x0005af78 - leaf helper */
#include "gen_front_04.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_04_0005af78(GenObj_front_04_arg0_fd3929 *object, u32 value2_word)
{
  u8 value2 = (u8) value2_word;
  s32 state;
  state = gen_callee_8083bc_000da9cc(GT_LOAD_P(GenObj_front_04_GenObjNest_0005af78_1, object->f_0)->f_5ac);
  if (state == 0)
  {
    gen_callee_6f9c4f_000d3744(GT_LOAD_P(GenObj_front_04_GenObjNest_0005af78_1, object->f_0)->f_5ac, value2);
    return;
  }
  gen_callee_88c605_00061f7c(((void *) GT_LOAD_P(GenObj_front_04_GenObjNest_0005af78_1, object->f_0)) + 0x3f58, 0);
  return;
}
