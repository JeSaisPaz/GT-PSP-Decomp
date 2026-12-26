/* GT PSP EBOOT 0x00231eec - leaf helper */
#include "gen_sg2_c6.h"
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
#pragma GCC diagnostic ignored "-Wstrict-aliasing"

void gen_sg2_c6_00231eec(s32 *object, u32 value2, s32 value3, GenObj_sg2_c6_arg3_72a343 *object4)
{
  GenFrame_00231eec frame;
  s32 state;
  void *handle;
  GenObj_sg2_c6_00231eec_tmp3 *entry;
  s32 offset;
  GenObj_sg2_c6_00231eec_ptr *entry2;
  u32 *handle2;
  s32 offset2;
  (void) value2;
  if (0 < value3)
  {
    entry2 = GT_LOAD_P(GenObj_sg2_c6_00231eec_ptr, object4->f_0);
    if (entry2 == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_004a8eb8);
      state = 0;
    }
    else
    {
      (void) state;
    }
    GT_LOAD_FN(GenVfn_00231eec_1, GT_LOAD_P(GenVt_00231eec_ptr, entry2->f_0)->f_c)(&frame.f_c0, entry2);
    state = gen_callee_0acfee_002b8318(GT_LOAD_P(u8, frame.f_c0), 0);
    if (state == 0)
    {
      gen_callee_36c96a_002943d8(&frame.f_cc, gen_arrs32_004f2ed8);
      if (object != (&frame.f_cc))
      {
        gen_callee_10fe37_00257ad8(object, frame.f_cc);
      }
      gen_callee_5725f3_002579ec(&frame.f_cc);
    }
    else
    {
      gen_callee_bfce32_00294a70(&frame.f_bc);
      offset2 = 0;
      while (handle = gen_callee_015550_002b7e60(frame.f_b8, 0x80, state, offset2), entry = GT_LOAD_P(void, frame.f_bc), handle != 0)
      {
        if (GT_LOAD_P(void, frame.f_bc) == 0)
        {
          gen_callee_c7890d_00257b7c(gen_str_004a904c);
        }
        gen_callee_fedb89_00381eb8(&frame.f_c8, frame.f_b8, frame.f_ce);
        gen_callee_90caa8_002692d4(frame.f_c4, &frame.f_c8);
        handle = (void *) GT_LOAD_P(void, entry->f_18_ptr);
        if (handle == GT_LOAD_P(void, entry->f_1c))
        {
          gen_callee_b5588e_0038603c(((void *) entry) + 0x14, GT_LOAD_P(void, entry->f_18_ptr), frame.f_c4);
        }
        else
        {
          offset = 0;
          if (handle != 0)
          {
            gen_callee_fdebd6_00272abc(handle, frame.f_c4);
            offset = entry->f_18;
          }
          entry->f_18 = offset + 4;
        }
        gen_callee_3403e7_002579ec(frame.f_c4);
        handle2 = (void *) (((GenObj_sg2_c6_00231eec_tmp3 *) ((void *) GT_LOAD_P(GenObj_sg2_c6_00231eec_tmp3, frame.f_c8) + (-0xc))));
        if (handle2 == gen_arru32_00570fd0)
        {
          offset2 = offset2 + 1;
        }
        else
        {
          if (gt_xadd_0035c804(((GenObj_sg2_c6_00231eec_tmp3 *) ((void *) GT_LOAD_P(GenObj_sg2_c6_00231eec_tmp3, frame.f_c8) + (-4))), 0xffffffff) < 1)
          {
            gen_callee_dfb6e0_0038142c(handle2, &frame.f_cf);
            offset2 = offset2 + 1;
          }
          else
          {
            offset2 = offset2 + 1;
          }
        }
      }

      if (((void *) object) != (&frame.f_bc))
      {
        gen_callee_10fe37_fixd404c4_00257ad8(object, GT_LOAD_P(void, frame.f_bc));
      }
      gen_callee_5725f3_fixde78b1_002579ec(&frame.f_bc);
    }
    if (((GT_LOAD_P(u8, frame.f_c0) + (-0xc)) != gen_arru8_00570fd0) && ((state = gen_callee_fd4175_0035c804(GT_LOAD_P(u8, frame.f_c0) + (-4), 0xffffffff), state < 1)))
    {
      gen_callee_dfb6e0_0038142c(GT_LOAD_P(u8, frame.f_c0) + (-0xc), &frame.f_d0);
    }
  }
  return;
}
