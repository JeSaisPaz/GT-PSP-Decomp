/* GT PSP EBOOT 0x0042ed1c - leaf helper */
#include "r8u_t40.h"
#pragma GCC optimize ("O1")
#pragma GCC diagnostic ignored "-Wmisleading-indentation"
#pragma GCC diagnostic ignored "-Wunused-value"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void r8u_rest19_0042ed1c(u32 value, u32 value2, GenObj_rest19_arg2_3fc699 *object3)
{
  GenFrame_0042ed1c frame;
  s32 state;
  GenObj_rest19_0042ed1c_ptr *entry;
  u32 offset;
  (void) value;
  gen_callee_f02034_0042d9d8(value2, &frame.f_38);
  if (((void *) GT_LOAD_P(GenObj_rest19_0042ed1c_ptr, object3->f_0)) == 0)
  {
    gen_callee_7bbc93_0027d3f4(&frame.f_3c);
    if (R8U_A(object3) != R8U_A(&frame.f_3c))
    {
      gen_callee_a4acde_00257ad8(object3, frame.f_3c);
    }
    gen_callee_3403e7_002579ec(&frame.f_3c);
    if (frame.f_38 != 0)
    {
      offset = 0;
      do
      {
        gen_callee_d4a319_00272aa0(&frame.f_34);
        gen_callee_d4a319_00272aa0(frame.f_30);
        gen_callee_a981a1_0042ead4(value2, &frame.f_34);
        gen_callee_a981a1_0042ead4(value2, frame.f_30);
        entry = GT_LOAD_P(GenObj_rest19_0042ed1c_ptr, object3->f_0);
        offset = offset + 1;
        if (entry == 0)
        {
          gen_callee_c7890d_00257b7c(gen_str_004af0b8);
        }
        GT_LOAD_FN(GenVfn_0042ed1c_2, GT_LOAD_P(GenVt_0042ed1c_ptr, entry->f_0)->f_a0)(entry, &frame.f_34, frame.f_30);
        gen_callee_3403e7_002579ec(frame.f_30);
        gen_callee_5725f3_002579ec(&frame.f_34);
      }
      while (offset < frame.f_38);
    }
  }
  else
  {
    state = GT_LOAD_FN(GenVfn_0042ed1c_1, GT_LOAD_P(GenVt_0042ed1c_obj1, ((GenObj_rest19_0042ed1c_obj1 *) GT_LOAD_P(GenObj_rest19_0042ed1c_ptr, object3->f_0))->f_0)->f_90)(gt_ptr_from_u32(*((u32 *) (((void *) object3) + 0x0))));
    if (state == 0)
    {
      if (frame.f_38 != 0)
      {
        offset = 0;
        do
        {
          gen_callee_d4a319_00272aa0(&frame.f_34);
          gen_callee_d4a319_00272aa0(frame.f_30);
          gen_callee_a981a1_0042ead4(value2, &frame.f_34);
          gen_callee_a981a1_0042ead4(value2, frame.f_30);
          gen_callee_3403e7_002579ec(frame.f_30);
          gen_callee_5725f3_002579ec(&frame.f_34);
          offset = offset + 1;
        }
        while (offset < frame.f_38);
      }
    }
    else
      if (frame.f_38 != 0)
    {
      offset = 0;
      do
      {
        gen_callee_d4a319_00272aa0(frame.f_30);
        gen_callee_d4a319_00272aa0(&frame.f_34);
        gen_callee_a981a1_0042ead4(value2, frame.f_30);
        entry = GT_LOAD_P(GenObj_rest19_0042ed1c_ptr, object3->f_0);
        if (entry == 0)
        {
          gen_callee_c7890d_00257b7c(gen_str_004af0b8);
        }
        GT_LOAD_FN(GenVfn_0042ed1c_2, GT_LOAD_P(GenVt_0042ed1c_ptr, entry->f_0)->f_a4)(&frame.f_40, entry, frame.f_30);
        gen_callee_10fe37_00257ad8(&frame.f_34, frame.f_40);
        gen_callee_3403e7_002579ec(&frame.f_40);
        if (frame.f_34 == 0)
        {
          gen_callee_a981a1_0042ead4(value2, &frame.f_34);
          entry = GT_LOAD_P(GenObj_rest19_0042ed1c_ptr, object3->f_0);
          if (entry == 0)
          {
            gen_callee_c7890d_00257b7c(gen_str_004af0b8);
          }
          GT_LOAD_FN(GenVfn_0042ed1c_2, GT_LOAD_P(GenVt_0042ed1c_ptr, entry->f_0)->f_a0)(entry, frame.f_30, &frame.f_34);
        }
        else
        {
          gen_callee_a981a1_0042ead4(value2, &frame.f_34);
        }
        gen_callee_5725f3_002579ec(&frame.f_34);
        gen_callee_3403e7_002579ec(frame.f_30);
        offset = offset + 1;
      }
      while (offset < frame.f_38);
    }
  }
  return;
}
