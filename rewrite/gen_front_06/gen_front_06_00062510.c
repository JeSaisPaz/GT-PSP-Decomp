/* GT PSP EBOOT 0x00062510 - leaf helper */
#include "gen_front_06.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_06_00062510(u32 value, u32 value2, GenObj_front_06_arg2_0c3ebc *value3, void *value4, void *value5)
{
  GenFrame_00062510 frame;
  void *handle;
  s32 offset;
  u64 result;
  (void) value2;
  gen_callee_a875ed_003304e0(gen_arru8_004dedcc);
  handle = gen_callee_64667e_000626e8();
  handle = gen_callee_6f6382_000626f0(value3, value, handle);
  if (value3->f_8 == '\0')
  {
    if (value3->f_9 != '\0')
    {
      gen_callee_282950_000a39ac(frame.f_30, 0);
      handle = gen_callee_a69592_000a3308(frame.f_30, handle);
      offset = 0;
      do
      {
        offset = offset + 1;
        handle = gen_callee_807950_000932bc(value5, handle);
        value5 = ((void *) value5) + 0x30;
      }
      while (offset != 2);
      gen_callee_7ab1f8_000a3548(frame.f_30);
    }
  }
  else
  {
    handle = gen_callee_5025e5_000a3308(value4, handle);
    if (value3->f_9 != '\0')
    {
      result = gen_callee_5b8d2a_000a1ee0(value4);
      offset = 0;
      do
      {
        handle = gen_callee_5c3842_00093f60(value5, handle, (s32) result, (s32) (((u64) result) >> 0x20));
        offset = offset + 1;
        value5 = ((void *) value5) + 0x30;
      }
      while (offset != 2);
    }
  }
  gen_callee_bdf83c_0033057c(gen_arru8_004dedcc);
  return;
}
