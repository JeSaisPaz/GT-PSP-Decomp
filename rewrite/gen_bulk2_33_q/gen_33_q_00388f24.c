/* GT PSP EBOOT 0x00388f24 - leaf helper */
#include "gen_bulk2_33_q.h"

u32 gen_33_q_00388f24(GenObj_33_q_arg0_4d9e03 *value, u8 *object2)
{
  GenFrame_00388f24 frame;
  gen_callee_00272abc(frame.f_20, ((void *) GT_LOAD_P(void, value->f_14)) + 4);
  if (((void *) object2) != frame.f_20)
  {
    gen_callee_00257ad8(object2, frame.f_20[0]);
  }
  return gen_callee2_002579ec(frame.f_20);
}
