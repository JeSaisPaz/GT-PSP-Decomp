/* GT PSP EBOOT 0x000e20b4 - leaf helper */
#include "r2_rem_ops.h"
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

void r2_rem_000e20b4_op(GenObj_rem_arg0_fc85e7 *object)
{
  GenFrame_000e20b4 frame;
  GenObj_rem_000e20b4_ptr *entry;
  GenVfn_000e20b4_2 state;
  GenObj_rem_000e20b4_tmp2 *entry2;
  s32 state2;
  gen_callee_a875ed_003304e0(((void *) GT_LOAD_P(GenObj_rem_000e20b4_tmp2, object->f_0)) + 0xc4);
  if (object->f_4 != 0)
  {
    gen_callee_763173_003304e0(object->f_4 + 0xc4);
  }
  entry = gen_callee_aa2d26_000e8a80(GT_LOAD_P(GenObj_rem_000e20b4_tmp2, object->f_0));
  if (entry == 0)
    goto label_1;
  if (entry->f_8 == '\0')
  {
    gen_callee_e63df4_000e8a54(GT_LOAD_P(GenObj_rem_000e20b4_tmp2, object->f_0), entry->f_4);
    entry2 = (void *) GT_LOAD_P(GenObj_rem_000e20b4_tmp2, object->f_0);
  }
  else
  {
    frame.f_40 = 0;
    frame.f_3c[0] = 0;
    entry2 = gen_callee_15d46d_000e8a38(GT_LOAD_P(GenObj_rem_000e20b4_tmp2, object->f_0));
    state2 = 0;
    if (entry2 == 0)
    {
      state2 = GT_LOAD_FN(GenVfn_000e20b4_1, GT_LOAD_P(GenVt_000e20b4_obj1, ((GenObj_rem_000e20b4_obj1 *) ((void *) GT_LOAD_P(GenObj_rem_000e20b4_tmp2, object->f_0)))->f_0)->f_54)((void *) GT_LOAD_P(GenObj_rem_000e20b4_tmp2, object->f_0), entry, &frame.f_40, frame.f_3c);
      if (state2 == 0)
      {
        entry2 = (void *) GT_LOAD_P(GenObj_rem_000e20b4_tmp2, object->f_0);
        goto label_2;
      }
      entry2 = (void *) GT_LOAD_P(GenObj_rem_000e20b4_tmp2, object->f_0);
      if (entry2->f_548 == (-1))
      {
        state = GT_LOAD_FN(GenVfn_000e20b4_2, entry2->f_b4);
      }
      else
      {
        if (entry2->f_548 == entry2->f_54c)
        {
          gen_callee_37c655_000ea154(entry2, *((u32 *) (((u8 *) gt_ptr_from_u32(*((u32 *) (((u8 *) object) + 0x0)))) + 0x548)));
          entry2 = (void *) GT_LOAD_P(GenObj_rem_000e20b4_tmp2, object->f_0);
          goto label_2;
        }
        state = GT_LOAD_FN(GenVfn_000e20b4_2, entry2->f_b4);
      }
    }
    else
    {
      entry2 = (void *) GT_LOAD_P(GenObj_rem_000e20b4_tmp2, object->f_0);
      label_2:
      state = GT_LOAD_FN(GenVfn_000e20b4_2, entry2->f_b4);

    }
    if (state != 0)
    {
      frame.f_3c[1] = 0;
      frame.f_3c[2] = entry2->f_c0;
      frame.f_2c = entry->f_4;
      frame.f_28 = 0xffffffff;
      frame.f_20 = 0;
      if ((frame.f_3c[0] == 0) || (state2 == 0))
      {
        frame.f_30 = entry->f_0;
        frame.f_24 = 0;
        GT_LOAD_FN(GenVfn_000e20b4_2, GT_LOAD_P(GenObj_rem_000e20b4_tmp2, object->f_0)->f_b4)(0, ((s32 *)(void *)(((u8 *)(frame.f_3c)) + (4))), entry2->f_bc);
        entry2 = (void *) GT_LOAD_P(GenObj_rem_000e20b4_tmp2, object->f_0);
      }
      else
      {
        frame.f_30 = frame.f_40;
        frame.f_24 = frame.f_3c[0];
        gen_callee_59b6e0_000e9d5c(entry2, state2, ((s32 *)(void *)(((u8 *)(frame.f_3c)) + (4))));
        entry2 = (void *) GT_LOAD_P(GenObj_rem_000e20b4_tmp2, object->f_0);
      }
    }
  }
  gen_callee_a241e8_000e8aa4(entry2);
  label_1:
  if (object->f_4 == 0)
  {
    entry2 = (void *) GT_LOAD_P(GenObj_rem_000e20b4_tmp2, object->f_0);
  }
  else
  {
    gen_callee_811320_0033057c(object->f_4 + 0xc4);
    entry2 = (void *) GT_LOAD_P(GenObj_rem_000e20b4_tmp2, object->f_0);
  }

  gen_callee_bdf83c_0033057c(((void *) entry2) + 0xc4);
  return;
}
