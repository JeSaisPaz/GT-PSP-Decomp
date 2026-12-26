/* GT PSP EBOOT 0x00040d1c - leaf helper */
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

void fn_str_mgadgetcondition_00040d1c(s32 *object, u32 value2, s32 value3, GenObj_sg2_b1_arg3_8782b4 *object4)
{
  GenFrame_00040d1c frame;
  void *handle;
  u32 result;
  GenObj_sg2_b1_00040d1c_ptr *entry;
  u8 *cursor;
  GenObj_sg2_b1_00040d1c_ptr2 *entry2;
  u32 *handle2;
  (void) value2;
  if (0 < value3)
  {
    gen_callee_74860c_000407e8(&frame.f_30, value2);
    if (frame.f_30 == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_00498948);
    }
    handle = gen_callee_45fb71_00040634(frame.f_30);
    gen_callee_5725f3_002579ec(&frame.f_30);
    entry2 = GT_LOAD_P(GenObj_sg2_b1_00040d1c_ptr2, object4->f_0);
    if (entry2 == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_00498908);
      cursor = 0;
    }
    else
    {
      cursor = (void *) GT_LOAD_P(GenVt_00040d1c_ptr2, entry2->f_0);
    }
    result = GT_LOAD_FN(GenVfn_00040d1c_1, GT_LOAD_P(GenVt_00040d1c_ptr2, entry2->f_0)->f_3c)(entry2);
    entry = gen_callee_57866e_0008fd38(handle, result);
    gen_callee_0f94bd_00294c1c(&frame.f_2c, 3);
    handle2 = GT_LOAD_P(void, GT_LOAD_P(GenObj_sg2_b1_GenObjNest_00040d1c_1, frame.f_2c)->f_14);
    gen_callee_3d8a37_00283eec(&frame.f_34, GenBitsF32(entry->f_0));
    if (handle2 != (&frame.f_34))
    {
      gen_callee_a4acde_00257ad8(handle2, frame.f_34);
    }
    gen_callee_3403e7_002579ec(&frame.f_34);
    handle2 = (void *) (((u8 *) GT_LOAD_P(void, GT_LOAD_P(GenObj_sg2_b1_GenObjNest_00040d1c_1, frame.f_2c)->f_14)) + 4);
    gen_callee_3d8a37_00283eec(&frame.f_38, GenBitsF32(entry->f_4));
    if (handle2 != (&frame.f_38))
    {
      gen_callee_a4acde_00257ad8(handle2, frame.f_38);
    }
    gen_callee_3403e7_002579ec(&frame.f_38);
    handle2 = (void *) (((u8 *) GT_LOAD_P(void, GT_LOAD_P(GenObj_sg2_b1_GenObjNest_00040d1c_1, frame.f_2c)->f_14)) + 8);
    gen_callee_3d8a37_00283eec(&frame.f_3c, GenBitsF32(entry->f_8));
    if (handle2 != (&frame.f_3c))
    {
      gen_callee_a4acde_00257ad8(handle2, frame.f_3c);
    }
    gen_callee_3403e7_002579ec(&frame.f_3c);
    gen_callee_0f94bd_00294c1c(frame.f_28, 2);
    if (GT_LOAD_P(void, GT_LOAD_P(GenObj_sg2_b1_GenObjNest_00040d1c_1, frame.f_28[0])->f_14) == (&frame.f_2c))
    {
      cursor = GT_LOAD_P(void, GT_LOAD_P(GenObj_sg2_b1_GenObjNest_00040d1c_1, frame.f_28[0])->f_14);
    }
    else
    {
      gen_callee_05ffee_00257ad8(GT_LOAD_P(void, GT_LOAD_P(GenObj_sg2_b1_GenObjNest_00040d1c_1, frame.f_28[0])->f_14), GT_LOAD_P(GenObj_sg2_b1_GenObjNest_00040d1c_1, frame.f_2c));
      cursor = GT_LOAD_P(void, GT_LOAD_P(GenObj_sg2_b1_GenObjNest_00040d1c_1, frame.f_28[0])->f_14);
    }
    gen_callee_be5e01_00281b1c(&frame.f_40, (s32) entry->f_c);
    if (((void *) (cursor + 4)) != (&frame.f_40))
    {
      gen_callee_a4acde_00257ad8(cursor + 4, frame.f_40);
    }
    gen_callee_3403e7_002579ec(&frame.f_40);
    if (((void *) object) != frame.f_28)
    {
      gen_callee_05ffee_00257ad8(object, GT_LOAD_P(GenObj_sg2_b1_GenObjNest_00040d1c_1, frame.f_28[0]));
    }
    gen_callee_3403e7_002579ec(frame.f_28);
    gen_callee_3403e7_002579ec(&frame.f_2c);
  }
  return;
}
