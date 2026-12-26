/* GT PSP EBOOT 0x00059ab0 - leaf helper */
#include "gen_front_04.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_04_00059ab0(GenObj_front_04_arg0_34a840 *object, void *value2)
{
  s32 state;
  state = gen_callee_0fe562_00331f60(value2);
  object->f_0 = 0;
  object->f_1 = 0;
  if (3 < state)
  {
    state = 3;
  }
  object->f_2 = 0;
  object->f_3 = 0;
  gen_callee_aa5a2e_00378830(object, value2, state);
  return;
}
