/* GT PSP EBOOT 0x004492e4 - leaf helper */
#include "r8u_t31.h"
#include "../include/gt_fpu.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

u32 r8u_t31_004492e4(GenObj_t31_arg0_d06a77 *object, u8 value2)
{
  void *handle;
  u8 *handle2;
  u16 *handle3;
  GenObj_t31_004492e4_ptr3 *entry;
  s32 state;
  u32 word;
  u64 *handle4;
  u64 result;
  word = (u32) value2;
  state = object->f_0;
  handle = gen_callee_00399db0();
  if ((state == R8U_A(handle)) && (((void *) GT_LOAD_P(GenObj_t31_004492e4_ptr3, object->f_4)) != 0))
  {
    GT_LOAD_P(GenObj_t31_004492e4_ptr3, object->f_4)->f_0 = gt_fpu_bits((float) word);
    return 1;
  }
  state = object->f_0;
  handle = gen_callee_0044918c();
  if (state == R8U_A(handle))
  {
    handle4 = (void *) GT_LOAD_P(GenObj_t31_004492e4_ptr3, object->f_4);
    if (handle4 != 0)
    {
      result = gen_callee_0036dce0((s32) ((s8) value2));
      if (((s8) value2) < 0)
      {
        result = gen_callee_0036d328((s32) result, (s32) (((u64) result) >> 0x20), 0, 0x40700000);
      }
      *handle4 = result;
      return 1;
    }
  }
  state = object->f_0;
  handle = gen_callee_003c073c();
  if (((state != R8U_A(handle)) || ((handle2 = (void *) GT_LOAD_P(GenObj_t31_004492e4_ptr3, object->f_4), handle2 == 0))) && ((state = object->f_0, handle = gen_callee_003c08b4(), (state != R8U_A(handle)) || ((handle2 = (void *) GT_LOAD_P(GenObj_t31_004492e4_ptr3, object->f_4), handle2 == 0)))))
  {
    state = object->f_0;
    handle = gen_callee_003c05c4();
    if (((state == R8U_A(handle)) && ((handle3 = (void *) GT_LOAD_P(GenObj_t31_004492e4_ptr3, object->f_4), handle3 != 0))) || ((state = object->f_0, handle = gen_callee_003c044c(), (state == R8U_A(handle)) && ((handle3 = (void *) GT_LOAD_P(GenObj_t31_004492e4_ptr3, object->f_4), handle3 != 0)))))
    {
      *handle3 = (u16) value2;
      return 1;
    }
    state = object->f_0;
    handle = gen_callee_003c02d4();
    if (((state == R8U_A(handle)) && ((entry = GT_LOAD_P(GenObj_t31_004492e4_ptr3, object->f_4), entry != 0))) || ((state = object->f_0, handle = gen_callee_0039a8d4(), (state == R8U_A(handle)) && ((entry = GT_LOAD_P(GenObj_t31_004492e4_ptr3, object->f_4), entry != 0)))))
    {
      entry->f_0 = word;
      return 1;
    }
    state = object->f_0;
    handle = gen_callee_003c015c();
    if (((state == R8U_A(handle)) && ((entry = GT_LOAD_P(GenObj_t31_004492e4_ptr3, object->f_4), entry != 0))) || ((state = object->f_0, handle = gen_callee_003bffe4(), (state == R8U_A(handle)) && ((entry = GT_LOAD_P(GenObj_t31_004492e4_ptr3, object->f_4), entry != 0)))))
    {
      entry->f_0 = word;
      entry->f_4 = 0;
      return 1;
    }
    state = object->f_0;
    handle = gen_callee_00398ebc();
    if ((state != R8U_A(handle)) || ((handle2 = (void *) GT_LOAD_P(GenObj_t31_004492e4_ptr3, object->f_4), handle2 == 0)))
    {
      state = object->f_0;
      handle = gen_callee_003c0a2c();
      if (state != R8U_A(handle))
      {
        return 0;
      }
      if (((void *) GT_LOAD_P(GenObj_t31_004492e4_ptr3, object->f_4)) == 0)
      {
        return 0;
      }
      *(u8 *) GT_LOAD_P(GenObj_t31_004492e4_ptr3, object->f_4) = value2;
      return 1;
    }
  }
  *handle2 = value2;
  return 1;
}
