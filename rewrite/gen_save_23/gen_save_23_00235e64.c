/* GT PSP EBOOT 0x00235e64 - leaf helper */
#include "gen_save_23.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_save_23_00235e64(GenObj_save_23_arg0_927ea5 *value, void *value2)
{
  s32 offset;
  s32 offset2;
  void *handle;
  void *handle2;
  s32 offset3;
  offset3 = 10;
  handle2 = ((void *) value) + 0x124;
  offset = gen_callee_0fe562_00331f60(value2);
  offset2 = value->f_20;
  while (1)
  {
    offset2 = 0x100 - offset2;
    if (0 < offset2)
    {
      if (offset <= offset2)
      {
        gen_callee_a875ed_003304e0(handle2);
        gen_callee_7d82f7_0041760c(((void *) value) + 0x14, value2, offset);
        gen_callee_bdf83c_0033057c(handle2);
        gen_callee_1bd57e_0032a2b8(20000);
        return;
      }
      offset = offset - offset2;
      handle = gen_callee_453697_00331da0(offset2);
      gen_callee_abf88b_00378830(handle, value2, offset2);
      gen_callee_a875ed_003304e0(handle2);
      gen_callee_7d82f7_0041760c(((void *) value) + 0x14, handle, offset2);
      gen_callee_bdf83c_0033057c(handle2);
      gen_callee_8db338_00331254(handle);
      value2 = ((void *) value2) + offset2;
    }
    offset3 = offset3 + (-1);
    gen_callee_1bd57e_0032a2b8(20000);
    if (offset3 == 0)
      break;
    offset2 = value->f_20;
  }

  return;
}
