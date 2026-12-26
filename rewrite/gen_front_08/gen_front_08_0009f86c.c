/* GT PSP EBOOT 0x0009f86c - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_08_0009f86c(GenObj_front_08_arg0_cf4ad9 *value, s32 value2, u32 value3)
{
  GenFrame_0009f86c frame;
  s32 state;
  void *handle;
  void *handle2;
  float fvalue;
  float fvalue2;
  float fvalue3;
  float fvalue4;
  handle2 = ((void *) value) + 0x318;
  handle = ((void *) value) + 0x270;
  if (value2 != 0)
  {
    gen_callee_958997_00151290(value->f_18, frame.f_40);
    fvalue = gen_callee_4e5d8e_00151260(value->f_18);
    fvalue2 = gen_callee_6f1a0a_00151284(value->f_18);
    fvalue3 = gen_callee_03bcae_0015126c(value->f_18);
    fvalue4 = gen_callee_6f1a0a_00151284(value->f_18);
    gen_callee_735f7e_000a6ae0(fvalue, fvalue2, fvalue3, fvalue4, handle, frame.f_40);
    gen_callee_f51c47_000a4420(handle2);
    state = gen_callee_57bd9a_000a6758(handle);
    gen_callee_5f0d38_000a3c14(handle2, value2, state);
    state = gen_callee_7a0390_0009f844(value);
    if (state == 0)
    {
      state = gen_callee_e94ed2_000a6744(handle);
      gen_callee_e82d4a_000a42f8(handle2, ((void *) value) + 0x20, state, value3);
    }
  }
  return;
}
