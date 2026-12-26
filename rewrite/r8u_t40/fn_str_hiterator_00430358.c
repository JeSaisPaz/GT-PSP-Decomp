/* GT PSP EBOOT 0x00430358 - leaf helper */
#include "r8u_t40.h"
#pragma GCC optimize ("O1")
#pragma GCC diagnostic ignored "-Wmisleading-indentation"
#pragma GCC diagnostic ignored "-Wunused-value"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 fn_str_hiterator_00430358(u32 value, u32 value2, GenObj_rest19_arg2_c19b68 *object3)
{
  GenFrame_00430358 frame;
  u32 result;
  GenObj_rest19_00430358_tmp2 *entry;
  s32 state;
  GenObj_rest19_00430358_ptr *entry2;
  (void) value;
  entry2 = GT_LOAD_P(GenObj_rest19_00430358_ptr, object3->f_0);
  if (entry2 == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_004af0b8);
  }
  result = GT_LOAD_FN(GenVfn_00430358_2, GT_LOAD_P(GenVt_00430358_ptr, entry2->f_0)->f_94)(entry2);
  gen_callee_ed1f98_0042da00(value2, result);
  entry2 = GT_LOAD_P(GenObj_rest19_00430358_ptr, object3->f_0);
  if (entry2 == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_004af0b8);
    entry = 0;
  }
  else
  {
    entry = (void *) GT_LOAD_P(void, entry2->f_0_ptr1);
  }
  GT_LOAD_FN(GenVfn_00430358_4, ((GenVt_00430358_tmp2 *) entry)->f_a8)(&frame.f_28, entry2);
  while (1)
  {
    entry = GT_LOAD_P(GenObj_rest19_00430358_tmp2, frame.f_28);
    if (GT_LOAD_P(GenObj_rest19_00430358_tmp2, frame.f_28) == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_004af150);
      entry2 = 0;
    }
    else
    {
      entry2 = GT_LOAD_P(void, GT_LOAD_P(GenObj_rest19_00430358_tmp2, frame.f_28)->f_14);
    }
    state = GT_LOAD_FN(GenVfn_00430358_3, GT_LOAD_P(GenVt_00430358_ptr, entry2->f_0)->f_8)(entry2);
    if (state == 0)
      break;
    GT_LOAD_FN(GenVfn_00430358_1, GT_LOAD_P(GenVt_00430358_obj1, ((GenObj_rest19_00430358_obj1 *) GT_LOAD_P(void, entry->f_14))->f_0)->f_c)(((GenObj_rest19_00430358_obj1 *) GT_LOAD_P(void, entry->f_14)));
    if (GT_LOAD_P(GenObj_rest19_00430358_tmp2, frame.f_28) == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_004af150);
      entry2 = 0;
    }
    else
    {
      entry2 = GT_LOAD_P(void, GT_LOAD_P(GenObj_rest19_00430358_tmp2, frame.f_28)->f_14);
    }
    gen_callee_0ea806_fix0cd70e_00272abc(&frame.f_24, R8U_P(R8U_A((void *) entry2) + 4));
    entry2 = (void *) GT_LOAD_P(GenObj_rest19_GenObjNest_00430358_2, frame.f_24);
    if (GT_LOAD_P(GenObj_rest19_GenObjNest_00430358_2, frame.f_24) == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_004af0b8);
      entry = 0;
    }
    else
    {
      entry = GT_LOAD_P(void, GT_LOAD_P(GenObj_rest19_GenObjNest_00430358_2, frame.f_24)->f_0_ptr);
    }
    GT_LOAD_FN(GenVfn_00430358_5, ((GenVt_00430358_tmp2 *) entry)->f_84)(frame.f_2c, entry2, 0);
    gen_callee_092928_00430248(value2, frame.f_2c);
    gen_callee_3403e7_002579ec(frame.f_2c);
    entry2 = (void *) GT_LOAD_P(GenObj_rest19_GenObjNest_00430358_2, frame.f_24);
    if (GT_LOAD_P(GenObj_rest19_GenObjNest_00430358_2, frame.f_24) == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_004af0b8);
      entry = 0;
    }
    else
    {
      entry = GT_LOAD_P(void, GT_LOAD_P(GenObj_rest19_GenObjNest_00430358_2, frame.f_24)->f_0_ptr);
    }
    GT_LOAD_FN(GenVfn_00430358_5, ((GenVt_00430358_tmp2 *) entry)->f_84)(frame.f_30, entry2, 1);
    gen_callee_092928_00430248(value2, frame.f_30);
    gen_callee_3403e7_002579ec(frame.f_30);
    gen_callee_3403e7_002579ec(&frame.f_24);
  }

  return gen_callee_3403e7_002579ec(&frame.f_28);
}
