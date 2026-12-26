/* GT PSP EBOOT 0x00041cb0 - leaf helper */
#include "gen_sg2_c1.h"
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

u32 fn_str_mgamecondition_00041cb0(s32 *object, u32 value2, s32 value3, u32 value4)
{
  GenFrame_00041cb0 frame;
  void *handle;
  GenObj_sg2_c1_00041cb0_ptr *entry;
  s32 state;
  GenObj_sg2_c1_00041cb0_ptr2 *entry2;
  u32 *handle2;
  if (value3 == 0)
  {
    gen_callee_f59803_000418d0(&frame.f_34, value2);
    if (frame.f_34 == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_00498a90);
    }
    handle = gen_callee_427d09_00041798(frame.f_34);
    gen_callee_5725f3_002579ec(&frame.f_34);
    entry = gen_callee_06049d_00090140(handle);
    gen_callee_0f94bd_00294c1c(frame.f_2c, 2);
    handle2 = GT_LOAD_P(void, GT_LOAD_P(GenObj_sg2_c1_00041cb0_ptr2, frame.f_2c[0])->f_14_ptr2);
    gen_callee_be5e01_00281b1c(&frame.f_38, entry->f_0);
    if (handle2 != (&frame.f_38))
    {
      gen_callee_a4acde_00257ad8(handle2, frame.f_38);
    }
    gen_callee_3403e7_002579ec(&frame.f_38);
    if (entry->f_0 == 9)
    {
      gen_callee_0f94bd_00294c1c(&frame.f_30, 1);
      handle2 = (void *) GT_LOAD_P(GenObj_sg2_c1_GenObjNest_00041cb0_4, GT_LOAD_P(GenObj_sg2_c1_00041cb0_ptr2, frame.f_30)->f_14);
      gen_callee_be5e01_00281b1c(&frame.f_3c, entry->f_4);
      if (handle2 != (&frame.f_3c))
      {
        gen_callee_a4acde_00257ad8(handle2, frame.f_3c);
      }
      gen_callee_3403e7_002579ec(&frame.f_3c);
      entry = (void *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) GT_LOAD_P(void, GT_LOAD_P(GenObj_sg2_c1_00041cb0_ptr2, frame.f_2c[0])->f_14_ptr2)) + 4);
      if (((void *) entry) != (&frame.f_30))
      {
        gen_callee_1a9d02_00257ad8(entry, GT_LOAD_P(GenObj_sg2_c1_00041cb0_ptr2, frame.f_30));
      }
      gen_callee_3403e7_002579ec(&frame.f_30);
    }
    if (((void *) object) != frame.f_2c)
    {
      gen_callee_05ffee_00257ad8(object, GT_LOAD_P(GenObj_sg2_c1_00041cb0_ptr2, frame.f_2c[0]));
    }
    return gen_callee_3403e7_002579ec(frame.f_2c);
  }
  else
  {
    gen_callee_4b1528_00294674(&frame.f_30, value4);
    gen_callee_f59803_000418d0(&frame.f_40, value2);
    if (frame.f_40 == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_00498a90);
    }
    handle = gen_callee_427d09_00041798(frame.f_40);
    gen_callee_5725f3_002579ec(&frame.f_40);
    entry = gen_callee_3d5bf8_0009014c(handle);
    entry2 = GT_LOAD_P(void, GT_LOAD_P(GenObj_sg2_c1_GenObjNest_00041cb0_4, GT_LOAD_P(GenObj_sg2_c1_00041cb0_ptr2, frame.f_30)->f_14)->f_0);
    if (entry2 == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_00498a54);
      state = 0;
    }
    else
    {
      (void) state;
    }
    state = GT_LOAD_FN(GenVfn_00041cb0_1, GT_LOAD_P(GenVt_00041cb0_ptr2, entry2->f_0)->f_3c)(entry2);
    entry->f_0 = state;
    if ((GT_LOAD_P(GenObj_sg2_c1_GenObjNest_00041cb0_4, GT_LOAD_P(GenObj_sg2_c1_00041cb0_ptr2, frame.f_30)->f_14)->f_4 != 0) && (state == 9))
    {
      gen_callee_297b82_00294674(frame.f_2c, (GenObj_sg2_c1_GenObjNest_00041cb0_4 *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) GT_LOAD_P(GenObj_sg2_c1_GenObjNest_00041cb0_4, GT_LOAD_P(GenObj_sg2_c1_00041cb0_ptr2, frame.f_30)->f_14)) + 4));
      entry2 = (GenObj_sg2_c1_00041cb0_ptr2 *)(__INTPTR_TYPE__) (*(GT_LOAD_P(u32, *((GT_PTR32(u32) *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) GT_LOAD_P(GenObj_sg2_c1_00041cb0_ptr2, frame.f_2c[0])) + 20)))));
      if (entry2 == 0)
      {
        gen_callee_c7890d_00257b7c(gen_str_00498a54);
        state = 0;
      }
      else
      {
        (void) state;
      }
      state = GT_LOAD_FN(GenVfn_00041cb0_1, GT_LOAD_P(GenVt_00041cb0_ptr2, entry2->f_0)->f_3c)(entry2);
      entry->f_4 = state;
      gen_callee_3403e7_002579ec(frame.f_2c);
    }
    return gen_callee_3403e7_002579ec(&frame.f_30);
  }
}
