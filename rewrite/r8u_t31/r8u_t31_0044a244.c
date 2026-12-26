/* GT PSP EBOOT 0x0044a244 - leaf helper */
#include "r8u_t31.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

u32 r8u_t31_0044a244(GenObj_t31_arg0_f5df67 *object, u32 *object2)
{
  u8 word;
  void *handle;
  u32 result;
  GenObj_t31_0044a244_ptr *entry;
  s32 state;
  state = object->f_0;
  handle = gen_callee_00399db0();
  if ((state == R8U_A(handle)) && (((void *) GT_LOAD_P(GenObj_t31_0044a244_ptr, object->f_4)) != 0))
  {
    *object2 = gt_fpu_trunc_w(gt_fpu_from_bits(GT_LOAD_P(GenObj_t31_0044a244_ptr, object->f_4)->f_0));
    return 1;
  }
  state = object->f_0;
  handle = gen_callee_0044918c();
  if ((state == R8U_A(handle)) && ((entry = GT_LOAD_P(GenObj_t31_0044a244_ptr, object->f_4), entry != 0)))
  {
    result = gen_callee_0036ddc8(entry->f_0, entry->f_4);
    *object2 = result;
    return 1;
  }
  state = object->f_0;
  handle = gen_callee_003c073c();
  if ((state == R8U_A(handle)) && (((void *) GT_LOAD_P(GenObj_t31_0044a244_ptr, object->f_4)) != 0))
  {
    *object2 = (s32) (*(s8 *) GT_LOAD_P(GenObj_t31_0044a244_ptr, object->f_4));
    return 1;
  }
  state = object->f_0;
  handle = gen_callee_003c08b4();
  if ((state == R8U_A(handle)) && (((void *) GT_LOAD_P(GenObj_t31_0044a244_ptr, object->f_4)) != 0))
  {
    word = *(u8 *) GT_LOAD_P(GenObj_t31_0044a244_ptr, object->f_4);
    label_1:
    *object2 = (u32) word;

  }
  else
  {
    state = object->f_0;
    handle = gen_callee_003c05c4();
    if ((state == R8U_A(handle)) && (((void *) GT_LOAD_P(GenObj_t31_0044a244_ptr, object->f_4)) != 0))
    {
      *object2 = (s32) *(s16 *) GT_LOAD_P(GenObj_t31_0044a244_ptr, object->f_4);
      return 1;
    }
    state = object->f_0;
    handle = gen_callee_003c044c();
    if ((state == R8U_A(handle)) && (((void *) GT_LOAD_P(GenObj_t31_0044a244_ptr, object->f_4)) != 0))
    {
      *object2 = (u32) *(u16 *) GT_LOAD_P(GenObj_t31_0044a244_ptr, object->f_4);
      return 1;
    }
    state = object->f_0;
    handle = gen_callee_003c02d4();
    if ((state == R8U_A(handle)) && (((void *) GT_LOAD_P(GenObj_t31_0044a244_ptr, object->f_4)) != 0))
    {
      result = *(u32 *) GT_LOAD_P(GenObj_t31_0044a244_ptr, object->f_4);
    }
    else
    {
      state = object->f_0;
      handle = gen_callee_0039a8d4();
      if ((state == R8U_A(handle)) && (((void *) GT_LOAD_P(GenObj_t31_0044a244_ptr, object->f_4)) != 0))
      {
        result = *(u32 *) GT_LOAD_P(GenObj_t31_0044a244_ptr, object->f_4);
      }
      else
      {
        state = object->f_0;
        handle = gen_callee_003c015c();
        if ((state == R8U_A(handle)) && (((void *) GT_LOAD_P(GenObj_t31_0044a244_ptr, object->f_4)) != 0))
        {
          result = *(u32 *) GT_LOAD_P(GenObj_t31_0044a244_ptr, object->f_4);
        }
        else
        {
          state = object->f_0;
          handle = gen_callee_003bffe4();
          if ((state != R8U_A(handle)) || (((void *) GT_LOAD_P(GenObj_t31_0044a244_ptr, object->f_4)) == 0))
          {
            state = object->f_0;
            handle = gen_callee_00398ebc();
            if ((state != R8U_A(handle)) || (((void *) GT_LOAD_P(GenObj_t31_0044a244_ptr, object->f_4)) == 0))
            {
              state = object->f_0;
              handle = gen_callee_003c0a2c();
              if (state != R8U_A(handle))
              {
                return 0;
              }
              if (((void *) GT_LOAD_P(GenObj_t31_0044a244_ptr, object->f_4)) == 0)
              {
                return 0;
              }
              *object2 = (s32) (*(s8 *) GT_LOAD_P(GenObj_t31_0044a244_ptr, object->f_4));
              return 1;
            }
            word = *(u8 *) GT_LOAD_P(GenObj_t31_0044a244_ptr, object->f_4);
            goto label_1;
          }
          result = *(u32 *) GT_LOAD_P(GenObj_t31_0044a244_ptr, object->f_4);
        }
      }
    }
    *object2 = result;
  }
  return 1;
}
