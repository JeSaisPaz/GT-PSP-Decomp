/* GT PSP EBOOT 0x00449a5c - leaf helper */
#include "r8u_t31.h"
#include "../include/gt_fpu.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

u32 r8u_t31_00449a5c(GenObj_t31_arg0_6b0f04 *object, s32 value2)
{
  void *handle;
  u8 *handle2;
  u16 *handle3;
  GenObj_t31_00449a5c_ptr3 *entry;
  u32 word;
  s32 state;
  u64 *handle4;
  u64 result;
  state = object->f_0;
  handle = gen_callee_00399db0();
  if ((state == R8U_A(handle)) && (((void *) GT_LOAD_P(GenObj_t31_00449a5c_ptr3, object->f_4)) != 0))
  {
    word = 1;
    GT_LOAD_P(GenObj_t31_00449a5c_ptr3, object->f_4)->f_0 = (s32) gt_fpu_bits((float) value2);
  }
  else
  {
    state = object->f_0;
    handle = gen_callee_0044918c();
    if ((state == R8U_A(handle)) && ((handle4 = (void *) GT_LOAD_P(GenObj_t31_00449a5c_ptr3, object->f_4), handle4 != 0)))
    {
      result = gen_callee_0036dce0(value2);
      word = 1;
      *handle4 = result;
    }
    else
    {
      state = object->f_0;
      handle = gen_callee_003c073c();
      if (((state == R8U_A(handle)) && ((handle2 = (void *) GT_LOAD_P(GenObj_t31_00449a5c_ptr3, object->f_4), handle2 != 0))) || ((state = object->f_0, handle = gen_callee_003c08b4(), (state == R8U_A(handle)) && ((handle2 = (void *) GT_LOAD_P(GenObj_t31_00449a5c_ptr3, object->f_4), handle2 != 0)))))
      {
        word = 1;
        *handle2 = (s8) value2;
      }
      else
      {
        state = object->f_0;
        handle = gen_callee_003c05c4();
        if (((state == R8U_A(handle)) && ((handle3 = (void *) GT_LOAD_P(GenObj_t31_00449a5c_ptr3, object->f_4), handle3 != 0))) || ((state = object->f_0, handle = gen_callee_003c044c(), (state == R8U_A(handle)) && ((handle3 = (void *) GT_LOAD_P(GenObj_t31_00449a5c_ptr3, object->f_4), handle3 != 0)))))
        {
          word = 1;
          *handle3 = (s16) value2;
        }
        else
        {
          state = object->f_0;
          handle = gen_callee_003c02d4();
          if (((state == R8U_A(handle)) && ((entry = GT_LOAD_P(GenObj_t31_00449a5c_ptr3, object->f_4), entry != 0))) || ((state = object->f_0, handle = gen_callee_0039a8d4(), (state == R8U_A(handle)) && ((entry = GT_LOAD_P(GenObj_t31_00449a5c_ptr3, object->f_4), entry != 0)))))
          {
            word = 1;
            entry->f_0 = value2;
          }
          else
          {
            state = object->f_0;
            handle = gen_callee_003c015c();
            if (((state == R8U_A(handle)) && ((entry = GT_LOAD_P(GenObj_t31_00449a5c_ptr3, object->f_4), entry != 0))) || ((state = object->f_0, handle = gen_callee_003bffe4(), (state == R8U_A(handle)) && ((entry = GT_LOAD_P(GenObj_t31_00449a5c_ptr3, object->f_4), entry != 0)))))
            {
              word = 1;
              entry->f_0 = value2;
              entry->f_4 = value2 >> 0x1f;
            }
            else
            {
              state = object->f_0;
              handle = gen_callee_00398ebc();
              if (state == R8U_A(handle))
              {
                if (GT_LOAD_P(GenObj_t31_00449a5c_ptr3, object->f_4) != 0)
                {
                  *(u8 *) GT_LOAD_P(GenObj_t31_00449a5c_ptr3, object->f_4) = value2 != 0;
                  return 1;
                }
              }
              state = object->f_0;
              handle = gen_callee_003c0a2c();
              word = 0;
              if (state == R8U_A(handle))
              {
                if (GT_LOAD_P(GenObj_t31_00449a5c_ptr3, object->f_4) != 0)
                {
                  word = 1;
                  *(u8 *) GT_LOAD_P(GenObj_t31_00449a5c_ptr3, object->f_4) = value2 != 0;
                }
              }
            }
          }
        }
      }
    }
  }
  return word;
}
