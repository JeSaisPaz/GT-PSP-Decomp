/* GT PSP EBOOT 0x0042eafc - leaf helper */
#include "r8u_t40.h"
#pragma GCC optimize ("O1")
#pragma GCC diagnostic ignored "-Wmisleading-indentation"
#pragma GCC diagnostic ignored "-Wunused-value"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void r8u_rest19_0042eafc(u32 value, u32 value2, GenObj_rest19_arg2_62bac4 *object3)
{
  GenFrame_0042eafc frame;
  s32 state;
  GenObj_rest19_0042eafc_ptr *entry;
  u32 offset;
  u32 state2;
  (void) value;
  gen_callee_f02034_0042d9d8(value2, &frame.f_2c);
  if (((void *) GT_LOAD_P(GenObj_rest19_0042eafc_ptr, object3->f_0)) == 0)
  {
    gen_callee_0f94bd_00294c1c(&frame.f_30, frame.f_2c);
    if (R8U_A(object3) != R8U_A(&frame.f_30))
    {
      gen_callee_a4acde_00257ad8(object3, frame.f_30);
    }
    gen_callee_3403e7_002579ec(&frame.f_30);
    if (frame.f_2c != 0)
    {
      offset = 0;
      do
      {
        gen_callee_d4a319_00272aa0(frame.f_28);
        gen_callee_a981a1_0042ead4(value2, frame.f_28);
        entry = GT_LOAD_P(GenObj_rest19_0042eafc_ptr, object3->f_0);
        if (entry == 0)
        {
          gen_callee_c7890d_00257b7c(gen_str_004af0b8);
        }
        state2 = offset + 1;
        GT_LOAD_FN(GenVfn_0042eafc_2, GT_LOAD_P(GenVt_0042eafc_ptr, entry->f_0)->f_88)(entry, offset, frame.f_28);
        gen_callee_5725f3_002579ec(frame.f_28);
        offset = state2;
      }
      while (state2 < frame.f_2c);
    }
  }
  else
  {
    state = GT_LOAD_FN(GenVfn_0042eafc_1, GT_LOAD_P(GenVt_0042eafc_obj1, ((GenObj_rest19_0042eafc_obj1 *) GT_LOAD_P(GenObj_rest19_0042eafc_ptr, object3->f_0))->f_0)->f_78)(gt_ptr_from_u32(*((u32 *) (((void *) object3) + 0x0))));
    if (state == 0)
    {
      offset = 0;
      if (frame.f_2c != 0)
      {
        do
        {
          gen_callee_d4a319_00272aa0(frame.f_28);
          gen_callee_a981a1_0042ead4(value2, frame.f_28);
          gen_callee_5725f3_002579ec(frame.f_28);
          offset = offset + 1;
        }
        while (offset < frame.f_2c);
      }
    }
    else
    {
      offset = 0;
      if (frame.f_2c != 0)
      {
        entry = GT_LOAD_P(GenObj_rest19_0042eafc_ptr, object3->f_0);
        while (1)
        {
          if (entry == 0)
          {
            gen_callee_c7890d_00257b7c(gen_str_004af0b8);
          }
          GT_LOAD_FN(GenVfn_0042eafc_3, GT_LOAD_P(GenVt_0042eafc_ptr, entry->f_0)->f_8c)(frame.f_28, entry, offset);
          if (frame.f_28[0] == 0)
          {
            gen_callee_a981a1_0042ead4(value2, frame.f_28);
            entry = GT_LOAD_P(GenObj_rest19_0042eafc_ptr, object3->f_0);
            if (entry == 0)
            {
              gen_callee_c7890d_00257b7c(gen_str_004af0b8);
            }
            GT_LOAD_FN(GenVfn_0042eafc_2, GT_LOAD_P(GenVt_0042eafc_ptr, entry->f_0)->f_88)(entry, offset, frame.f_28);
          }
          else
          {
            gen_callee_a981a1_0042ead4(value2, frame.f_28);
          }
          gen_callee_5725f3_002579ec(frame.f_28);
          offset = offset + 1;
          if (frame.f_2c <= offset)
            break;
          entry = GT_LOAD_P(GenObj_rest19_0042eafc_ptr, object3->f_0);
        }

      }
    }
  }
  return;
}
