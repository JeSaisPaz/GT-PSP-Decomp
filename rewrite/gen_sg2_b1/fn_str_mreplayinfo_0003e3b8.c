/* GT PSP EBOOT 0x0003e3b8 - leaf helper */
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

void fn_str_mreplayinfo_0003e3b8(u8 *object, u32 value2, s32 value3, GenObj_sg2_b1_arg3_222acc *object4)
{
  GenFrame_0003e3b8 frame;
  void *handle;
  u32 result;
  s32 state;
  s32 word;
  GenObj_sg2_b1_0003e3b8_ptr *entry;
  (void) value2;
  if (0 < value3)
  {
    gen_callee_d52541_0003d8b4(frame.f_2c, value2);
    if (frame.f_2c[0] == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_00498584);
    }
    handle = gen_callee_fbfbbf_0003d77c(frame.f_2c[0]);
    gen_callee_5725f3_002579ec(frame.f_2c);
    entry = GT_LOAD_P(GenObj_sg2_b1_0003e3b8_ptr, object4->f_0);
    if (entry == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_00498520);
      state = 0;
    }
    else
    {
      state = (s32) (__UINTPTR_TYPE__) GT_LOAD_P(GenVt_0003e3b8_ptr, entry->f_0);
    }
    result = GT_LOAD_FN(GenVfn_0003e3b8_1, GT_LOAD_P(GenVt_0003e3b8_ptr, entry->f_0)->f_3c)(entry);
    state = gen_callee_c242cc_0008abe0(handle, result);
    handle = 0;
    if (1 < value3)
    {
      entry = GT_LOAD_P(GenObj_sg2_b1_0003e3b8_ptr, object4->f_4);
      if (entry == 0)
      {
        gen_callee_c7890d_00257b7c(gen_str_00498520);
        word = 0;
      }
      else
      {
        word = (s32) (__UINTPTR_TYPE__) GT_LOAD_P(GenVt_0003e3b8_ptr, entry->f_0);
      }
      handle = (void *) GT_LOAD_FN(GenVfn_0003e3b8_2, GT_LOAD_P(GenVt_0003e3b8_ptr, entry->f_0)->f_30)(entry);
    }
    if (state != 0)
    {
      gen_callee_6e20dc_00053ee4(&frame.f_30, state, handle);
      if (((void *) object) != (&frame.f_30))
      {
        gen_callee_a4acde_00257ad8(object, frame.f_30);
      }
      gen_callee_3403e7_002579ec(&frame.f_30);
    }
  }
  return;
}
