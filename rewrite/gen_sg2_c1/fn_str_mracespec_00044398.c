/* GT PSP EBOOT 0x00044398 - leaf helper */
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

void fn_str_mracespec_00044398(u32 value, u32 value2, s32 value3, GenObj_sg2_c1_arg3_3754ec *object4)
{
  GenFrame_00044398 frame;
  u32 result;
  s32 state;
  void *handle;
  u32 result2;
  void *handle2;
  u64 code;
  (void) value;
  if (0 < value3)
  {
    gen_callee_305216_000362f4(&frame.f_34);
    handle2 = (void *) GT_LOAD_P(GenVt_00044398_object4, object4->f_0);
    if (handle2 == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_00498b80);
    }
    result = gen_callee_e8de9f_00034d64();
    handle2 = gen_callee_2796d8_00272f20(handle2, result);
    if (handle2 == 0)
    {
      handle2 = (void *) GT_LOAD_P(GenVt_00044398_object4, object4->f_0);
      if (handle2 == 0)
      {
        gen_callee_c7890d_00257b7c(gen_str_00498b80);
      }
      result = gen_callee_91e219_00267f34();
      state = gen_callee_a6424d_00272f20(handle2, result);
      handle2 = GT_LOAD_P(void, frame.f_34);
      if (state == 0)
      {
        if (GT_LOAD_P(void, frame.f_34) == 0)
        {
          gen_callee_c7890d_00257b7c(gen_str_00498fdc);
          object4 = (void *) GT_LOAD_P(void, object4->f_0_ptr1);
        }
        else
        {
          object4 = (void *) GT_LOAD_P(void, object4->f_0_ptr1);
        }
        if (object4 == 0)
        {
          gen_callee_c7890d_00257b7c(gen_str_00498b80);
          state = 0;
        }
        else
        {
          state = (s32) (__UINTPTR_TYPE__) GT_LOAD_P(GenVt_00044398_object4, object4->f_0);
        }
        code = GT_LOAD_FN(GenVfn_00044398_1, GT_LOAD_P(GenVt_00044398_object4, object4->f_0)->f_50)(object4);
        gen_callee_afbdfb_00034e68(handle2, 0, (u32) code, (u32) (code >> 32));
      }
      else
      {
        object4 = (void *) GT_LOAD_P(void, object4->f_0_ptr1);
        if (object4 == 0)
        {
          gen_callee_c7890d_00257b7c(gen_str_00498b80);
          handle2 = 0;
        }
        else
        {
          handle2 = (void *) GT_LOAD_P(GenVt_00044398_object4, object4->f_0);
        }
        GT_LOAD_FN(GenVfn_00044398_2, GT_LOAD_P(GenVt_00044398_object4, object4->f_0)->f_c)(frame.f_30, object4);
        handle2 = GT_LOAD_P(void, frame.f_34);
        if (GT_LOAD_P(void, frame.f_34) == 0)
        {
          gen_callee_579d10_00257b7c(gen_str_00498fdc, GT_LOAD_P(u8, frame.f_30[0]));
        }
        gen_callee_bf2791_00034e28(handle2, GT_LOAD_P(u8, frame.f_30[0]));
        if ((GT_LOAD_P(u8, frame.f_30[0]) + (-0xc)) == gen_arru8_00570fd0)
        {
        }
        else
        {
          if (gt_xadd_0035c804(GT_LOAD_P(u8, frame.f_30[0]) + (-4), 0xffffffff) < 1)
          {
            gen_callee_dfb6e0_0038142c(GT_LOAD_P(u8, frame.f_30[0]) + (-0xc), frame.f_40);
          }
          else
          {
          }
        }
      }
      if (GT_LOAD_P(void, frame.f_34) == 0)
      {
        gen_callee_c7890d_00257b7c(gen_str_00498fdc);
      }
      result = gen_callee_933ec3_fix4c006b_00034dc4(GT_LOAD_P(void, frame.f_34));
    }
    else
    {
      gen_callee_f71e59_00034fbc(&frame.f_38, object4);
      if (frame.f_38 == 0)
      {
        gen_callee_c7890d_00257b7c(gen_str_00498fdc);
      }
      result = gen_callee_933ec3_00034dc4(frame.f_38);
      gen_callee_5725f3_002579ec(&frame.f_38);
    }
    gen_callee_0a67fe_00043008(&frame.f_3c, value2);
    if (frame.f_3c == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_00498bbc);
    }
    handle = gen_callee_e5e140_00042e50(frame.f_3c);
    gen_callee_5725f3_002579ec(&frame.f_3c);
    result2 = gen_callee_23500f_0012d820(gt_ptr_from_u32(result));
    gen_callee_e09743_000d0e68(handle, 0, result2);
    result2 = gen_callee_79f8b6_0012d82c(gt_ptr_from_u32(result));
    gen_callee_2051a6_000d0ee4(handle, 0, result2);
    result2 = gen_callee_a66ac5_0012d838(gt_ptr_from_u32(result));
    gen_callee_1f35f8_000d0f48(handle, 0, result2);
    result2 = gen_callee_51509e_0012d85c(gt_ptr_from_u32(result));
    gen_callee_e09743_000d0e68(handle, 1, result2);
    result2 = gen_callee_9d91d1_0012d844(gt_ptr_from_u32(result));
    gen_callee_2051a6_000d0ee4(handle, 1, result2);
    result = gen_callee_0c182b_0012d850(gt_ptr_from_u32(result));
    gen_callee_1f35f8_000d0f48(handle, 1, result);
    gen_callee_5725f3_fixde78b1_002579ec(&frame.f_34);
  }
  return;
}
