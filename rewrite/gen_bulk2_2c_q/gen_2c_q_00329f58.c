/* GT PSP EBOOT 0x00329f58 - leaf helper */
#include "gen_bulk2_2c_q.h"

s64 gen_2c_q_00329f58(void)
{
  GenFrame_00329f58 frame;
  s32 state;
  s64 result;
  s32 state2;
  state = gen_callee_00477008(frame.f_30);
  if ((state == 0) && ((state2 = gen_callee_00477010(frame.f_28, frame.f_30), state2 == 0)))
  {
    result = gen_callee_00329e94(frame.f_28);
  }
  else
  {
    result = -1;
  }
  return result;
}
