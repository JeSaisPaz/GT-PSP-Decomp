/* GT PSP EBOOT 0x003437d4 - leaf helper */
#include "gen_bulk2_33_b.h"

u32 gen_33_b_003437d4(GenObj_33_b_arg0_673883 *object, u32 value2, u32 value3, u32 value4, s32 value5, u8 value6)
{
  GenFrame_003437d4 frame;
  u16 result;
  s32 state;
  u32 result2;
  u32 result3;
  GenObj_33_b_003437d4_ptr *entry;
  GenObj_33_b_003437d4_ptr *entry2;
  u32 *handle;
  u32 *handle2;
  u32 result4;
  if ((((s8) object->f_8c) == '\0') || (value5 < 0))
  {
    result4 = 0;
  }
  else
  {
    gen_callee_00343ab8(frame.f_558);
    frame.f_550 = GT_LOAD_FN(GenVfn_003437d4_1, GT_LOAD_P(GenVt_003437d4_object, object->f_0)->f_3c)(object);
    frame.f_544 = value2;
    gen_callee_00343ae8(frame.f_558, value3, value4);
    frame.f_5a0 = 0;
    state = gen_callee_003424e0(object, value5);
    if (state == 0)
    {
      frame.f_5a0 = gen_callee_00343bb4(frame.f_558);
      result4 = gen_callee_00343bc0(frame.f_558, 0);
      state = gen_callee_00476e08(value5, result4, &frame.f_5a0, 1000000, value6);
      result4 = 0;
      if ((state != (-0x7fbeffff)) && ((result4 = 1, state < 0)))
      {
        if (state == (-0x7fbef8f4))
        {
          GT_LOAD_FN(GenVfn_003437d4_2, GT_LOAD_P(GenVt_003437d4_object, object->f_0)->f_14)(object);
          entry = (GenObj_33_b_003437d4_ptr *) GT_LOAD_FN(GenVfn_003437d4_3, GT_LOAD_P(GenVt_003437d4_object, object->f_0)->f_80)(object, value5);
          if (entry == 0)
          {
            GT_LOAD_FN(GenVfn_003437d4_4, GT_LOAD_P(GenVt_003437d4_object, object->f_0)->f_a4)(object, value5);
            state = (s32) (__UINTPTR_TYPE__) GT_LOAD_P(GenVt_003437d4_object, object->f_0);
          }
          else
          {
            gen_callee_0033ba98(((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) frame.f_59c)))))))))))) + 1);
            gen_callee_0033ba98(frame.f_582);
            frame.f_59c[0] = 0;
            gen_callee_0033b838(frame.f_59c + 1);
            gen_callee_0033b838(frame.f_582);
            frame.f_56c = 0;
            handle2 = ((void *) entry) + 0x40;
            frame.f_56b = 0;
            frame.f_56a = 0;
            frame.f_568 = 0;
            frame.f_564 = 0;
            frame.f_560 = 0;
            frame.f_55c = 0;
            entry2 = (void *) frame.f_59c;
            do
            {
              result4 = entry->f_4;
              result2 = entry->f_8;
              result3 = entry->f_c;
              entry2->f_0 = entry->f_0;
              entry = ((void *) entry) + 0x10;
              handle = ((void *) entry2) + 0x10;
              entry2->f_4 = result4;
              entry2->f_8 = result2;
              entry2->f_c = result3;
              entry2 = (void *) handle;
            }
            while (((void *) entry) != handle2);
            state = (s32) (__UINTPTR_TYPE__) GT_LOAD_P(GenVt_003437d4_object, object->f_0);
            *handle = entry->f_0;
            GT_LOAD_FN(GenVfn_003437d4_4, GT_LOAD_P(GenVt_003437d4_object, object->f_0)->f_a4)(object, value5);
            GT_LOAD_FN(GenVfn_003437d4_5, GT_LOAD_P(GenVt_003437d4_object, object->f_0)->f_94)(object, frame.f_59c);
            state = (s32) (__UINTPTR_TYPE__) GT_LOAD_P(GenVt_003437d4_object, object->f_0);
          }
          result4 = 0;
          GT_LOAD_FN(GenVfn_003437d4_2, GT_LOAD_P(GenVt_003437d4_object, object->f_0)->f_18)(object);
        }
        else
        {
          result4 = 0;
        }
      }
    }
    else
    {
      gen_callee_0033ba98(frame.f_59c);
      state = gen_callee_00343708(object, value5, 0, frame.f_59c);
      if (state == 0)
      {
        result4 = 0;
      }
      else
      {
        result4 = gen_callee_0033b8a0(frame.f_59c);
        result = gen_callee_0033ba54(frame.f_59c);
        result2 = gen_callee_00343bc0(frame.f_558, 0);
        result3 = gen_callee_00343bb4(frame.f_558);
        state = gen_callee_00476e48(value5, result4, result, result2, result3, 1000000, value6);
        if (state < 0)
        {
          result4 = 0;
        }
        else
        {
          frame.f_5a0 = gen_callee_00343bb4(frame.f_558);
          result4 = 1;
        }
      }
    }
    gen_callee_00343acc(frame.f_558);
  }
  return result4;
}
