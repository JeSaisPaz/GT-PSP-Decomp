/* GT PSP EBOOT 0x0001e22c - leaf helper */
#include "gen_front_00.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void fn_str_ststructure_0001e22c(s32 *object)
{
  GenFrame_0001e22c frame;
  void *handle;
  GenObj_front_0001e22c_ptr *entry;
  s32 result;
  s32 state;
  gen_callee_00265b3c(frame.f_38, gen_str_00495708);
  handle = gen_callee_00257c20(0x5c, 4);
  gen_callee_00250f3c(handle, frame.f_38, 0x10);
  GT_STORE_P(frame.f_34 , handle);
  gen_callee2_0024eab0(frame.f_28, &frame.f_34);
  gen_callee_00265d68(frame.f_38);
  result = frame.f_28[0];
  if (frame.f_28[0] == 0)
  {
    gen_callee_00257b7c(gen_str_0049571c);
  }
  gen_callee_00265b3c(frame.f_2c, gen_str_00495728);
  entry = gen_callee_00257c20(0x38, 4);
  gen_callee_00265b3c(frame.f_40, gen_str_00495730);
  gen_callee_0024e660(entry, frame.f_40);
  gen_callee_00265d68(frame.f_40);
  GT_STORE_P(entry->f_0 , gen_tbl_004b4110);
  GT_STORE_P(frame.f_3c , entry);
  gen_callee_0024eab0(frame.f_30, &frame.f_3c);
  gen_callee_0024f5a4(result, frame.f_2c, frame.f_30, 4, 0);
  gen_callee2_002579ec(frame.f_30);
  gen_callee_00265d68(frame.f_2c);
  state = *object;
  if (state == 0)
  {
    gen_callee_00257b7c(gen_str_00495738);
  }
  gen_callee_00278e50(state, frame.f_28);
  gen_data_004deb1c = frame.f_28[0];
  gen_callee_002579ec(frame.f_28);
  return;
}
