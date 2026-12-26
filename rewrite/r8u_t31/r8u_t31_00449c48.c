/* GT PSP EBOOT 0x00449c48 - leaf helper */
#include "r8u_t31.h"
#include "../include/gt_fpu.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

u32 r8u_t31_00449c48(GenObj_t31_arg0_76319d *object, float *object2)
{
  u8 word;
  void *handle;
  u32 result;
  GenObj_t31_00449c48_ptr2 *entry;
  GenObj_t31_00449c48_ptr2 *entry2;
  s32 state;
  u32 result2;
  float fvalue;
  state = object->f_0;
  handle = gen_callee_00399db0();
  if ((state == ((u32) ((long unsigned int) handle))) && (((void *) GT_LOAD_P(GenObj_t31_00449c48_ptr2, object->f_4)) != 0))
  {
    *object2 = gt_fpu_from_bits(GT_LOAD_P(GenObj_t31_00449c48_ptr2, object->f_4)->f_0);
    return 1;
  }
  state = object->f_0;
  handle = gen_callee_0044918c();
  if ((state == ((u32) ((long unsigned int) handle))) && ((entry2 = GT_LOAD_P(GenObj_t31_00449c48_ptr2, object->f_4), entry2 != 0)))
  {
    fvalue = (float) gen_callee2_0036dec8(entry2->f_0, entry2->f_4);
    *object2 = fvalue;
    return 1;
  }
  state = object->f_0;
  handle = gen_callee_003c073c();
  if ((state == ((u32) ((long unsigned int) handle))) && (((void *) GT_LOAD_P(GenObj_t31_00449c48_ptr2, object->f_4)) != 0))
  {
    *object2 = gt_fpu_cvt_s_w((s32) (*((s8 *) GT_LOAD_P(GenObj_t31_00449c48_ptr2, object->f_4))));
    return 1;
  }
  state = object->f_0;
  handle = gen_callee_003c08b4();
  if ((state == ((u32) ((long unsigned int) handle))) && (((void *) GT_LOAD_P(GenObj_t31_00449c48_ptr2, object->f_4)) != 0))
  {
    word = *((u8 *) GT_LOAD_P(GenObj_t31_00449c48_ptr2, object->f_4));
    label_1:
    *object2 = (float) word;

  }
  else
  {
    state = object->f_0;
    handle = gen_callee_003c05c4();
    if ((state == ((u32) ((long unsigned int) handle))) && (((void *) GT_LOAD_P(GenObj_t31_00449c48_ptr2, object->f_4)) != 0))
    {
      *object2 = gt_fpu_cvt_s_w((s32) (*((s16 *) GT_LOAD_P(GenObj_t31_00449c48_ptr2, object->f_4))));
      return 1;
    }
    state = object->f_0;
    handle = gen_callee_003c044c();
    if ((state == ((u32) ((long unsigned int) handle))) && (((void *) GT_LOAD_P(GenObj_t31_00449c48_ptr2, object->f_4)) != 0))
    {
      *object2 = (float) (*((u16 *) GT_LOAD_P(GenObj_t31_00449c48_ptr2, object->f_4)));
      return 1;
    }
    state = object->f_0;
    handle = gen_callee_003c02d4();
    if ((state == ((u32) ((long unsigned int) handle))) && (((void *) GT_LOAD_P(GenObj_t31_00449c48_ptr2, object->f_4)) != 0))
    {
      *object2 = gt_fpu_cvt_s_w(*((s32 *) GT_LOAD_P(GenObj_t31_00449c48_ptr2, object->f_4)));
      return 1;
    }
    state = object->f_0;
    handle = gen_callee_0039a8d4();
    if ((state == ((u32) ((long unsigned int) handle))) && (((void *) GT_LOAD_P(GenObj_t31_00449c48_ptr2, object->f_4)) != 0))
    {
      result = *((u32 *) GT_LOAD_P(GenObj_t31_00449c48_ptr2, object->f_4));
      fvalue = gt_fpu_cvt_s_w((s32) result);
      if (((s32) result) < 0)
      {
        fvalue = (float) result;
      }
    }
    else
    {
      state = object->f_0;
      handle = gen_callee_003c015c();
      if ((state == ((u32) ((long unsigned int) handle))) && ((entry2 = GT_LOAD_P(GenObj_t31_00449c48_ptr2, object->f_4), entry2 != 0)))
      {
        fvalue = (float) gen_callee_0036af68(entry2->f_0, entry2->f_4);
      }
      else
      {
        state = object->f_0;
        handle = gen_callee_003bffe4();
        if ((state != ((u32) ((long unsigned int) handle))) || ((entry = GT_LOAD_P(GenObj_t31_00449c48_ptr2, object->f_4), entry == 0)))
        {
          state = object->f_0;
          handle = gen_callee_00398ebc();
          if ((state != ((u32) ((long unsigned int) handle))) || (((void *) GT_LOAD_P(GenObj_t31_00449c48_ptr2, object->f_4)) == 0))
          {
            state = object->f_0;
            handle = gen_callee_003c0a2c();
            if (state != ((u32) ((long unsigned int) handle)))
            {
              return 0;
            }
            if (((void *) GT_LOAD_P(GenObj_t31_00449c48_ptr2, object->f_4)) == 0)
            {
              return 0;
            }
            *object2 = gt_fpu_cvt_s_w((s32) (*((s8 *) GT_LOAD_P(GenObj_t31_00449c48_ptr2, object->f_4))));
            return 1;
          }
          word = *((u8 *) GT_LOAD_P(GenObj_t31_00449c48_ptr2, object->f_4));
          goto label_1;
        }
        result = entry->f_0;
        result2 = entry->f_4;
        handle = gen_callee_0036ae4c(result, result2, 0, 0);
        if (((u32) ((long unsigned int) handle)) < 1)
        {
          fvalue = (float) gen_callee2_0036af68(((result & 1) | (result2 << 0x1f)) | (result >> 1), result2 >> 1);
          fvalue = gt_fpu_add(fvalue, fvalue);
        }
        else
        {
          fvalue = (float) gen_callee2_0036af68(result, result2);
        }
      }
    }
    *object2 = fvalue;
  }
  return 1;
}

