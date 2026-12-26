/* GT PSP EBOOT 0x00048f78 - leaf helper */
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

void fn_str_mcarthin_00048f78(u32 *object, u32 value2, s32 value3, GenObj_sg2_c1_arg3_6716bd *object4)
{
  GenFrame_00048f78 frame;
  u16 result;
  u32 result2;
  void *handle;
  void *handle2;
  u64 result3;
  if (value3 < 1)
  {
    gen_callee_8e365f_00048868(&frame.f_3c, gt_ptr_from_u32(value2));
    if (frame.f_3c == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_00499094);
    }
    result3 = GT_LOAD_P(GenObj_sg2_c1_GenObjNest_00048f78_1, frame.f_3c)->f_18;
    gen_callee_e90c9d_00259ee8(&frame.f_38, 0, (u32) result3, (u32) (result3 >> 32));
    if (object != (&frame.f_38))
    {
      gen_callee_a4acde_00257ad8(object, frame.f_38);
    }
    gen_callee_3403e7_002579ec(&frame.f_38);
    gen_callee_5725f3_002579ec(&frame.f_3c);
  }
  else
  {
    handle = GT_LOAD_P(void, object4->f_0_ptr1);
    if (handle == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_0049908c);
    }
    result2 = gen_callee_91e219_00267f34();
    handle = gen_callee_2796d8_00272f20(handle, result2);
    if (handle == 0)
    {
      gen_callee_474550_00048868(&frame.f_30, value2);
      if (GT_LOAD_P(GenObj_sg2_c1_GenObjNest_00048f78_1, frame.f_30) == 0)
      {
        gen_callee_c7890d_00257b7c(gen_str_00499094);
      }
      handle2 = GT_LOAD_P(void, object4->f_0_ptr1);
      if (handle2 == 0)
      {
        gen_callee_c7890d_00257b7c(gen_str_0049908c);
      }
      result3 = GT_LOAD_FN(GenVfn_00048f78_1, GT_LOAD_P(GenVt_00048f78_object4, *(const u32 *) handle2)->f_50)(handle2);
      GT_LOAD_P(GenObj_sg2_c1_GenObjNest_00048f78_1, frame.f_30)->f_18 = result3;
      gen_callee_3403e7_002579ec(&frame.f_30);
    }
    else
    {
      handle2 = GT_LOAD_P(void, object4->f_0_ptr1);
      if (handle2 == 0)
      {
        gen_callee_c7890d_00257b7c(gen_str_0049908c);
      }
      GT_LOAD_FN(GenVfn_00048f78_2, GT_LOAD_P(GenVt_00048f78_object4, *(const u32 *) handle2)->f_c)(frame.f_28, handle2);
      gen_callee_474550_00048868(&frame.f_2c, value2);
      if (GT_LOAD_P(GenObj_sg2_c1_GenObjNest_00048f78_1, frame.f_2c) == 0)
      {
        gen_callee_c7890d_00257b7c(gen_str_00499094);
      }
      result3 = gen_callee_17a2ee_0012c170(GT_LOAD_P(u8, frame.f_28[0]));
      GT_LOAD_P(GenObj_sg2_c1_GenObjNest_00048f78_1, frame.f_2c)->f_18 = result3;
      gen_callee_3403e7_002579ec(&frame.f_2c);
      if (((GT_LOAD_P(u8, frame.f_28[0]) + (-0xc)) != gen_arru8_00570fd0) && ((gt_xadd_0035c804(GT_LOAD_P(u8, frame.f_28[0]) + (-4), 0xffffffff) < 1)))
      {
        gen_callee_dfb6e0_0038142c(GT_LOAD_P(u8, frame.f_28[0]) + (-0xc), frame.f_40);
      }
    }
    if (1 < value3)
    {
      gen_callee_474550_00048868(&frame.f_34, value2);
      if (GT_LOAD_P(GenObj_sg2_c1_GenObjNest_00048f78_3, frame.f_34) == 0)
      {
        gen_callee_c7890d_00257b7c(gen_str_00499094);
      }
      handle2 = GT_LOAD_P(void, object4->f_4);
      if (handle2 == 0)
      {
        gen_callee_c7890d_00257b7c(gen_str_0049908c);
      }
      result = GT_LOAD_FN(GenVfn_00048f78_3, GT_LOAD_P(GenVt_00048f78_object4, *(const u32 *) handle2)->f_3c)(handle2);
      GT_LOAD_P(GenObj_sg2_c1_GenObjNest_00048f78_3, frame.f_34)->f_20 = result;
      gen_callee_3403e7_002579ec(&frame.f_34);
    }
  }
  return;
}
