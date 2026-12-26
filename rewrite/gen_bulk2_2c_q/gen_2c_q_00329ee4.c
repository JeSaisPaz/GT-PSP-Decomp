/* GT PSP EBOOT 0x00329ee4 - leaf helper */
#include "gen_bulk2_2c_q.h"

s64 gen_2c_q_00329ee4(void)
{
  GenFrame_00329ee4 frame;
  s32 state;
  s64 result;
  state = gen_callee_00477008(frame.f_30);
  if (state == 0)
  {
    gen_callee_00477000(frame.f_30, frame.f_28);
    state = gen_callee_00477010(frame.f_20, frame.f_28);
    if (state == 0)
    {
      result = gen_callee_00329e94(frame.f_20);
      return result;
    }
  }
  return -1;
}
