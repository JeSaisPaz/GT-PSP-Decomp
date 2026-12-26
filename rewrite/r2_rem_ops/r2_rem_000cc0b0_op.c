/* GT PSP EBOOT 0x000cc0b0 - leaf helper */
#include "r2_rem_ops.h"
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
#pragma GCC diagnostic ignored "-Wstrict-aliasing"

void r2_rem_000cc0b0_op(GenObj_rem_arg0_9ffe30 *object, s8 *object2)
{
  GenFrame_000cc0b0 frame;
  u8 word;
  u8 result;
  void *handle;
  s32 state;
  s32 state2;
  u32 result2;
  u8 state3;
  s32 offset;
  float fvalue;
  float fvalue2;
  s32 state4;
  s32 b8_val;
  void *handle2;
  if (object->f_98 != 2)
  {
    return;
  }
  handle2 = gen_callee_2329ab_000d8d28(GT_LOAD_P(GenObj_rem_GenObjNest_000cc0b0_1, object->f_0), object->f_10);
  if (handle2 == 0)
  {
    return;
  }
  state = gen_callee_17753e_000cbc48(object);
  if ((state == 1) && (object->f_95 == '\0'))
  {
    offset = object->f_12c;
    if (offset == 1)
    {
      object->f_12c = 2;
    }
    else
      if (offset == 2)
    {
      object->f_12c = 1;
    }
    else
      if (offset == 0)
    {
      object->f_12c = 1;
    }
  }
  gen_callee_65112a_000cbeb0(object, handle2);
  if (object->f_9c == 0)
  {
    if (state == 0)
    {
      fvalue2 = (float) object->f_e4;
      goto label_1;
    }
    gen_callee_94fd11_000cb0ec(object);
    object->f_b0 = 0;
    object->f_9c = object->f_9c + 1;
  }
  else
    if (object->f_9c != 1)
  {
    fvalue2 = (float) object->f_e4;
    goto label_1;
  }
  state2 = gen_callee_c24c51_000cb108(object);
  offset = 0;
  if (state2 == 0)
  {
    offset = 2;
  }
  state4 = gen_callee_d44949_000cb168(object, handle2);
  if (offset < state4)
  {
    offset = state4;
  }
  if (offset == 0)
  {
    fvalue2 = (float) gen_callee_889952_000cbb14(object, handle2);
    handle2 = gen_callee_85470e_000cb2cc(object, object->f_b8, gt_fpu_trunc_w(fvalue2));
    GT_STORE_P(object->f_b8_ptr2 , (void *) handle2);
  }
  else
  {
    fvalue2 = 0.0f;
    if (offset == 2)
    {
      gen_callee_0c88e1_000caa60(object, handle2);
      object->f_b8 = 0;
      object->f_b4 = 0;
      object->f_d4 = 0;
      object->f_d0 = 0;
    }
  }
  gen_callee_f56e3b_000cb2e0(fvalue2, object);
  state3 = object->f_95;
  if (state3 == '\0')
  {
    b8_val = object->f_b8;
    label_2:
    offset = object->f_130;

    label_3:
    object->f_130 = offset + (-1);

  }
  else
  {
    if (object->f_12c == 1)
    {
      b8_val = object->f_b8;
      goto label_2;
    }
    b8_val = object->f_b8;
    if (fvalue2 <= 0.0f)
      goto label_2;
    offset = object->f_130;
    if ((b8_val < 1) || ((-1) < offset))
      goto label_3;
    object->f_12c = 1;
  }
  if ((0 < b8_val) && (fvalue2 == 0.0f))
  {
    gen_callee_1756e2_000cb9c4(object);
    gen_callee_b24bcb_000caa60(object);
    state3 = object->f_95;
  }
  handle = (void *) GT_LOAD_P(void, object->f_12c_ptr);
  if (state3 == '\0')
  {
    object->f_134 = 0;
    label_4:
    word = 0;

  }
  else
  {
    if (handle != ((void *) 1))
    {
      object->f_134 = 0;
      goto label_4;
    }
    if ((object->f_b8 < 1) && (fvalue2 == 0.0f))
    {
      offset = object->f_134;
    }
    else
    {
      if (state != 1)
      {
        object->f_134 = 0;
        goto label_4;
      }
      offset = object->f_134;
    }
    object->f_134 = offset + 1;
    if ((0x78 < (offset + 1)) || ((word = 0, state == 1)))
    {
      handle2 = (void *) 2;
      word = 1;
      object->f_130 = 0x3c;
      object->f_12c = 2;
      object->f_134 = 0;
    }
  }
  if (handle2 == ((void *) 2))
  {
    if ((state == 1) || word)
    {
      result2 = gen_callee_1fde83_000cba28(object);
      handle2 = gen_callee_85470e_000cb2cc(object, object->f_a8, result2);
      GT_STORE_P(object->f_a8_ptr2 , (void *) handle2);
      gen_callee_c2e93c_000cb6d8(object);
      handle2 = gen_callee_7afba1_000cba28(object);
      GT_STORE_P(object->f_b0_ptr2 , (void *) handle2);
      handle2 = gt_ptr_from_u32(gt_fpu_bits(gen_callee_0e8f93_000caf98(object)));
      GT_STORE_P(object->f_dc_ptr1 , handle2);
      gen_callee_b24bcb_000caa60(object);
      if (object->f_95 == '\0')
      {
        object->f_9c = 0;
      }
      else
      {
        gen_callee_94fd11_000cb0ec(object);
      }
      fvalue2 = (float) object->f_e4;
    }
    else
    {
      fvalue2 = (float) object->f_e4;
    }
  }
  else
  {
    fvalue2 = (float) object->f_e4;
  }
  label_1:
  fvalue = (float) gen_callee_e2669b_000caf98(object);

  object->f_e4 = GenAddF(fvalue2, GenMulF(GenSubF(fvalue, fvalue2), 0.1f));
  if (state == 1)
  {
    gen_callee_54c4bd_000cb328(object);
  }
  handle2 = gen_callee_bb046c_000cbcd4(object);
  if (handle2 != 0)
  {
    frame.f_40[0] = (u16) object->f_10;
    if (((u8) object->f_94) == '\0')
    {
      GT_LOAD_FN(GenVfn_000cc0b0_1, GT_LOAD_P(GenVt_000cc0b0_obj1, ((GenObj_rem_000cc0b0_obj1 *) ((void *) GT_LOAD_P(void, object->f_8)))->f_0)->f_a8)((void *) GT_LOAD_P(void, object->f_8), object->f_4, frame.f_40, 1, 0, 1);
    }
    if ((*object2) == '\0')
    {
      state3 = object->f_95;
    }
    else
    {
      handle2 = gen_callee_5101b4_000caf68(object);
      if (((s32) (__INTPTR_TYPE__) (handle2)) < ((s32) (__INTPTR_TYPE__) (((void *) GT_LOAD_P(void, object->f_a0_ptr1)))))
      {
        state3 = object->f_95;
      }
      else
      {
        GT_STORE_P(object->f_a0_ptr2 , (void *) handle2);
        handle2 = gen_callee_2a5a73_000944c4(GT_LOAD_P(GenObj_rem_GenObjNest_000cc0b0_1, object->f_0)->f_14c, object->f_10, 0);
        result = gen_callee_1e861d_00093014(((void *)(((u8 *)(handle2)) + (0x20))));
        state3 = object->f_95;
        object->f_a4 = result;
        object->f_a5 = state3;
      }
    }
    if (((u8) object->f_94) != '\0')
    {
      handle = (void *) GT_LOAD_P(void, object->f_a8_ptr1);
      object->f_a8 = 0;
      GT_STORE_P(object->f_ac_ptr2 , (void *) handle);
    }
    if (state3 != '\0')
    {
      object->f_12c = 3;
      object->f_130 = 0x78;
      object->f_134 = 0;
      gen_callee_754be4_000cb7dc(object);
      object->f_9c = 1;
      object->f_e4 = GenBitsF32((u32) 0);
      gen_callee_94fd11_000cb0ec(object);
      object->f_b0 = object->f_ac;
    }
  }
  return;
}
