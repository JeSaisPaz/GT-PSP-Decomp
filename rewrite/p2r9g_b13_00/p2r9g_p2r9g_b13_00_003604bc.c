/* GT PSP EBOOT 0x003604bc - leaf helper */
#include "p2r9g_b13_00.h"
s32 p2r9g_p2r9g_b13_00_003604bc(s32 value)
{
  s32 state;
  s32 result;
  FnPtr_003604bc_gen_ptr_0056e1b4 word;
  result = 1;
  if (value != 0)
  {
    result = value;
  }
  state = FUN_00331da0(result);
  while (1)
  {
    if (state != 0)
    {
      return state;
    }
    word = GT_LOAD_FN(FnPtr_003604bc_gen_ptr_0056e1b4, gen_ptr_0056e1b4);
    if (word == 0)
      break;
    word();
    state = FUN_00331da0(result);
  }

  return 0;
}
