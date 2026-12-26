/* GT PSP EBOOT 0x004494ec - leaf helper */
#include "r8u_t31.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

u32 r8u_t31_004494ec(float fvalue, GenObj_t31_arg1_860410 *object2)
{
  void *handle;
  u32 word;
  s32 state;
  u64 *handle2;
  u8 word2;
  u16 word3;
  u32 word4;
  u64 result;
  state = object2->f_0;
  handle = gen_callee_00399db0();
  if ((state == ((u32) ((long unsigned int) handle))) && (((void *) GT_LOAD_P(GenObj_t31_GenObjNest_004494ec_1, object2->f_4)) != 0))
  {
    GT_LOAD_P(GenObj_t31_GenObjNest_004494ec_1, object2->f_4)->f_0 = fvalue;
    return 1;
  }
  state = object2->f_0;
  handle = gen_callee_0044918c();
  if ((state == ((u32) ((long unsigned int) handle))) && ((handle2 = (void *) GT_LOAD_P(GenObj_t31_GenObjNest_004494ec_1, object2->f_4), handle2 != 0)))
  {
    result = gen_callee_0036cf28(fvalue);
    word = 1;
    *handle2 = result;
  }
  else
  {
    state = object2->f_0;
    handle = gen_callee_003c073c();
    if ((state == ((u32) ((long unsigned int) handle))) && (((void *) GT_LOAD_P(GenObj_t31_GenObjNest_004494ec_1, object2->f_4)) != 0))
    {
      *((u8 *) GT_LOAD_P(GenObj_t31_GenObjNest_004494ec_1, object2->f_4)) = (s8) gt_fpu_trunc_w(fvalue);
      return 1;
    }
    state = object2->f_0;
    handle = gen_callee_003c08b4();
    if (state == ((u32) ((long unsigned int) handle)))
    {
      word2 = (u8) gt_fpu_trunc_w(fvalue);
      if (((void *) GT_LOAD_P(GenObj_t31_GenObjNest_004494ec_1, object2->f_4)) != 0)
      {
        if (2.1474836e+09f <= fvalue)
        {
          word2 = (u8) gt_fpu_trunc_w(gt_fpu_sub(fvalue, 2.1474836e+09f));
        }
        *((u8 *) GT_LOAD_P(GenObj_t31_GenObjNest_004494ec_1, object2->f_4)) = word2;
        return 1;
      }
    }
    state = object2->f_0;
    handle = gen_callee_003c05c4();
    if ((state == ((u32) ((long unsigned int) handle))) && (((void *) GT_LOAD_P(GenObj_t31_GenObjNest_004494ec_1, object2->f_4)) != 0))
    {
      *((u16 *) GT_LOAD_P(GenObj_t31_GenObjNest_004494ec_1, object2->f_4)) = (s16) gt_fpu_trunc_w(fvalue);
      return 1;
    }
    state = object2->f_0;
    handle = gen_callee_003c044c();
    if (state == ((u32) ((long unsigned int) handle)))
    {
      word3 = (u16) gt_fpu_trunc_w(fvalue);
      if (((void *) GT_LOAD_P(GenObj_t31_GenObjNest_004494ec_1, object2->f_4)) != 0)
      {
        if (2.1474836e+09f <= fvalue)
        {
          word3 = (u16) gt_fpu_trunc_w(gt_fpu_sub(fvalue, 2.1474836e+09f));
        }
        *((u16 *) GT_LOAD_P(GenObj_t31_GenObjNest_004494ec_1, object2->f_4)) = word3;
        return 1;
      }
    }
    state = object2->f_0;
    handle = gen_callee_003c02d4();
    if (state == ((u32) ((long unsigned int) handle)))
    {
      if (((void *) GT_LOAD_P(GenObj_t31_GenObjNest_004494ec_1, object2->f_4)) != 0)
      {
        *((s32 *) GT_LOAD_P(GenObj_t31_GenObjNest_004494ec_1, object2->f_4)) = gt_fpu_trunc_w(fvalue);
        return 1;
      }
    }
    state = object2->f_0;
    handle = gen_callee_0039a8d4();
    if (state == ((u32) ((long unsigned int) handle)))
    {
      word4 = (u32) gt_fpu_trunc_w(fvalue);
      if (((void *) GT_LOAD_P(GenObj_t31_GenObjNest_004494ec_1, object2->f_4)) != 0)
      {
        if (2.1474836e+09f <= fvalue)
        {
          word4 = gt_fpu_trunc_w(gt_fpu_sub(fvalue, 2.1474836e+09f)) | 0x80000000;
        }
        *((u32 *) GT_LOAD_P(GenObj_t31_GenObjNest_004494ec_1, object2->f_4)) = word4;
        return 1;
      }
    }
    state = object2->f_0;
    handle = gen_callee_003c015c();
    if ((state == ((u32) ((long unsigned int) handle))) && ((handle2 = (void *) GT_LOAD_P(GenObj_t31_GenObjNest_004494ec_1, object2->f_4), handle2 != 0)))
    {
      result = gen_callee_0036b4d0(fvalue);
      word = 1;
      *handle2 = result;
    }
    else
    {
      state = object2->f_0;
      handle = gen_callee_003bffe4();
      if ((state == ((u32) ((long unsigned int) handle))) && ((handle2 = (void *) GT_LOAD_P(GenObj_t31_GenObjNest_004494ec_1, object2->f_4), handle2 != 0)))
      {
        result = gen_callee_0036b37c(fvalue);
        word = 1;
        *handle2 = result;
      }
      else
      {
        state = object2->f_0;
        handle = gen_callee_00398ebc();
        if ((state == ((u32) ((long unsigned int) handle))) && (GT_LOAD_P(GenObj_t31_GenObjNest_004494ec_1, object2->f_4) != 0))
        {
          word = 1;
          *((u8 *) GT_LOAD_P(GenObj_t31_GenObjNest_004494ec_1, object2->f_4)) = fvalue != 0.0f;
        }
        else
        {
          state = object2->f_0;
          handle = gen_callee_003c0a2c();
          word = 0;
          if ((state == ((u32) ((long unsigned int) handle))) && (GT_LOAD_P(GenObj_t31_GenObjNest_004494ec_1, object2->f_4) != 0))
          {
            word = 1;
            *((u8 *) GT_LOAD_P(GenObj_t31_GenObjNest_004494ec_1, object2->f_4)) = fvalue != 0.0f;
          }
        }
      }
    }
  }
  return word;
}

