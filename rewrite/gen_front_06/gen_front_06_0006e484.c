/* GT PSP EBOOT 0x0006e484 - leaf helper */
#include "gen_front_06.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void *gen_front_06_0006e484(void *value, GenObj_front_06_arg1_ef2bdf *value2)
{
  GenFrame_0006e484 frame;
  u32 word;
  word = GT_LOAD_P(GenObj_front_06_GenObjNest_0006e484_1, value2->f_5c)->f_100;
  if (((word & 1) == 0) || ((-1) < ((s32) (word << 0x1e))))
  {
    gen_callee_fc3739_002f032c(value, ((void *) value2) + 0xc);
  }
  else
  {
    gen_callee_fc3739_002f032c(frame.f_90, ((void *) value2) + 0xc);
    gen_callee_9c7ce4_0034a994(frame.f_50, frame.f_90, ((void *) GT_LOAD_P(GenObj_front_06_GenObjNest_0006e484_1, value2->f_5c)) + 0x130);
    gen_callee_1d2736_0034a734(value, frame.f_50);
  }
  return value;
}
