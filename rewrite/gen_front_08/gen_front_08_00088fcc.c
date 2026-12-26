/* GT PSP EBOOT 0x00088fcc - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_08_00088fcc(GenObj_front_08_arg0_3732d6 *value, u32 value2, s32 value3, s32 value4, s32 value5)
{
  GenFrame_00088fcc frame;
  void *handle;
  GenObj_front_08_00088fcc_ptr *entry;
  frame.f_a4 = value3 != 0;
  frame.f_b0[0] = 2;
  frame.f_a8 = value2;
  frame.f_a0 = (u32) gen_callee_f8ed8e_000a1ee0(value4 + 8);
  if (value5 == 0)
  {
    frame.f_98[0] = 0;
    handle = GT_LOAD_P(void, value->f_18);
  }
  else
  {
    handle = gen_callee_c76300_00092fb8(value5 + 0x20);
    gen_callee_aa5a2e_00378830(frame.f_98, handle, 0x80);
    handle = GT_LOAD_P(void, value->f_18);
  }
  gen_callee_35bbb8_0008f6a4(handle, frame.f_b0);
  entry = gen_callee_2c2ba1_000d6588(value->f_4, value2);
  if (entry != 0)
  {
    GT_LOAD_FN(GenVfn_00088fcc_1, GT_LOAD_P(GenVt_00088fcc_ptr, entry->f_0)->f_10)(entry, 0);
  }
  return;
}
