/* GT PSP EBOOT 0x0000b364 - leaf helper */
#include "gen_sg2_b1.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"
#pragma GCC diagnostic ignored "-Wreturn-type"

void fn_str_jplogowait_0000b364(u32 value, u32 value2, s32 value3, u32 value4)
{
  GenFrame_0000b364 frame;
  s32 state;
  void *handle;
  s32 state2;
  GenObj_sg2_b1_0000b364_tmp4 *entry;
  u64 result;
  (void) value;
  (void) value2;
  if (0 < value3)
  {
    gen_callee_b97345_0000b0c0(gt_u32_from_ptr(frame.f_2c), value2);
    if (GT_LOAD_P(GenObj_sg2_b1_0000b364_tmp4, frame.f_2c[0]) == 0)
    {
      gen_callee_14d76a_00257b7c(gen_str_004946f4, value4);
    }
    entry = GT_LOAD_P(void, GT_LOAD_P(GenObj_sg2_b1_0000b364_tmp4, frame.f_2c[0])->f_e8_ptr1);
    gen_callee_542f2a_00165244(&frame.f_30, value4);
    entry->f_c4 = frame.f_30;
    gen_callee_3403e7_002579ec(&frame.f_30);
    for (state = gen_callee_da44b9_00164a38(entry->f_c4); state != 0; state = gen_callee_115e86_00164a38(state))
    {
      handle = gen_callee_d12f3f_00277db0(state);
      state2 = gen_callee_83afe4_00331fd8(handle, gen_arru8_00494714);
      if (state2 == 0)
      {
        entry->f_cc = state;
      }
      else
      {
        handle = gen_callee_d12f3f_00277db0(state);
        state2 = gen_callee_83afe4_00331fd8(handle, gen_str_0049471c);
        if (state2 == 0)
        {
          entry->f_c8 = state;
        }
      }
    }

    entry->f_e = 1;
    result = gen_callee_71bb79_00476ff8();
    entry->f_18 = result;
    gen_callee_3403e7_002579ec(frame.f_2c);
  }
  return;
}
