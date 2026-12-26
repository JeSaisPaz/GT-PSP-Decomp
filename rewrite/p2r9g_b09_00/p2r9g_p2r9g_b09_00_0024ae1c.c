/* GT PSP EBOOT 0x0024ae1c - leaf helper */
#include "p2r9g_b09_00.h"
u32 p2r9g_p2r9g_b09_00_0024ae1c(Arg0Object_9ef7da *value, Arg1Object_d6f628 *object2, u32 value3)
{
  Frame_0024ae1c frame;
  LocalView_p2r9g_b09_00_0024ae1c_tmp *object_ptr;
  LocalView_p2r9g_b09_00_0024ae1c_ptr *item_ptr;
  u16 state;
  u32 word;
  LocalView_p2r9g_b09_00_0024ae1c_fval *node_ptr;
  u32 result;
  float value_f;
  float scale_f;
  float ratio_f;
  float factor_f;
  float weight_f;
  value3 = value3 & 0xff; /* the original masks the incoming byte (andi a2,0xff) */
  state = object2->u16_0;
  factor_f = value->f32_64;
  if (state == 10)
  {
    if (value->f32_28 == 0.0f)
    {
      FUN_00248f24(GenMulF(GenMulF(GenAddF(value->f32_68, 14.0f), value->f32_24), 0.5f), value);
      return 0;
    }
    goto label_1;
  }
  if (state == 0x20)
  {
    if ((((value->u32_58 & 0x300) == 0x200) && (value->u16_90 != 0)) && ((value->u16_90 != 10) && (value->f32_28 == 0.0f)))
    {
      return 0;
    }
    scale_f = GenAddF(factor_f, 5.6f);
    if ((value->u32_58 & 0x400) == 0)
    {
      scale_f = GenAddF(factor_f, 14.0f);
    }
    object_ptr = (void *) FUN_00248edc(GenMulF(scale_f, value->f32_20), value);
  }
  else
  {
    if (state != 0x3000)
    {
      if ((state == 0xb6) || (state == 0xa0))
      {
        scale_f = GenAddF(factor_f, 14.0f);
        if ((value->u32_58 & 0x400) != 0)
        {
          scale_f = GenAddF(factor_f, 5.6f);
        }
        object_ptr = (void *) FUN_00248edc(GenMulF(scale_f, value->f32_20), value);
        if (object_ptr == 0)
        {
          FUN_0024a6f4(value, 1, value3);
          return 0;
        }
        return 0;
      }
      if ((value->u32_58 & 0x300) == 0x200)
      {
        if (value->u16_90 == 0)
        {
          state = object2->u16_4;
        }
        else
        {
          object_ptr = (void *) FUN_00418cd0(gen_arru8_004db4a8, gen_arrs32_004db4f0, &value->u16_90);
          if ((object_ptr == 0) && (value->s16_94 != 0))
          {
            object_ptr = (void *) FUN_a77f_00418cd0(gen_arru8_004db4a8, gen_arrs32_004db4f0, object2);
            if ((object_ptr != 0) || ((state = object2->u16_4, state == 0)))
            {
              label_2:
              FUN_ac41_0024a6f4(value, 0, value3);

              state = object2->u16_4;
            }
          }
          else
          {
            object_ptr = (void *) FUN_a77f_00418cd0(gen_arru8_004db4a8, gen_arrs32_004db4f0, object2);
            if ((object_ptr == 0) && (object2->u16_4 != 0))
            {
              value->u32_a0 = 0;
              state = object2->u16_4;
            }
            else
            {
              object_ptr = (void *) FUN_00418cd0(gen_arru8_004db4f0, gen_arrs32_004db56c, &value->u16_90);
              if (object_ptr != 0)
                goto label_2;
              state = object2->u16_4;
            }
          }
        }
      }
      else
      {
        state = object2->u16_4;
      }
      if (state == 2)
      {
        if (value->s32_a4 == 0)
        {
          result = value->u32_78;
          goto label_3;
        }
        weight_f = 13.6f;
        object_ptr = (void *) FUN_edc6_00249c8c(value->s32_a4, object2->u16_0);
        ratio_f = 0.7f;
        value_f = GenMulF(gt_fpu_cvt_s_w((s32) object_ptr->s16_6), 0.7f);
        scale_f = value_f;
      }
      else
      {
        result = value->u32_78;
        label_3:
        FUN_4096_0024c634(result, object2, frame.slot_40, frame.slot_3c);

        item_ptr = (void *) FUN_0024c288(result, object2);
        scale_f = GenDivF(14.0f, gt_fpu_cvt_s_w(frame.slot_3c[0]));
        ratio_f = GenMulF(scale_f, gt_fpu_cvt_s_w((s32) item_ptr->s8_0));
        weight_f = GenMulF(scale_f, gt_fpu_cvt_s_w((s32) item_ptr->s8_1));
        value_f = GenMulF(scale_f, gt_fpu_cvt_s_w((s32) item_ptr->s8_2));
        scale_f = GenMulF(scale_f, GenMulF(gt_fpu_cvt_s_w((s32) item_ptr->s16_4), 0.015625f));
      }
      word = value->u32_58;
      if (((word & 0x400) == 0) && (9 < (u32) (object2->u16_0 - 0x30)))
      {
        label_4:
        ratio_f = GenMulF(GenSubF(14.0f, value_f), 0.5f);

        scale_f = GenAddF(factor_f, 14.0f);
      }
      else
      {
        scale_f = GenAddF(scale_f, factor_f);
        if ((word & 0x800) == 0)
        {
          if (9 < (u32) (object2->u16_0 - 0x30))
          {
            factor_f = value->f32_20;
            goto label_5;
          }
          goto label_4;
        }
      }
      factor_f = value->f32_20;
      label_5:
      if (GenSubF(GenSubF(value->f32_50, value->f32_48), GenMulF(factor_f, 14.0f)) <= GenAddF(GenMulF(scale_f, factor_f), value->f32_28))
      {
        if ((word & 0x300) == 0x200)
        {
          object_ptr = (void *) FUN_a77f_00418cd0(gen_arru8_004db4a8, gen_arrs32_004db4f0, object2);
          if (object_ptr == 0)
          {
            frame.slot_3c[0] = value->s32_70;
            object_ptr = (void *) FUN_00418d74(gen_arru8_004db4f0, gen_arrs32_004db56c, frame.slot_3c);
            if (object_ptr == 0)
            {
              object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b09_00_0024ae1c_tmp, value->ptr_9c);
            }
            else
            {
              FUN_0024a6f4(value, 1, value3);
              object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b09_00_0024ae1c_tmp, value->ptr_9c);
            }
          }
          else
          {
            FUN_0024ae08(value, value3);
            object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b09_00_0024ae1c_tmp, value->ptr_9c);
          }
        }
        else
        {
          object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b09_00_0024ae1c_tmp, value->ptr_9c);
        }
      }
      else
      {
        object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b09_00_0024ae1c_tmp, value->ptr_9c);
      }

      if (((s32) (((u32) ((__UINTPTR_TYPE__) object_ptr)))) < 0x100)
      {
        value_f = value->f32_20;
      }
      else
      {
        FUN_0024a6f4(value, 0, value3);
        object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b09_00_0024ae1c_tmp, value->ptr_9c);
        value_f = value->f32_20;
      }
      node_ptr = (void *) (((u8 *) GT_LOAD_P(LocalView_p2r9g_b09_00_0024ae1c_fval, value->ptr_98)) + (((s32) ((__INTPTR_TYPE__) object_ptr)) * 0x10));
      GT_STORE_P(value->ptr_9c , (void *) (((void *) object_ptr) + 1));
      node_ptr->f32_0 = GenAddF(value->f32_28, GenMulF(ratio_f, value_f));
      node_ptr->f32_4 = GenSubF(value->f32_2c, GenMulF(weight_f, value->f32_24));
      /* lwl/lwr: the whole word at object2+0 (both halfwords) */
      node_ptr->f32_8 = GenBitsF32(((u32) object2->u16_0) | (((u32) object2->u16_2) << 16));
      node_ptr->u16_c = object2->u16_4;
      object_ptr = (void *) FUN_00248edc(GenMulF(scale_f, factor_f), value);
      if (object_ptr != 0)
      {
        return 0;
      }
      FUN_0024a6f4(value, 1, value3);
      if ((value->u32_58 & 0x300) == 0x200)
      {
        return 0;
      }
      return 1;
    }
    if (((((value->u32_58 & 0x300) == 0x200) && (value->u16_90 != 0)) && (value->u16_90 != 10)) && (value->f32_28 == 0.0f))
    {
      return 0;
    }
    object_ptr = (void *) FUN_00248edc(GenMulF(GenAddF(factor_f, 14.0f), value->f32_20), value);
  }
  if (object_ptr != 0)
  {
    FUN_0024a6f4(value, 0, value3);
    return 0;
  }
  label_1:
  FUN_f21e_0024ae08(value, value3);

  return 0;
}
