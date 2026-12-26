/* GT PSP EBOOT 0x00458160 - leaf helper */
#include "r8u_t31.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

u64 r8u_t31_00458160(u32 value, GenObj_t31_arg1_5b5830 *object2, GenObj_t31_arg2_29a010 *object3, s32 *object4, s32 value5, s32 value6, u32 value7, s32 value8, u32 *object9)
{
  GenFrame_00458160 frame;
  GenObj_t31_00458160_ptr *entry;
  u32 state;
  u32 state2;
  s32 state3;
  s8 word;
  u32 state4;
  GenObj_t31_00458160_ptr2 *entry2;
  s32 offset;
  u32 state5;
  (void) value;
  offset = 10;
  entry2 = GT_LOAD_P(GenObj_t31_00458160_ptr2, object2->f_0);
  GT_STORE_P(frame.f_4c , (u32 *) GT_LOAD_P(void, object3->f_0));
  state4 = object2->f_4;
  state5 = object3->f_4;
  entry = gen_callee_00360c80(value8 + 0x6c);
  if ((value7 != 2) && ((offset = 1000, value7 != 4)))
  {
    offset = 1;
  }
  frame.f_44 = 0;
  frame.f_48 = 0;
  if (entry2 == 0)
    goto label_1;
  label_2:
  if (state4 == 0xffffffff)
  {
    if (R8U_A((void *) GT_LOAD_P(GenObj_t31_GenObjNest_00458160_1, entry2->f_8)) < R8U_A((void *) GT_LOAD_P(void, entry2->f_c_ptr)))
    {
      state2 = (u32) GT_LOAD_P(GenObj_t31_GenObjNest_00458160_1, entry2->f_8)->f_0;
    }
    else
    {
      state2 = GT_LOAD_FN(GenVfn_00458160_1, GT_LOAD_P(GenVt_00458160_ptr2, entry2->f_0)->f_24)(entry2);
    }
    if (state2 == 0xffffffff)
    {
      entry2 = 0;
      state4 = 0xffffffff;
    }
    else
    {
      state4 = state2;
    }
  }
  else
  {
    state2 = state4;
  }

  do
  {
    state = 0xffffffff;
    if (GT_LOAD_P(u32, frame.f_4c) != 0)
    {
      if (state5 == 0xffffffff)
      {
        if (R8U_A(GT_LOAD_P(u32, frame.f_4c)[2]) < R8U_A(GT_LOAD_P(u32, frame.f_4c)[3]))
        {
          state5 = (u32) *((u8 *) R8U_P(GT_LOAD_P(u32, frame.f_4c)[2]));
        }
        else
        {
          state5 = GT_LOAD_FN(R8U_Fp, ((struct R8U_Vt *) R8U_P(*GT_LOAD_P(u32, frame.f_4c)))->f_24)(GT_LOAD_P(u32, frame.f_4c));
        }
        if (state5 == 0xffffffff)
        {
          GT_STORE_P(frame.f_4c , 0);
          state = 0xffffffff;
        }
        else
        {
          state = state5;
        }
      }
      else
      {
        state = state5;
      }
    }
    if (state2 == 0xffffffff)
    {
      if (state == 0xffffffff)
        goto label_3;
    }
    else
      if (state != 0xffffffff)
      goto label_3;
    if (value7 <= frame.f_44)
      goto label_3;
    state2 = 0xffffffff;
    if ((entry2 != 0) && ((state2 = (u32) ((s8) state4), state4 == 0xffffffff)))
    {
      if (R8U_A((void *) GT_LOAD_P(GenObj_t31_GenObjNest_00458160_1, entry2->f_8)) < R8U_A((void *) GT_LOAD_P(void, entry2->f_c_ptr)))
      {
        state4 = (u32) GT_LOAD_P(GenObj_t31_GenObjNest_00458160_1, entry2->f_8)->f_0;
      }
      else
      {
        state4 = GT_LOAD_FN(GenVfn_00458160_1, GT_LOAD_P(GenVt_00458160_ptr2, entry2->f_0)->f_24)(entry2);
      }
      state2 = (u32) ((s8) state4);
      if (state4 == 0xffffffff)
      {
        entry2 = 0;
        state2 = 0xffffffff;
      }
    }
    state3 = (s32) (*((s8 *) R8U_P(R8U_P((((s32) R8U_A(entry)) + (state2 & 0xff)) + 0x11d))));
    if (state3 == 0)
    {
      state3 = GT_LOAD_FN(GenVfn_00458160_3, GT_LOAD_P(GenVt_00458160_ptr, entry->f_0)->f_20)(entry, state2, 0x2a);
      if (state3 != 0x2a)
      {
        *((s8 *) R8U_P(R8U_P((((s32) R8U_A(entry)) + (state2 & 0xff)) + 0x11d))) = (s8) state3;
        goto label_4;
      }
      word = '*';
    }
    else
    {
      label_4:
      word = (s8) state3;

    }
    if (9 < ((((s32) word) - 0x30U) & 0xff))
    {
      label_3:
      if (value7 == frame.f_44)
      {
        *object4 = frame.f_48;
        return (((u64) state4) << 32) | ((u32) R8U_A(entry2));
      }

      *object9 = (*object9) | 4;
      return (((u64) state4) << 32) | ((u32) R8U_A(entry2));
    }
    frame.f_48 = ((frame.f_48 * 10) + ((s32) word)) + (-0x30);
    if ((value6 < (offset * frame.f_48)) || ((offset + (offset * frame.f_48)) < (value5 + 1)))
      goto label_3;
    offset = offset / 10;
    if (entry2 != 0)
    {
      if (((u32) R8U_A(GT_LOAD_P(GenObj_t31_GenObjNest_00458160_1, entry2->f_8))) < ((u32) entry2->f_c))
      {
        GT_STORE_P(entry2->f_8 , R8U_P(R8U_A((void *) GT_LOAD_P(GenObj_t31_GenObjNest_00458160_1, entry2->f_8)) + 1));
        state4 = 0xffffffff;
      }
      else
      {
        state4 = 0xffffffff;
        GT_LOAD_FN(GenVfn_00458160_2, GT_LOAD_P(GenVt_00458160_ptr2, entry2->f_0)->f_28)(entry2);
      }
    }
    frame.f_44 = frame.f_44 + 1;
    if (entry2 != 0)
      goto label_2;
    label_1:
    state2 = 0xffffffff;

  }
  while (1);
}
