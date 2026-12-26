/* GT PSP EBOOT 0x00051990 - leaf helper */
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

void fn_str_mcarparameter_00051990(u32 *object, u32 value2, s32 value3, GenObj_sg2_c1_arg3_bd28bc *object4)
{
  GenFrame_00051990 frame;
  u64 code;
  void *handle;
  void *handle2;
  u32 *handle3;
  if (0 < value3)
  {
    handle2 = (void *) GT_LOAD_P(GenVt_00051990_object4, object4->f_0);
    if (handle2 == 0)
    {
      handle3 = &frame.f_30;
      gen_callee_7fbf53_00293a6c(handle3, 0);
      if (object != handle3)
      {
        gen_callee_a4acde_00257ad8(object, frame.f_30);
      }
    }
    else
    {
      handle = gen_callee_87c926_00267f34();
      handle2 = gen_callee_b02997_00272f20(handle2, handle);
      if (handle2 == 0)
      {
        gen_callee_9be2f7_000507c4(&frame.f_34, value2);
        if (frame.f_34 == 0)
        {
          gen_callee_c7890d_00257b7c(gen_str_0049a188);
        }
        handle = gen_callee_c5c541_00050678(frame.f_34);
        gen_callee_5725f3_002579ec(&frame.f_34);
        object4 = (void *) GT_LOAD_P(void, object4->f_0_ptr1);
        if (object4 == 0)
        {
          gen_callee_c7890d_00257b7c(gen_str_0049a14c);
          handle2 = 0;
        }
        else
        {
          handle2 = (void *) GT_LOAD_P(GenVt_00051990_object4, object4->f_0);
        }
        code = GT_LOAD_FN(GenVfn_00051990_1, GT_LOAD_P(GenVt_00051990_object4, object4->f_0)->f_50)(object4);
        handle = gen_callee_66829b_000a18a4(handle, 0, (u32) code, (u32) (code >> 32));
      }
      else
      {
        gen_callee_9be2f7_000507c4(&frame.f_38, value2);
        if (frame.f_38 == 0)
        {
          gen_callee_c7890d_00257b7c(gen_str_0049a188);
        }
        handle = gen_callee_c5c541_00050678(frame.f_38);
        gen_callee_5725f3_002579ec(&frame.f_38);
        object4 = (void *) GT_LOAD_P(void, object4->f_0_ptr1);
        if (object4 == 0)
        {
          gen_callee_c7890d_00257b7c(gen_str_0049a14c);
          handle2 = 0;
        }
        else
        {
          handle2 = (void *) GT_LOAD_P(GenVt_00051990_object4, object4->f_0);
        }
        GT_LOAD_FN(GenVfn_00051990_2, GT_LOAD_P(GenVt_00051990_object4, object4->f_0)->f_c)(frame.f_2c, object4);
        handle = gen_callee_c025e4_000a1820(handle, GT_LOAD_P(u8, frame.f_2c[0]));
        if (((GT_LOAD_P(u8, frame.f_2c[0]) + (-0xc)) != gen_arru8_00570fd0) && ((gt_xadd_0035c804(GT_LOAD_P(u8, frame.f_2c[0]) + (-4), 0xffffffff) < 1)))
        {
          gen_callee_dfb6e0_0038142c(GT_LOAD_P(u8, frame.f_2c[0]) + (-0xc), frame.f_40);
        }
      }
      handle3 = &frame.f_3c;
      gen_callee_4ab686_00293a6c(handle3, handle);
      if (object != handle3)
      {
        gen_callee_a4acde_00257ad8(object, frame.f_3c);
      }
    }
    gen_callee_3403e7_002579ec(handle3);
  }
  return;
}
