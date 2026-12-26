/* GT PSP EBOOT 0x0044a448 - leaf helper */
#include "r8u_t31.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

u32 r8u_t31_0044a448(GenObj_t31_arg0_ba0667 *object, u8 *object2)
{
  u8 word;
  void *handle;
  GenObj_t31_0044a448_ptr *entry;
  GenObj_t31_0044a448_ptr2 *entry2;
  s32 state;
  state = object->f_0;
  handle = gen_callee_00399db0();
  if ((state == R8U_A(handle)) && (((void *) GT_LOAD_P(GenObj_t31_0044a448_ptr, object->f_4)) != 0))
  {
    word = 1;
    if (gt_fpu_from_bits((u32) GT_LOAD_P(GenObj_t31_0044a448_ptr, object->f_4)->f_0) == 0.0f)
    {
      word = 0;
    }
    label_1:
    *object2 = word;

  }
  else
  {
    state = object->f_0;
    handle = gen_callee_0044918c();
    if ((state == R8U_A(handle)) && ((entry2 = (void *) GT_LOAD_P(GenObj_t31_0044a448_ptr, object->f_4), entry2 != 0)))
    {
      handle = gen_callee_0036da08(entry2->f_0, entry2->f_4, 0, 0);
      *object2 = handle != 0;
      return 1;
    }
    state = object->f_0;
    handle = gen_callee_003c073c();
    if ((state == R8U_A(handle)) && (((void *) GT_LOAD_P(GenObj_t31_0044a448_ptr, object->f_4)) != 0))
    {
      *object2 = (*(s8 *) GT_LOAD_P(GenObj_t31_0044a448_ptr, object->f_4)) != '\0';
      return 1;
    }
    state = object->f_0;
    handle = gen_callee_003c08b4();
    if ((state == R8U_A(handle)) && (((void *) GT_LOAD_P(GenObj_t31_0044a448_ptr, object->f_4)) != 0))
    {
      *object2 = (*(s8 *) GT_LOAD_P(GenObj_t31_0044a448_ptr, object->f_4)) != '\0';
      return 1;
    }
    state = object->f_0;
    handle = gen_callee_003c05c4();
    if ((state == R8U_A(handle)) && (((void *) GT_LOAD_P(GenObj_t31_0044a448_ptr, object->f_4)) != 0))
    {
      *object2 = *(s16 *) GT_LOAD_P(GenObj_t31_0044a448_ptr, object->f_4) != 0;
      return 1;
    }
    state = object->f_0;
    handle = gen_callee_003c044c();
    if ((state == R8U_A(handle)) && (((void *) GT_LOAD_P(GenObj_t31_0044a448_ptr, object->f_4)) != 0))
    {
      *object2 = *(s16 *) GT_LOAD_P(GenObj_t31_0044a448_ptr, object->f_4) != 0;
      return 1;
    }
    state = object->f_0;
    handle = gen_callee_003c02d4();
    if ((state == R8U_A(handle)) && (((void *) GT_LOAD_P(GenObj_t31_0044a448_ptr, object->f_4)) != 0))
    {
      handle = R8U_P(*(s32 *) GT_LOAD_P(GenObj_t31_0044a448_ptr, object->f_4));
    }
    else
    {
      state = object->f_0;
      handle = gen_callee_0039a8d4();
      if ((state != R8U_A(handle)) || (((void *) GT_LOAD_P(GenObj_t31_0044a448_ptr, object->f_4)) == 0))
      {
        state = object->f_0;
        handle = gen_callee_003c015c();
        if ((state == R8U_A(handle)) && ((entry = GT_LOAD_P(GenObj_t31_0044a448_ptr, object->f_4), entry != 0)))
        {
          handle = R8U_P(entry->f_4);
          label_2:
          *object2 = (entry->f_0 != 0) || (handle != 0);

          return 1;
        }
        state = object->f_0;
        handle = gen_callee_003bffe4();
        if ((state == R8U_A(handle)) && ((entry = GT_LOAD_P(GenObj_t31_0044a448_ptr, object->f_4), entry != 0)))
        {
          handle = R8U_P(entry->f_4);
          goto label_2;
        }
        state = object->f_0;
        handle = gen_callee_00398ebc();
        if ((state != R8U_A(handle)) || (((void *) GT_LOAD_P(GenObj_t31_0044a448_ptr, object->f_4)) == 0))
        {
          state = object->f_0;
          handle = gen_callee_003c0a2c();
          if (state != R8U_A(handle))
          {
            return 0;
          }
          if (((void *) GT_LOAD_P(GenObj_t31_0044a448_ptr, object->f_4)) == 0)
          {
            return 0;
          }
          *object2 = (*(s8 *) GT_LOAD_P(GenObj_t31_0044a448_ptr, object->f_4)) != '\0';
          return 1;
        }
        word = *(u8 *) GT_LOAD_P(GenObj_t31_0044a448_ptr, object->f_4);
        goto label_1;
      }
      handle = R8U_P(*(s32 *) GT_LOAD_P(GenObj_t31_0044a448_ptr, object->f_4));
    }
    *object2 = handle != 0;
  }
  return 1;
}
