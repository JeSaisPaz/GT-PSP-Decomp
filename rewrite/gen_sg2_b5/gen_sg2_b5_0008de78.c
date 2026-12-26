/* GT PSP EBOOT 0x0008de78 - leaf helper */
#include "gen_sg2_b5.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"
#pragma GCC diagnostic ignored "-Wreturn-type"

void gen_sg2_b5_0008de78(GenObj_sg2_b5_arg0_75517e *object, u32 value2_word)
{
  u8 value2 = (u8) value2_word;
  if ((((s8) object->f_a0) == '\0') || (object->f_0 == 0))
  {
    return;
  }
  object->f_a0 = 0;
  gen_callee_03e644_0008dd60(((void *) object) + 0x14, 0);
  GT_LOAD_FN(GenVfn_0008de78_1, GT_LOAD_P(GenVt_0008de78_obj1, ((GenObj_sg2_b5_0008de78_obj1 *) ((void *) GT_LOAD_P(void, object->f_94)))->f_0)->f_20)(((GenObj_sg2_b5_0008de78_obj1 *) ((void *) GT_LOAD_P(void, object->f_94))));
  gen_callee_e618b7_0008ce8c(((void *) object) + 8, object->f_8c, value2);
  return;
}
