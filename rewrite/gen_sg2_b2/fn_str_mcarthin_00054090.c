/* GT PSP EBOOT 0x00054090 - leaf helper */
#include "gen_sg2_b2.h"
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

void fn_str_mcarthin_00054090(u32 *object, u32 value2, s32 value3, GenObj_sg2_b2_arg3_01fc7c *object4)
{
  GenFrame_00054090 frame;
  s16 word;
  GenObj_sg2_b2_00054090_ptr *entry;
  void *handle;
  void *handle2;
  handle2 = 0;
  if (1 < value3)
  {
    entry = GT_LOAD_P(GenObj_sg2_b2_00054090_ptr, object4->f_4);
    if (entry == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_0049a14c);
      handle = 0;
    }
    else
    {
      (void) handle;
    }
    handle2 = (void *) GT_LOAD_FN(GenVfn_00054090_1, GT_LOAD_P(GenVt_00054090_ptr, entry->f_0)->f_30)(entry);
  }
  gen_callee_9be2f7_000507c4(&frame.f_34, value2);
  if (frame.f_34 == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_0049a188);
  }
  gen_callee_9271a6_00053fc4(frame.f_34, handle2);
  gen_callee_5725f3_002579ec(&frame.f_34);
  if (0 < value3)
  {
    handle = (void *) GT_LOAD_P(void, *((GT_PTR32(void) *) (void *) object4));
    if (handle == 0)
    {
      gen_callee_7fbf53_00293a6c(&frame.f_38, 0);
      if (object != (&frame.f_38))
      {
        gen_callee_a4acde_00257ad8(object, frame.f_38);
      }
      gen_callee_3403e7_002579ec(&frame.f_38);
    }
    else
    {
      handle2 = gen_callee_ab6da2_00048458();
      handle = gen_callee_b02997_00272f20(handle, handle2);
      if (handle == 0)
      {
        gen_callee_63908b_00051990(object, value2, value3, object4);
      }
      else
      {
        gen_callee_d8a522_00048868(frame.f_30, object4);
        gen_callee_9be2f7_000507c4(&frame.f_3c, value2);
        if (frame.f_3c == 0)
        {
          gen_callee_c7890d_00257b7c(gen_str_0049a188);
        }
        handle2 = gen_callee_c5c541_00050678(frame.f_3c);
        gen_callee_5725f3_002579ec(&frame.f_3c);
        if (GT_LOAD_P(GenObj_sg2_b2_GenObjNest_00054090_1, frame.f_30[0]) == 0)
        {
          gen_callee_c7890d_00257b7c(gen_str_0049a548);
        }
        gen_callee_7aa85c_000a18a4(handle2, 0, *((u32 *) (((void *) GT_LOAD_P(void, frame.f_30[0])) + 0x18)), *((u32 *) (((void *) GT_LOAD_P(void, frame.f_30[0])) + 0x1c)));
        if (GT_LOAD_P(GenObj_sg2_b2_GenObjNest_00054090_1, frame.f_30[0]) == 0)
        {
          gen_callee_c7890d_00257b7c(gen_str_0049a548);
          word = 0;
        }
        else
        {
          word = GT_LOAD_P(GenObj_sg2_b2_GenObjNest_00054090_1, frame.f_30[0])->f_20;
        }
        gen_callee_ec85b7_000a199c(handle2, (s32) word);
        gen_callee_7fbf53_00293a6c(&frame.f_40, 1);
        if (object != (&frame.f_40))
        {
          gen_callee_a4acde_00257ad8(object, frame.f_40);
        }
        gen_callee_3403e7_002579ec(&frame.f_40);
        gen_callee_3403e7_002579ec(frame.f_30);
      }
    }
  }
  return;
}
