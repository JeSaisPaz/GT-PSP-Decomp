/* GT PSP EBOOT 0x000971fc - leaf helper */
#include "gen_sg2_b5.h"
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

void gen_sg2_b5_000971fc(GenObj_sg2_b5_arg0_124ee8 *value, u32 value2)
{
  GenFrame_000971fc frame;
  s16 state;
  GenObj_sg2_b5_000971fc_ptr *entry;
  GenObj_sg2_b5_000971fc_ptr2 *entry2;
  s32 offset;
  s16 state2;
  void *handle;
  GenObj_sg2_b5_000971fc_tmp3 *entry3;
  s32 state3;
  s16 state4;
  if (((GT_LOAD_P(GenObj_sg2_b5_000971fc_tmp3, value->f_58) != 0) && ((entry3 = GT_LOAD_P(void, GT_LOAD_P(GenObj_sg2_b5_000971fc_tmp3, value->f_58)->f_10_ptr1), entry3 != 0))) && ((state3 = entry3->f_48, state3 != 0)))
  {
    if (0x10 < state3)
    {
      state3 = 0x10;
    }
    frame.f_38 = value2;
    gen_callee_219165_003529a0();
    handle = ((void *) value) + 0x4a0;
    if (0 < state3)
    {
      frame.f_3c = 0;
      frame.f_40 = 0;
      do
      {
        state2 = 0;
        state4 = 0;
        entry = (void *) (((u8 *) GT_LOAD_P(GenObj_sg2_b5_000971fc_ptr, entry3->f_4c)) + frame.f_40);
        offset = 0;
        entry2 = (void *) frame.f_70;
        do
        {
          state = entry->f_c;
          if (state == 0)
          {
            entry2->f_0 = entry->f_0;
            entry2->f_4 = entry->f_4;
            entry2->f_8 = entry->f_8;
          }
          else
          {
            if ((state != state2) || (entry->f_e != state4))
            {
              state2 = 1;
              if (state == 1)
              {
                gen_callee_1627d0_00352510();
                gen_callee_fb623a_fix0c2602_00096b88(frame.f_38, (s32) entry->f_e, entry3);
                state4 = entry->f_e;
              }
              else
              {
                state2 = 2;
                gen_callee_f5dc99_003528dc((u8 *) (((u8 *) (((void *) value) + (entry->f_e * 0x40))) + 0x4a0));
                state4 = entry->f_e;
              }
            }
            gen_callee_d9f825_003a81e8(entry2, entry);
          }
          offset = offset + 1;
          entry = ((void *) entry) + 0x10;
          entry2 = ((void *) entry2) + 0x10;
        }
        while (offset != 3);
        frame.f_3c = frame.f_3c + 1;
        gen_callee_4353c4_000970b0(handle, frame.f_70, frame.f_60, frame.f_50);
        handle = (void *) (((u8 *) handle) + 0x40);
        frame.f_40 = frame.f_40 + 0x38;
      }
      while (state3 != frame.f_3c);
    }
    gen_callee_68b778_00352940();
  }
  return;
}
