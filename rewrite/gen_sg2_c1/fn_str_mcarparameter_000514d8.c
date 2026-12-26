/* GT PSP EBOOT 0x000514d8 - leaf helper */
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

void fn_str_mcarparameter_000514d8(u32 value, u32 value2, s32 value3, GenObj_sg2_c1_arg3_cb939e *object4)
{
  GenFrame_000514d8 frame;
  u64 code;
  s32 colour;
  u32 result;
  void *handle;
  GenObj_sg2_c1_000514d8_ptr *entry;
  (void) value;
  if (2 < value3)
  {
    handle = (void *) GT_LOAD_P(GenVt_000514d8_object4, object4->f_0);
    if (handle == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_0049a14c);
    }
    result = gen_callee_91e219_00267f34();
    handle = gen_callee_2796d8_00272f20(handle, result);
    entry = (void *) GT_LOAD_P(void, object4->f_0_ptr1);
    if (handle == 0)
    {
      if (entry == 0)
      {
        gen_callee_c7890d_00257b7c(gen_str_0049a14c);
        handle = 0;
      }
      else
      {
        handle = (void *) GT_LOAD_P(GenVt_000514d8_ptr, entry->f_0);
      }
      code = GT_LOAD_FN(GenVfn_000514d8_1, GT_LOAD_P(GenVt_000514d8_object4, *(GT_PTR32(GenVt_000514d8_object4) *) entry)->f_50)(entry);
    }
    else
    {
      if (entry == 0)
      {
        gen_callee_c7890d_00257b7c(gen_str_0049a14c);
        handle = 0;
      }
      else
      {
        handle = (void *) GT_LOAD_P(GenVt_000514d8_ptr, entry->f_0);
      }
      GT_LOAD_FN(GenVfn_000514d8_2, GT_LOAD_P(GenVt_000514d8_object4, *(GT_PTR32(GenVt_000514d8_object4) *) entry)->f_c)(frame.f_28, entry);
      code = gen_callee_a9dabb_0012d014(GT_LOAD_P(u8, frame.f_28[0]));
      if (((GT_LOAD_P(u8, frame.f_28[0]) + (-0xc)) != gen_arru8_00570fd0) && ((gt_xadd_0035c804(GT_LOAD_P(u8, frame.f_28[0]) + (-4), 0xffffffff) < 1)))
      {
        gen_callee_dfb6e0_0038142c(GT_LOAD_P(u8, frame.f_28[0]) + (-0xc), frame.f_30);
      }
    }
    gen_callee_9be2f7_000507c4(&frame.f_2c, value2);
    if (frame.f_2c == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_0049a188);
    }
    result = gen_callee_965f2e_00050678(frame.f_2c);
    gen_callee_5725f3_002579ec(&frame.f_2c);
    entry = GT_LOAD_P(GenObj_sg2_c1_000514d8_ptr, object4->f_4);
    if (entry == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_0049a14c);
      handle = 0;
    }
    else
    {
      handle = (void *) GT_LOAD_P(GenVt_000514d8_ptr, entry->f_0);
    }
    colour = (s32) GT_LOAD_FN(GenVfn_000514d8_1, GT_LOAD_P(GenVt_000514d8_object4, *(GT_PTR32(GenVt_000514d8_object4) *) entry)->f_3c)(entry);
    entry = GT_LOAD_P(GenObj_sg2_c1_000514d8_ptr, object4->f_8);
    if (entry == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_0049a14c);
    }
    gen_callee_f5b1d0_000a26a4(result, 0, (u32) code, (u32) (code >> 32), colour, (s32) GT_LOAD_FN(GenVfn_000514d8_1, GT_LOAD_P(GenVt_000514d8_ptr, entry->f_0)->f_3c)(entry));
  }
  return;
}
