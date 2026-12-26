/* GT PSP EBOOT 0x000122f4 - leaf helper */
#include "g3_missing.h"
void gen_g3_missing_000122f4(Arg0Object_78ef53 *value, u32 value2)
{
  Frame_000122f4 frame;
  u8 word;
  u8 data_word;
  s8 state;
  u32 result;
  LocalView_g3_missing_000122f4_ptr *object_ptr;
  LocalView_g3_missing_000122f4_tmp2 *item_ptr;
  LocalView_g3_missing_000122f4_tmp3 *node_ptr;
  void *aux_ptr;
  void *temp_ptr;
  void *call_ptr;
  void *data_ptr;
  LocalView_g3_missing_000122f4_tmp8 *record_ptr;
  LocalView_g3_missing_000122f4_ptr2 *owner_ptr;
  void *work_ptr;
  float value_f;
  u64 call_result;
  s32 status;
  void *cursor;
  if (value->u8_8 == '\0')
  {
    return;
  }
  if (value->s32_4 == 0)
  {
    return;
  }
  call_result = sceRtcGetAccumulativeTime_00476ff8();
  result = FUN_0036c2b4((s32) call_result, (s32) (((u64) call_result) >> 0x20), 0x411a, 0);
  value->u32_10 = result;
  object_ptr = (void *) FUN_0008f730(GT_LOAD_P(void, value->voidptr_4), 0);
  item_ptr = (void *) FUN_0008f788(GT_LOAD_P(void, value->voidptr_4));
  node_ptr = (void *) FUN_0008ec1c();
  if (node_ptr == 0)
  {
    if (value->u8_9 != '\0')
    {
      value->u8_9 = 0;
    }
  }
  else
  {
    FUN_00005b8c(0.0f, 0.0f, 480.0f, 272.0f, value->u32_160);
    value->u8_9 = 1;
  }
  word = 0;
  if ((((object_ptr->u16_0 & 2) != 0) && (object_ptr->s8_143 != '\0')) && ((word = 1, object_ptr->s8_147 != '\0')))
  {
    word = 0;
  }
  node_ptr = (LocalView_g3_missing_000122f4_tmp3 *) ((__INTPTR_TYPE__) (((u32) object_ptr->u16_0) << 0x11));
  cursor = (void *) FUN_0008ec1c();
  temp_ptr = (void *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) cursor)) ^ 1));
  if ((!word) || ((record_ptr = (LocalView_g3_missing_000122f4_tmp8 *) ((__INTPTR_TYPE__) 1), cursor != 0)))
  {
    record_ptr = 0;
  }
  GT_LOAD_P(LocalView_g3_missing_000122f4_tmp8, value->ptr_12c)->u32_e0 = (GT_LOAD_P(LocalView_g3_missing_000122f4_tmp8, value->ptr_12c)->u32_e0 & 0xffffbfff) | (((u32) ((__UINTPTR_TYPE__) record_ptr)) << 0xe);
  if ((((s8) object_ptr->u16_144) == '\0') || ((record_ptr = 0, (object_ptr->s8_147 == '\0') && ((record_ptr = (LocalView_g3_missing_000122f4_tmp8 *) ((__INTPTR_TYPE__) 1), cursor != 0)))))
  {
    record_ptr = 0;
  }
  GT_LOAD_P(LocalView_g3_missing_000122f4_tmp8, value->ptr_158)->u32_e0 = (GT_LOAD_P(LocalView_g3_missing_000122f4_tmp8, value->ptr_158)->u32_e0 & 0xffffbfff) | (((u32) ((__UINTPTR_TYPE__) record_ptr)) << 0xe);
  if ((object_ptr->s8_147 != '\0') || ((record_ptr = 0, (cursor == 0) && ((record_ptr = (LocalView_g3_missing_000122f4_tmp8 *) ((__INTPTR_TYPE__) 1), (-1) < ((s32) (__INTPTR_TYPE__) node_ptr))))))
  {
    record_ptr = 0;
  }
  GT_LOAD_P(LocalView_g3_missing_000122f4_tmp8, value->ptr_164)->u32_e0 = (GT_LOAD_P(LocalView_g3_missing_000122f4_tmp8, value->ptr_164)->u32_e0 & 0xffffbfff) | (((u32) ((__UINTPTR_TYPE__) record_ptr)) << 0xe);
  if ((object_ptr->s8_147 != '\0') || ((record_ptr = 0, (cursor == 0) && ((record_ptr = (LocalView_g3_missing_000122f4_tmp8 *) ((__INTPTR_TYPE__) 1), (-1) < ((s32) (__INTPTR_TYPE__) node_ptr))))))
  {
    record_ptr = 0;
  }
  GT_LOAD_P(LocalView_g3_missing_000122f4_tmp8, value->ptr_10c)->u32_e0 = (GT_LOAD_P(LocalView_g3_missing_000122f4_tmp8, value->ptr_10c)->u32_e0 & 0xffffbfff) | (((u32) ((__UINTPTR_TYPE__) record_ptr)) << 0xe);
  if (((s8) object_ptr->u16_146) == '\0')
  {
    if ((!word) || ((node_ptr = (LocalView_g3_missing_000122f4_tmp3 *) ((__INTPTR_TYPE__) 1), cursor != 0)))
    {
      node_ptr = 0;
    }
    *((u32 *) (((u8 *) GT_LOAD_P(void, value->voidptr_128)) + 0xe0)) = ((*((u32 *) (((u8 *) GT_LOAD_P(void, value->voidptr_128)) + 0xe0))) & 0xffffbfff) | (((u32) ((__UINTPTR_TYPE__) node_ptr)) << 0xe);
    if ((!word) || ((node_ptr = (LocalView_g3_missing_000122f4_tmp3 *) ((__INTPTR_TYPE__) 1), cursor != 0)))
    {
      node_ptr = 0;
    }
    *((u32 *) (((u8 *) GT_LOAD_P(void, value->voidptr_54)) + 0xe0)) = ((*((u32 *) (((u8 *) GT_LOAD_P(void, value->voidptr_54)) + 0xe0))) & 0xffffbfff) | (((u32) ((__UINTPTR_TYPE__) node_ptr)) << 0xe);
    if ((!word) || ((node_ptr = (LocalView_g3_missing_000122f4_tmp3 *) ((__INTPTR_TYPE__) 1), cursor != 0)))
    {
      node_ptr = 0;
    }
    *((u32 *) (((u8 *) GT_LOAD_P(void, value->voidptr_58)) + 0xe0)) = ((*((u32 *) (((u8 *) GT_LOAD_P(void, value->voidptr_58)) + 0xe0))) & 0xffffbfff) | (((u32) ((__UINTPTR_TYPE__) node_ptr)) << 0xe);
  }
  else
  {
    *((u32 *) (((u8 *) GT_LOAD_P(void, value->voidptr_128)) + 0xe0)) = (*((u32 *) (((u8 *) GT_LOAD_P(void, value->voidptr_128)) + 0xe0))) & 0xffffbfff;
    *((u32 *) (((u8 *) GT_LOAD_P(void, value->voidptr_54)) + 0xe0)) = (*((u32 *) (((u8 *) GT_LOAD_P(void, value->voidptr_54)) + 0xe0))) & 0xffffbfff;
    *((u32 *) (((u8 *) GT_LOAD_P(void, value->voidptr_58)) + 0xe0)) = (*((u32 *) (((u8 *) GT_LOAD_P(void, value->voidptr_58)) + 0xe0))) & 0xffffbfff;
  }
  node_ptr = (void *) GT_LOAD_P(LocalView_g3_missing_000122f4_tmp3, value->ptr_168);
  if (((s8) object_ptr->u16_124) == '\0')
  {
    state = item_ptr->s8_f;
    node_ptr->u32_e0 = node_ptr->u32_e0 & 0xffffbfff;
    if ((!word) || ((node_ptr = 0, (cursor == 0) && ((node_ptr = (LocalView_g3_missing_000122f4_tmp3 *) ((__INTPTR_TYPE__) 1), state != '\0')))))
    {
      node_ptr = 0;
    }
    *((u32 *) (GT_LOAD_P(void, value->voidptr_140) + 0xe0)) = ((*((u32 *) (GT_LOAD_P(void, value->voidptr_140) + 0xe0))) & 0xffffbfff) | (((u32) ((__UINTPTR_TYPE__) node_ptr)) << 0xe);
  }
  else
  {
    record_ptr = 0;
    if (word && ((record_ptr = (LocalView_g3_missing_000122f4_tmp8 *) ((__INTPTR_TYPE__) 1), cursor != 0)))
    {
      record_ptr = 0;
    }
    GT_STORE_P(node_ptr->voidptr_e0 , (void *) ((__INTPTR_TYPE__) ((node_ptr->u32_e0 & 0xffffbfff) | (((u32) ((__UINTPTR_TYPE__) record_ptr)) << 0xe))));
    *((u32 *) (GT_LOAD_P(void, value->voidptr_54) + 0xe0)) = (*((u32 *) (GT_LOAD_P(void, value->voidptr_54) + 0xe0))) & 0xffffbfff;
    *((u32 *) (GT_LOAD_P(void, value->voidptr_58) + 0xe0)) = (*((u32 *) (GT_LOAD_P(void, value->voidptr_58) + 0xe0))) & 0xffffbfff;
    *((u32 *) (GT_LOAD_P(void, value->voidptr_140) + 0xe0)) = (*((u32 *) (GT_LOAD_P(void, value->voidptr_140) + 0xe0))) & 0xffffbfff;
  }
  if (((s8) object_ptr->u16_146) == '\0')
  {
    node_ptr = (void *) GT_LOAD_P(LocalView_g3_missing_000122f4_tmp3, value->ptr_134);
    if (item_ptr->s8_26c8 < '\x01')
    {
      GT_STORE_P(node_ptr->voidptr_e0 , (void *) ((__INTPTR_TYPE__) ((node_ptr->u32_e0 & 0xffffbfff) | ((((u32) ((__UINTPTR_TYPE__) temp_ptr)) & 1) << 0xe))));
      node_ptr = (void *) GT_LOAD_P(LocalView_g3_missing_000122f4_tmp3, value->ptr_138);
      call_ptr = (void *) ((__INTPTR_TYPE__) (node_ptr->u32_e0 & 0xffffbfff));
    }
    else
    {
      node_ptr->u32_e0 = node_ptr->u32_e0 & 0xffffbfff;
      node_ptr = (void *) GT_LOAD_P(LocalView_g3_missing_000122f4_tmp3, value->ptr_138);
      call_ptr = (void *) ((__INTPTR_TYPE__) ((node_ptr->u32_e0 & 0xffffbfff) | ((((u32) ((__UINTPTR_TYPE__) temp_ptr)) & 1) << 0xe)));
    }
    GT_STORE_P(node_ptr->ptr_e0 , (void *) call_ptr);
    *((u32 *) (GT_LOAD_P(void, value->voidptr_13c) + 0xe0)) = (*((u32 *) (GT_LOAD_P(void, value->voidptr_13c) + 0xe0))) & 0xffffbfff;
    *((u32 *) (GT_LOAD_P(void, value->voidptr_144) + 0xe0)) = ((*((u32 *) (GT_LOAD_P(void, value->voidptr_144) + 0xe0))) & 0xffffbfff) | ((((u32) ((__UINTPTR_TYPE__) temp_ptr)) & 1) << 0xe);
    *((u32 *) (GT_LOAD_P(void, value->voidptr_148) + 0xe0)) = (*((u32 *) (GT_LOAD_P(void, value->voidptr_148) + 0xe0))) & 0xffffbfff;
  }
  else
  {
    *((u32 *) (GT_LOAD_P(u8, value->ptr_134) + 0xe0)) = (*((u32 *) (GT_LOAD_P(u8, value->ptr_134) + 0xe0))) & 0xffffbfff;
    *((u32 *) (GT_LOAD_P(u8, value->ptr_138) + 0xe0)) = (*((u32 *) (GT_LOAD_P(u8, value->ptr_138) + 0xe0))) & 0xffffbfff;
    *((u32 *) (GT_LOAD_P(void, value->voidptr_13c) + 0xe0)) = ((*((u32 *) (GT_LOAD_P(void, value->voidptr_13c) + 0xe0))) & 0xffffbfff) | ((((u32) ((__UINTPTR_TYPE__) temp_ptr)) & 1) << 0xe);
    *((u32 *) (GT_LOAD_P(void, value->voidptr_144) + 0xe0)) = (*((u32 *) (GT_LOAD_P(void, value->voidptr_144) + 0xe0))) & 0xffffbfff;
    *((u32 *) (GT_LOAD_P(void, value->voidptr_148) + 0xe0)) = ((*((u32 *) (GT_LOAD_P(void, value->voidptr_148) + 0xe0))) & 0xffffbfff) | ((((u32) ((__UINTPTR_TYPE__) temp_ptr)) & 1) << 0xe);
  }
  if (((s8) object_ptr->u16_146) == '\0')
  {
    if (item_ptr->s8_10 == '\0')
    {
      if (((s8) object_ptr->u16_124) == '\0')
      {
        record_ptr = 0;
        if (word)
        {
          if (cursor == 0)
          {
            record_ptr = (LocalView_g3_missing_000122f4_tmp8 *) ((__INTPTR_TYPE__) 1);
            if (item_ptr->s16_a < 1)
            {
              record_ptr = 0;
            }
            goto label_1;
          }
          node_ptr = (void *) GT_LOAD_P(LocalView_g3_missing_000122f4_tmp3, value->ptr_154);
        }
        else
        {
          label_1:
          node_ptr = (void *) GT_LOAD_P(LocalView_g3_missing_000122f4_tmp3, value->ptr_154);

        }
        node_ptr->u32_e0 = node_ptr->u32_e0 & 0xffffbfff;
        *((u32 *) (GT_LOAD_P(void, value->voidptr_150) + 0xe0)) = ((*((u32 *) (GT_LOAD_P(void, value->voidptr_150) + 0xe0))) & 0xffffbfff) | (((u32) ((__UINTPTR_TYPE__) record_ptr)) << 0xe);
        node_ptr = (void *) GT_LOAD_P(LocalView_g3_missing_000122f4_tmp3, value->ptr_14c);
        cursor = (void *) ((__INTPTR_TYPE__) ((node_ptr->u32_e0 & 0xffffbfff) | (((u32) ((__UINTPTR_TYPE__) record_ptr)) << 0xe)));
        goto label_2;
      }
      *((u32 *) (GT_LOAD_P(u8, value->ptr_154) + 0xe0)) = (*((u32 *) (GT_LOAD_P(u8, value->ptr_154) + 0xe0))) & 0xffffbfff;
      *((u32 *) (GT_LOAD_P(void, value->voidptr_150) + 0xe0)) = (*((u32 *) (GT_LOAD_P(void, value->voidptr_150) + 0xe0))) & 0xffffbfff;
      *((u32 *) (GT_LOAD_P(void, value->voidptr_88) + 0xe0)) = (*((u32 *) (GT_LOAD_P(void, value->voidptr_88) + 0xe0))) & 0xffffbfff;
      node_ptr = (void *) GT_LOAD_P(LocalView_g3_missing_000122f4_tmp3, value->ptr_14c);
      if (((s8) object_ptr->u16_124) == '\x02')
      {
        if (word)
        {
          record_ptr = (LocalView_g3_missing_000122f4_tmp8 *) ((__INTPTR_TYPE__) 1);
          if (cursor != 0)
          {
            record_ptr = 0;
          }
        }
        else
        {
          record_ptr = 0;
        }
        GT_STORE_P(node_ptr->voidptr_e0 , (void *) ((__INTPTR_TYPE__) ((node_ptr->u32_e0 & 0xffffbfff) | (((u32) ((__UINTPTR_TYPE__) record_ptr)) << 0xe))));
      }
      else
      {
        node_ptr->u32_e0 = node_ptr->u32_e0 & 0xffffbfff;
      }
    }
    else
    {
      *((u32 *) (GT_LOAD_P(u8, value->ptr_154) + 0xe0)) = (*((u32 *) (GT_LOAD_P(u8, value->ptr_154) + 0xe0))) & 0xffffbfff;
      if ((!word) || ((node_ptr = (LocalView_g3_missing_000122f4_tmp3 *) ((__INTPTR_TYPE__) 1), cursor != 0)))
      {
        node_ptr = 0;
      }
      *((u32 *) (GT_LOAD_P(void, value->voidptr_150) + 0xe0)) = ((*((u32 *) (GT_LOAD_P(void, value->voidptr_150) + 0xe0))) & 0xffffbfff) | (((u32) ((__UINTPTR_TYPE__) node_ptr)) << 0xe);
      *((u32 *) (GT_LOAD_P(u8, value->ptr_14c) + 0xe0)) = (*((u32 *) (GT_LOAD_P(u8, value->ptr_14c) + 0xe0))) & 0xffffbfff;
      *((u32 *) (GT_LOAD_P(void, value->voidptr_88) + 0xe0)) = (*((u32 *) (GT_LOAD_P(void, value->voidptr_88) + 0xe0))) & 0xffffbfff;
    }
  }
  else
  {
    if (((s8) object_ptr->u16_108) != '\0')
    {
      *((u32 *) (GT_LOAD_P(u8, value->ptr_154) + 0xe0)) = (*((u32 *) (GT_LOAD_P(u8, value->ptr_154) + 0xe0))) & 0xffffbfff;
      if ((!word) || ((node_ptr = (LocalView_g3_missing_000122f4_tmp3 *) ((__INTPTR_TYPE__) 1), cursor != 0)))
      {
        node_ptr = 0;
      }
      *((u32 *) (GT_LOAD_P(void, value->voidptr_150) + 0xe0)) = ((*((u32 *) (GT_LOAD_P(void, value->voidptr_150) + 0xe0))) & 0xffffbfff) | (((u32) ((__UINTPTR_TYPE__) node_ptr)) << 0xe);
      *((u32 *) (GT_LOAD_P(u8, value->ptr_14c) + 0xe0)) = (*((u32 *) (GT_LOAD_P(u8, value->ptr_14c) + 0xe0))) & 0xffffbfff;
      if ((!word) || ((node_ptr = (LocalView_g3_missing_000122f4_tmp3 *) ((__INTPTR_TYPE__) 1), cursor != 0)))
      {
        node_ptr = 0;
      }
      *((u32 *) (GT_LOAD_P(void, value->voidptr_88) + 0xe0)) = ((*((u32 *) (GT_LOAD_P(void, value->voidptr_88) + 0xe0))) & 0xffffbfff) | (((u32) ((__UINTPTR_TYPE__) node_ptr)) << 0xe);
      node_ptr = (void *) FUN_00164c38(value->u32_178);
      if (node_ptr == 0)
      {
        frame.slot_30[0] = 200.0f;
        FUN_001669c4(value->u32_88, 0, frame.slot_30, 0, 0);
      }
      else
      {
        frame.slot_30[0] = 171.0f;
        FUN_001669c4(value->u32_88, 0, frame.slot_30, 0, 0);
      }
      goto label_3;
    }
    if ((!word) || ((node_ptr = (LocalView_g3_missing_000122f4_tmp3 *) ((__INTPTR_TYPE__) 1), cursor != 0)))
    {
      node_ptr = 0;
    }
    *((u32 *) (GT_LOAD_P(u8, value->ptr_154) + 0xe0)) = ((*((u32 *) (GT_LOAD_P(u8, value->ptr_154) + 0xe0))) & 0xffffbfff) | (((u32) ((__UINTPTR_TYPE__) node_ptr)) << 0xe);
    *((u32 *) (GT_LOAD_P(void, value->voidptr_150) + 0xe0)) = (*((u32 *) (GT_LOAD_P(void, value->voidptr_150) + 0xe0))) & 0xffffbfff;
    node_ptr = (void *) GT_LOAD_P(LocalView_g3_missing_000122f4_tmp3, value->ptr_14c);
    cursor = (void *) ((__INTPTR_TYPE__) (node_ptr->u32_e0 & 0xffffbfff));
    label_2:
    GT_STORE_P(node_ptr->ptr_e0 , (void *) cursor);

    *((u32 *) (GT_LOAD_P(void, value->voidptr_88) + 0xe0)) = (*((u32 *) (GT_LOAD_P(void, value->voidptr_88) + 0xe0))) & 0xffffbfff;
  }
  label_3:
  node_ptr = (void *) FUN_00164c38(value->u32_c0);

  if (node_ptr == 0)
  {
    frame.slot_30[0] = 200.0f;
    FUN_001669c4(value->u32_178, 0, frame.slot_30, 0, 0);
  }
  else
  {
    frame.slot_30[0] = 150.0f;
    FUN_001669c4(value->u32_178, 0, frame.slot_30, 0, 0);
  }
  FUN_0000ecec(value);
  FUN_0000a6ec(gt_fpu_from_bits(object_ptr->u32_18), gt_fpu_from_bits(object_ptr->u32_1c), gt_fpu_from_bits(object_ptr->u32_20), value);
  if (((s8) object_ptr->u16_13c) == '\0')
  {
    node_ptr = (void *) (GT_LOAD_P(void, value->voidptr_23c) + 0xa0);
  }
  else
  {
    node_ptr = (void *) (GT_LOAD_P(void, value->voidptr_23c) + 0x40);
  }
  GT_LOAD_FN(Vcall_000122f4_1, GT_LOAD_P(Vtable_000122f4_obj1, ((LocalView_g3_missing_000122f4_obj1 *) GT_LOAD_P(void, value->voidptr_34))->ptr_0)->ptr_1bc)(GT_LOAD_P(void, value->voidptr_34), node_ptr, gt_ptr_from_u32(*((u32 *) (((void *) gt_ptr_from_u32(*((u32 *) (((void *) gt_ptr_from_u32(*((u32 *) (((void *) value) + 0x34)))) + 0x0)))) + 0x1bc))));
  owner_ptr = (void *) GT_LOAD_P(LocalView_g3_missing_000122f4_ptr2, value->ptr_2c);
  if (object_ptr->s8_13d == '\0')
  {
    GT_LOAD_FN(Vcall_000122f4_3, GT_LOAD_P(Vtable_000122f4_ptr2, owner_ptr->ptr_0)->ptr_1bc)(owner_ptr, value->s32_23c + 0xa0);
    FUN_0020b114(*((u32 *) (GT_LOAD_P(u8, value->ptr_2c) + 0x90)), 0, 0.0f);
    node_ptr = (void *) GT_LOAD_P(LocalView_g3_missing_000122f4_tmp3, value->ptr_30);
  }
  else
  {
    GT_LOAD_FN(Vcall_000122f4_3, GT_LOAD_P(Vtable_000122f4_ptr2, owner_ptr->ptr_0)->ptr_1bc)(owner_ptr, value->s32_23c + 0xc0);
    GT_LOAD_FN(Vcall_000122f4_2, GT_LOAD_P(Vtable_000122f4_obj2, ((LocalView_g3_missing_000122f4_obj2 *) (GT_LOAD_P(s32, *((GT_PTR32(s32) *) (GT_LOAD_P(u8, value->ptr_2c) + 0x90)))))->ptr_0)->ptr_1b0)(gt_ptr_from_u32(*((u32 *) (((void *) gt_ptr_from_u32(*((u32 *) (((void *) value) + 0x2c)))) + 0x90))), gt_ptr_from_u32(*((u32 *) (((void *) gt_ptr_from_u32(*((u32 *) (((void *) gt_ptr_from_u32(*((u32 *) (((void *) value) + 0x2c)))) + 0x90)))) + 0x0))));
    node_ptr = (void *) GT_LOAD_P(LocalView_g3_missing_000122f4_tmp3, value->ptr_30);
  }
  if (node_ptr == 0)
  {
    value_f = object_ptr->f32_10;
  }
  else
  {
    cursor = (void *) FUN_fixa77b0d_0008f684(GT_LOAD_P(void, value->voidptr_4), 0);
    *((u32 *) (GT_LOAD_P(u8, value->ptr_30) + 0xe0)) = ((*((u32 *) (GT_LOAD_P(u8, value->ptr_30) + 0xe0))) & 0xffffbfff) | ((((item_ptr->s32_14 >> (((u32) ((__UINTPTR_TYPE__) cursor)) & 0x1f)) & 1U) ^ 1) << 0xe);
    value_f = object_ptr->f32_10;
  }
  FUN_0000e720(value, gt_fpu_trunc_w(GenAddF(value_f, 0.5f)));
  FUN_0000ab34(gt_fpu_from_bits(object_ptr->u32_8), gt_fpu_cvt_s_w((s32) ((s16) object_ptr->u16_c)), gt_fpu_cvt_s_w((s32) ((s16) object_ptr->u16_e)), value);
  FUN_0000a400(gt_fpu_from_bits(object_ptr->u32_30), value);
  FUN_0000ea8c(value, (s32) ((s8) object_ptr->u16_138), (s32) object_ptr->s8_137, (s32) object_ptr->s8_135, (s32) object_ptr->s8_13b);
  *((u32 *) (GT_LOAD_P(void, value->voidptr_44) + 0xe0)) = ((*((u32 *) (GT_LOAD_P(void, value->voidptr_44) + 0xe0))) & 0xffffbfff) | (((u32) (gt_fpu_cvt_s_w((s32) ((s16) object_ptr->u16_c)) <= object_ptr->f32_8)) << 0xe);
  if ((object_ptr->s8_141 == '\0') || ((node_ptr = 0, (2.0f < object_ptr->f32_10) && ((node_ptr = (LocalView_g3_missing_000122f4_tmp3 *) ((__INTPTR_TYPE__) 1), !word)))))
  {
    node_ptr = 0;
  }
  *((u32 *) (GT_LOAD_P(void, value->voidptr_4c) + 0xe0)) = ((*((u32 *) (GT_LOAD_P(void, value->voidptr_4c) + 0xe0))) & 0xffffbfff) | (((u32) ((__UINTPTR_TYPE__) node_ptr)) << 0xe);
  FUN_0000c2a8(value, object_ptr->u32_10c);
  if (((s8) object_ptr->u16_146) == '\0')
  {
    FUN_0000d684(value, value->u32_50, object_ptr->u32_114, value->s32_23c, value->s32_23c + 0x40, 2);
    if ('\0' < item_ptr->s8_26c8)
    {
      node_ptr = (void *) (GT_LOAD_P(void, value->voidptr_23c) + 0x60);
      FUN_2e95_0000d684(value, value->u32_5c, object_ptr->u32_11c, node_ptr, node_ptr, 0);
    }
    node_ptr = (void *) GT_LOAD_P(void, object_ptr->voidptr_110);
    if (((void *) (__INTPTR_TYPE__) *(s8 *) (void *) (((u8 *) value) + 0xc)) == node_ptr)
    {
      state = (s8) object_ptr->u16_124;
    }
    else
    {
      record_ptr = (LocalView_g3_missing_000122f4_tmp8 *) ((__INTPTR_TYPE__) ((s32) item_ptr->s16_a));
      if (item_ptr->s8_10 == '\0')
      {
        if (((s32) (__INTPTR_TYPE__) ((void *) record_ptr)) < ((s32) (__INTPTR_TYPE__) ((void *) node_ptr)))
        {
          data_ptr = record_ptr;
        }
        else
        {
          data_ptr = node_ptr;
        }
        if (record_ptr != 0)
        {
          node_ptr = data_ptr;
        }
        FUN_0000c3dc(value, value->u32_8c, node_ptr, record_ptr, 1);
        node_ptr = (void *) (GT_LOAD_P(void, value->voidptr_23c) + 0x60);
        FUN_2e95_0000d684(value, value->u32_5c, object_ptr->u32_11c, node_ptr, node_ptr, 0);
        if (object_ptr->s32_118 == object_ptr->s32_11c)
        {
          record_ptr = (void *) (GT_LOAD_P(void, value->voidptr_23c) + 0x60);
          node_ptr = (void *) GT_LOAD_P(void, value->voidptr_23c);
        }
        else
        {
          record_ptr = (void *) GT_LOAD_P(void, value->voidptr_23c);
          node_ptr = (void *) record_ptr;
        }
        FUN_2e95_0000d684(value, value->u32_60, object_ptr->s32_118, record_ptr, ((void *) node_ptr) + 0x40, 0);
        data_word = (u8) object_ptr->u32_110;
      }
      else
      {
        FUN_0000c3dc(value, value->u32_8c, node_ptr, record_ptr, 1);
        node_ptr = (void *) (GT_LOAD_P(void, value->voidptr_23c) + 0x60);
        FUN_2e95_0000d684(value, value->u32_5c, object_ptr->u32_11c, node_ptr, node_ptr, 0);
        value->u32_2a4 = value->u32_2a0;
        FUN_0000c7a4(value, value->u32_6c, value->u32_2a0, object_ptr->u32_11c, object_ptr->u32_110, 3);
        value->u32_2a0 = value->u32_29c;
        FUN_0000c7a4(value, value->u32_68, value->u32_29c, object_ptr->u32_11c, object_ptr->u32_110, 2);
        value->u32_29c = value->u32_298;
        FUN_0000c7a4(value, value->u32_64, value->u32_298, object_ptr->u32_11c, object_ptr->u32_110, 1);
        result = object_ptr->u32_118;
        value->u32_298 = result;
        FUN_0a96_0000c7a4(value, value->u32_60, result, object_ptr->u32_11c, object_ptr->u32_110, 0);
        data_word = (u8) object_ptr->u32_110;
      }
      value->u8_c = data_word;
      state = (s8) object_ptr->u16_124;
    }
  }
  else
  {
    fn_str_license_cursor_00011dbc(value, object_ptr, item_ptr);
    state = (s8) object_ptr->u16_124;
  }
  if (state == '\0')
  {
    result = object_ptr->u32_120;
    goto label_4;
  }
  node_ptr = (void *) FUN_001620e8(value->u32_70);
  record_ptr = (void *) FUN_001620e8(value->u32_74);
  status = FUN_e041_001620e8(value->u32_78);
  if (((s8) object_ptr->u16_124) == '\x01')
  {
    if (node_ptr == 0)
    {
      work_ptr = (void *) GT_LOAD_P(void, value->voidptr_23c);
      node_ptr = work_ptr;
    }
    else
    {
      work_ptr = (void *) (GT_LOAD_P(void, value->voidptr_23c) + 0xe0);
      node_ptr = (void *) GT_LOAD_P(void, value->voidptr_23c);
    }
    FUN_2e95_0000d684(value, value->u32_70, object_ptr->u32_128, work_ptr, node_ptr, 0);
    owner_ptr = (void *) (&value->s32_23c);
    if (record_ptr == 0)
    {
      node_ptr = (void *) GT_LOAD_P(void, value->voidptr_23c);
    }
    else
    {
      node_ptr = (void *) (GT_LOAD_P(void, value->voidptr_23c) + 0xe0);
    }
    FUN_2e95_0000d684(value, value->u32_74, object_ptr->u32_12c, node_ptr, (void *) ((__INTPTR_TYPE__) owner_ptr->s32_0), 0);
    if (status == 0)
    {
      record_ptr = (void *) GT_LOAD_P(void, owner_ptr->voidptr_0);
      node_ptr = (void *) record_ptr;
    }
    else
    {
      record_ptr = (void *) (GT_LOAD_P(void, owner_ptr->voidptr_0) + 0xe0);
      node_ptr = (void *) GT_LOAD_P(void, owner_ptr->voidptr_0);
    }
    FUN_2e95_0000d684(value, value->u32_78, object_ptr->u32_130, record_ptr, node_ptr, 0);
    node_ptr = (void *) GT_LOAD_P(void, value->voidptr_70);
    label_5:
    node_ptr->u32_e0 = node_ptr->u32_e0 | 0x4000;

    *((u32 *) (GT_LOAD_P(void, value->voidptr_74) + 0xe0)) = (*((u32 *) (GT_LOAD_P(void, value->voidptr_74) + 0xe0))) | 0x4000;
    *((u32 *) (GT_LOAD_P(void, value->voidptr_78) + 0xe0)) = (*((u32 *) (GT_LOAD_P(void, value->voidptr_78) + 0xe0))) | 0x4000;
    *((u32 *) (GT_LOAD_P(LocalView_g3_missing_000122f4_tmp8, value->ptr_7c) + 0xe0)) = (*((u32 *) (GT_LOAD_P(LocalView_g3_missing_000122f4_tmp8, value->ptr_7c) + 0xe0))) & 0xffffbfff;
    *((u32 *) (GT_LOAD_P(void, value->voidptr_80) + 0xe0)) = (*((u32 *) (GT_LOAD_P(void, value->voidptr_80) + 0xe0))) & 0xffffbfff;
    *((u32 *) (GT_LOAD_P(void, value->voidptr_84) + 0xe0)) = (*((u32 *) (GT_LOAD_P(void, value->voidptr_84) + 0xe0))) & 0xffffbfff;
    node_ptr = (void *) GT_LOAD_P(LocalView_g3_missing_000122f4_tmp3, value->ptr_16c);
  }
  else
  {
    if (((s8) object_ptr->u16_124) != '\x02')
    {
      if (node_ptr == 0)
      {
        node_ptr = (void *) GT_LOAD_P(void, value->voidptr_23c);
      }
      else
      {
        node_ptr = (void *) (GT_LOAD_P(void, value->voidptr_23c) + 0xe0);
      }
      FUN_0000e198(value, value->u32_70, object_ptr->u32_128, node_ptr);
      if (record_ptr == 0)
      {
        node_ptr = (void *) GT_LOAD_P(void, value->voidptr_23c);
      }
      else
      {
        node_ptr = (void *) (GT_LOAD_P(void, value->voidptr_23c) + 0xe0);
      }
      FUN_0000e198(value, value->u32_74, object_ptr->u32_12c, node_ptr);
      if (status == 0)
      {
        node_ptr = (void *) GT_LOAD_P(void, value->voidptr_23c);
      }
      else
      {
        node_ptr = (void *) (GT_LOAD_P(void, value->voidptr_23c) + 0xe0);
      }
      FUN_0000e198(value, value->u32_78, object_ptr->u32_130, node_ptr);
      node_ptr = (void *) GT_LOAD_P(void, value->voidptr_70);
      goto label_5;
    }
    *((u32 *) (GT_LOAD_P(void, value->voidptr_70) + 0xe0)) = (*((u32 *) (GT_LOAD_P(void, value->voidptr_70) + 0xe0))) & 0xffffbfff;
    *((u32 *) (GT_LOAD_P(void, value->voidptr_74) + 0xe0)) = (*((u32 *) (GT_LOAD_P(void, value->voidptr_74) + 0xe0))) & 0xffffbfff;
    *((u32 *) (GT_LOAD_P(void, value->voidptr_78) + 0xe0)) = (*((u32 *) (GT_LOAD_P(void, value->voidptr_78) + 0xe0))) & 0xffffbfff;
    record_ptr = (void *) GT_LOAD_P(LocalView_g3_missing_000122f4_tmp8, value->ptr_7c);
    node_ptr = (void *) value;
    while (1)
    {
      record_ptr->u32_e0 = record_ptr->u32_e0 | 0x4000;
      status = FUN_73c9_001620e8(record_ptr);
      if (status == 0)
      {
        data_ptr = (void *) GT_LOAD_P(void, value->voidptr_23c);
      }
      else
      {
        data_ptr = (void *) (GT_LOAD_P(void, value->voidptr_23c) + 0xe0);
      }
      FUN_001859a8(record_ptr, data_ptr);
      if ((((void *) node_ptr) + 4) == (&value->u8_c))
        break;
      record_ptr = (void *) GT_LOAD_P(LocalView_g3_missing_000122f4_tmp8, node_ptr->ptr_80);
      node_ptr = ((void *) node_ptr) + 4;
    }

    node_ptr = (void *) GT_LOAD_P(LocalView_g3_missing_000122f4_tmp3, value->ptr_16c);
  }
  node_ptr->u32_e0 = (node_ptr->u32_e0 & 0xffffbfff) | (((u32) (object_ptr->s32_128 != 0)) << 0xe);
  *((u32 *) (GT_LOAD_P(void, value->voidptr_170) + 0xe0)) = ((*((u32 *) (GT_LOAD_P(void, value->voidptr_170) + 0xe0))) & 0xffffbfff) | (((u32) (object_ptr->s32_12c != 0)) << 0xe);
  *((u32 *) (GT_LOAD_P(void, value->voidptr_174) + 0xe0)) = ((*((u32 *) (GT_LOAD_P(void, value->voidptr_174) + 0xe0))) & 0xffffbfff) | (((u32) (object_ptr->s32_130 != 0)) << 0xe);
  result = object_ptr->u32_120;
  label_4:
  FUN_0000de30(value, result);

  FUN_0000a1e0(value, item_ptr);
  FUN_0000f044(value, item_ptr);
  fn_str_imageface0_00011364(value, value2, item_ptr);
  state = (s8) object_ptr->u16_2;
  if (((s32) value->s8_b) != ((s32) state))
  {
    cursor = (void *) ((__INTPTR_TYPE__) ((((((s32) state) - 2U) & 0xff) < 2) ^ 1));
    item_ptr = (LocalView_g3_missing_000122f4_tmp2 *) ((__INTPTR_TYPE__) (((s32) ((__INTPTR_TYPE__) cursor)) * 2));
    value->s8_b = state;
    frame.slot_30[0] = gt_fpu_cvt_s_w((s32) (*((s16 *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) gen_arrs16_004d85dc)) + ((u32) ((__UINTPTR_TYPE__) item_ptr)))))));
    FUN_ba93_001669c4(value->u32_104, frame.slot_30, 0, 0, 0);
    frame.slot_30[0] = gt_fpu_cvt_s_w((s32) (*((s16 *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) gen_arrs16_004d85e0)) + ((u32) ((__UINTPTR_TYPE__) item_ptr)))))));
    FUN_ba93_001669c4(value->u32_108, frame.slot_30, 0, 0, 0);
    frame.slot_30[0] = gt_fpu_cvt_s_w((s32) (*((s16 *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) gen_arrs16_004d85e4)) + ((u32) ((__UINTPTR_TYPE__) item_ptr)))))));
    FUN_e39f_001669c4(GT_LOAD_P(LocalView_g3_missing_000122f4_tmp8, value->ptr_10c), frame.slot_30, 0, 0, 0);
    frame.slot_30[0] = gt_fpu_cvt_s_w((s32) (*((s16 *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) gen_arrs16_004d85e8)) + ((u32) ((__UINTPTR_TYPE__) item_ptr)))))));
    FUN_e7d5_001669c4(GT_LOAD_P(LocalView_g3_missing_000122f4_tmp8, value->ptr_10c), 0, frame.slot_30, 0, 0);
    frame.slot_30[0] = gt_fpu_cvt_s_w((s32) (*((s16 *) gt_ptr_from_u32(gt_u32_from_ptr(gen_arrs16_004d85dc) + (u32) (((s32) ((__INTPTR_TYPE__) cursor)) + 8) * 2))));
    FUN_ba93_001669c4(value->u32_114, frame.slot_30, 0, 0, 0);
    frame.slot_30[0] = gt_fpu_cvt_s_w((s32) (*((s16 *) gt_ptr_from_u32(gt_u32_from_ptr(gen_arrs16_004d85dc) + (u32) (((s32) ((__INTPTR_TYPE__) cursor)) + 8) * 2))));
    FUN_ba93_001669c4(value->u32_118, frame.slot_30, 0, 0, 0);
    if (cursor == 0)
    {
      node_ptr = (void *) (GT_LOAD_P(void, value->voidptr_23c) + 0x20);
    }
    else
    {
      node_ptr = (void *) (GT_LOAD_P(void, value->voidptr_23c) + 0xa0);
    }
    GT_LOAD_FN(Vcall_000122f4_1, GT_LOAD_P(Vtable_000122f4_obj3, ((LocalView_g3_missing_000122f4_obj3 *) GT_LOAD_P(void, value->voidptr_110))->ptr_0)->ptr_1bc)(GT_LOAD_P(void, value->voidptr_110), node_ptr, 0);
    if (((*((u32 *) (GT_LOAD_P(void, value->voidptr_a4) + 0xe0))) & 0x4000) == 0)
    {
      *((u32 *) (GT_LOAD_P(void, value->voidptr_11c) + 0xe0)) = (*((u32 *) (GT_LOAD_P(void, value->voidptr_11c) + 0xe0))) & 0xffffbfff;
      frame.slot_30[0] = gt_fpu_cvt_s_w((s32) ((s16 *) (void *) gen_arru8_004d85f0)[(__UINTPTR_TYPE__) cursor]);
      FUN_eb85_001669c4(value->u32_124, 0, 0, frame.slot_30, 0);
    }
    else
    {
      *((u32 *) (GT_LOAD_P(void, value->voidptr_11c) + 0xe0)) = ((*((u32 *) (GT_LOAD_P(void, value->voidptr_11c) + 0xe0))) & 0xffffbfff) | (((u32) ((__UINTPTR_TYPE__) cursor)) << 0xe);
      frame.slot_30[0] = gt_fpu_cvt_s_w((s32) ((s16 *) (void *) gen_arru8_004d85f0)[0]);
      FUN_eb85_001669c4(value->u32_124, 0, 0, frame.slot_30, 0);
    }
    frame.slot_30[0] = gt_fpu_cvt_s_w((s32) (*((s16 *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) gen_arrs16_004d85f4)) + ((u32) ((__UINTPTR_TYPE__) item_ptr)))))));
    FUN_ba93_001669c4(value->u32_120, frame.slot_30, 0, 0, 0);
    frame.slot_30[0] = gt_fpu_cvt_s_w((s32) (*((s16 *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) gen_arrs16_004d85f8)) + ((u32) ((__UINTPTR_TYPE__) item_ptr)))))));
    FUN_eb85_001669c4(value->u32_120, 0, 0, frame.slot_30, 0);
  }
  value->s8_a = (s8) object_ptr->u16_0;
  return;
}
