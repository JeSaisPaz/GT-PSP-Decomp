/* GT PSP EBOOT 0x0001bdec - leaf helper */
#include "gen_front_00.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void fn_str_enemysetutil_0001bdec(s32 *object)
{
  GenFrame_0001bdec frame;
  GenObj_front_0001bdec_ptr *entry;
  void *handle;
  u8 *handle2;
  s32 state;
  gen_callee_00265b3c(frame.f_30, gen_str_00495304);
  handle = gen_callee_00257c20(0x38, 4);
  gen_callee_0027a914(handle, frame.f_30);
  GT_STORE_P(frame.f_2c , handle);
  gen_callee2_00272ab4(frame.f_28, &frame.f_2c);
  gen_callee_00265d68(frame.f_30);
  entry = (void *) gen_tbl_00483e34;
  state = frame.f_28[0];
  handle2 = GT_LOAD_P(void, gen_ptr_00483e34);
  while (handle2 != 0)
  {
    frame.f_28[0] = state;
    if (state == 0)
    {
      gen_callee_00257b7c(gen_str_00495314);
    }
    gen_callee3_00382fb0(state, GT_LOAD_P(void, entry->f_0), GT_LOAD_P(void, entry->f_4));
    handle2 = (void *) GT_LOAD_P(GenObj_front_0001bdec_ptr, entry->f_8);
    entry = (void *) (&entry->f_8);
    state = frame.f_28[0];
  }

  state = *object;
  if (state == 0)
  {
    gen_callee_00257b7c(gen_str_00495314);
  }
  gen_callee_00278e50(state, frame.f_28);
  gen_callee_002579ec(frame.f_28);
  return;
}
