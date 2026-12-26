/* GT PSP EBOOT 0x0032fb30 - leaf helper */
#include "gen_bulk2_2c_s.h"

s64 gen_2c_s_0032fb30(s32 fd, s64 offset, s32 whence)
{
  s32 state;
  s32 state2;
  s64 state3;
  do
  {
    gen_callee_0032faf4();
    gen_callee_0032facc(fd);
    state3 = gen_callee_00476880(fd, offset, whence);
    state = gen_callee2_0032fa7c(fd);
    if ((state == 0) && ((state2 = gen_callee_00329e00(), state2 != 0)))
    {
      return 0x80020321;
    }
    if ((-1) < state3)
    {
      return state3;
    }
  }
  while (state != 0);
  return state3;
}
