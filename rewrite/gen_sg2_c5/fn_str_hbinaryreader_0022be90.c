/* GT PSP EBOOT 0x0022be90 - leaf helper */
#include "gen_sg2_c5.h"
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

void fn_str_hbinaryreader_0022be90(u32 *object, u32 value2, s32 value3, GenObj_sg2_c5_arg3_23f4c2 *object4)
{
  GenFrame_0022be90 frame;
  u32 result;
  GenObj_sg2_c5_0022be90_ptr *entry;
  GenObj_sg2_c5_0022be90_tmp2 *entry2;
  GenObj_sg2_c5_0022be90_tmp3 *entry3;
  u32 result2;
  u32 result3;
  u32 result4;
  (void) value2;
  if (0 < value3)
  {
    result4 = 0;
    if (1 < value3)
    {
      entry = GT_LOAD_P(GenObj_sg2_c5_0022be90_ptr, object4->f_4);
      if (entry == 0)
      {
        gen_callee_c7890d_00257b7c(gen_str_004a8378);
        entry2 = 0;
      }
      else
      {
        entry2 = (void *) GT_LOAD_P(GenVt_0022be90_ptr, entry->f_0);
      }
      result4 = GT_LOAD_FN(GenVfn_0022be90_1, GT_LOAD_P(GenVt_0022be90_ptr, entry->f_0)->f_3c)(entry);
    }
    result3 = 1;
    if (2 < value3)
    {
      entry = GT_LOAD_P(GenObj_sg2_c5_0022be90_ptr, object4->f_8);
      if (entry == 0)
      {
        gen_callee_c7890d_00257b7c(gen_str_004a8378);
        entry2 = 0;
      }
      else
      {
        entry2 = (void *) GT_LOAD_P(GenVt_0022be90_ptr, entry->f_0);
      }
      result3 = GT_LOAD_FN(GenVfn_0022be90_1, GT_LOAD_P(GenVt_0022be90_ptr, entry->f_0)->f_30)(entry);
    }
    entry2 = (void *) GT_LOAD_P(GenObj_sg2_c5_arg3_23f4c2, object4->f_0);
    if (entry2 == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_004a8378);
    }
    result = gen_callee_92bdd3_002403e0();
    entry2 = gen_callee_a33a93_00272f20(entry2, result);
    if (entry2 == 0)
    {
      entry2 = (void *) GT_LOAD_P(GenObj_sg2_c5_arg3_23f4c2, object4->f_0);
      if (entry2 == 0)
      {
        gen_callee_c7890d_00257b7c(gen_str_004a8378);
      }
      result = gen_callee_91e219_00267f34();
      entry2 = gen_callee_a33a93_00272f20(entry2, result);
      if (entry2 == 0)
      {
        gen_callee_7fbf53_00293a6c(&frame.f_3c, 0);
        if (object != (&frame.f_3c))
        {
          gen_callee_a4acde_00257ad8(object, frame.f_3c);
        }
        gen_callee_3403e7_002579ec(&frame.f_3c);
      }
      else
      {
        object4 = GT_LOAD_P(GenObj_sg2_c5_arg3_23f4c2, object4->f_0);
        if (object4 == 0)
        {
          gen_callee_c7890d_00257b7c(gen_str_004a8378);
          entry2 = 0;
        }
        else
        {
          entry2 = (void *) GT_LOAD_P(GenObj_sg2_c5_arg3_23f4c2, object4->f_0);
        }
        GT_LOAD_FN(GenVfn_0022be90_2, GT_LOAD_P(GenVt_0022be90_ptr, *(GT_PTR32(GenVt_0022be90_ptr) *) object4)->f_c)(frame.f_30, object4);
        result = gen_callee_ee708e_00305a04(GT_LOAD_P(void, gen_ptr_004f2648));
        result4 = gen_callee_626403_0032c8fc(result, GT_LOAD_P(GenObj_sg2_c5_0022be90_tmp3, frame.f_30[0]), *((u32 *) (((GenObj_sg2_c5_0022be90_tmp3 *) ((void *) GT_LOAD_P(GenObj_sg2_c5_0022be90_tmp3, frame.f_30[0]) + (-0xc))))), result4, result3, 0);
        gen_callee_7fbf53_00293a6c(&frame.f_38, result4);
        if (object != (&frame.f_38))
        {
          gen_callee_a4acde_00257ad8(object, frame.f_38);
        }
        gen_callee_3403e7_002579ec(&frame.f_38);
        if ((((void *) (((GenObj_sg2_c5_0022be90_tmp3 *) ((void *) GT_LOAD_P(GenObj_sg2_c5_0022be90_tmp3, frame.f_30[0]) + (-0xc))))) != gen_arru8_00570fd0) && ((gt_xadd_0035c804(((GenObj_sg2_c5_0022be90_tmp3 *) ((void *) GT_LOAD_P(GenObj_sg2_c5_0022be90_tmp3, frame.f_30[0]) + (-4))), 0xffffffff) < 1)))
        {
          gen_callee_dfb6e0_0038142c(((GenObj_sg2_c5_0022be90_tmp3 *) ((void *) GT_LOAD_P(GenObj_sg2_c5_0022be90_tmp3, frame.f_30[0]) + (-0xc))), frame.f_40);
        }
      }
    }
    else
    {
      gen_callee_f2d445_002409b8(frame.f_30, object4);
      result = gen_callee_ee708e_00305a04(GT_LOAD_P(void, gen_ptr_004f2648));
      entry2 = (void *) GT_LOAD_P(GenObj_sg2_c5_0022be90_tmp3, frame.f_30[0]);
      entry3 = GT_LOAD_P(GenObj_sg2_c5_0022be90_tmp3, frame.f_30[0]);
      if (GT_LOAD_P(GenObj_sg2_c5_0022be90_tmp3, frame.f_30[0]) == 0)
      {
        gen_callee_c7890d_00257b7c(gen_str_004a8380);
        entry3 = GT_LOAD_P(GenObj_sg2_c5_0022be90_tmp3, frame.f_30[0]);
      }
      result2 = entry2->f_14;
      if (entry3 == 0)
      {
        gen_callee_c7890d_00257b7c(gen_str_004a8380);
      }
      result4 = gen_callee_2a9a31_0032c8fc(result, result2, entry3->f_18, result4, result3, 0);
      gen_callee_7fbf53_00293a6c(&frame.f_34, result4);
      if (object != (&frame.f_34))
      {
        gen_callee_a4acde_00257ad8(object, frame.f_34);
      }
      gen_callee_3403e7_002579ec(&frame.f_34);
      gen_callee_3403e7_002579ec(frame.f_30);
    }
  }
  return;
}
