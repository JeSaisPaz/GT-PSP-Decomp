/* GT PSP EBOOT 0x0047359c - leaf helper */
#include "g2m_b17.h"
u32 fn_str_basic_filebuf_underflow_erro_0047359c(Arg0Object_d97b65 *value, u32 value2, u32 value3, u32 value4, u32 value5, u32 value6, float fvalue7)
{
  (void) value2;
  (void) value4;
  Frame_0047359c frame = {0}; /* EBOOT leaves this stack frame unwritten; 0 matches the allowed deterministic choice. */
  u8 word;
  void *cursor;
  void *aux_ptr;
  void *scan_ptr;
  u32 *temp_ptr;
  LocalView_g2m_b17_0047359c_ptr2 *object_ptr;
  u8 *call_ptr;
  void *data_ptr;
  void *work_ptr;
  void *state_ptr;
  void *value_ptr;
  void *context_ptr;
  if ((value->u32_2c & 8) == 0)
  {
    return 0xffffffff;
  }
  if (value->u8_82 != '\0')
  {
    return 0xffffffff;
  }
  call_ptr = (void *) GT_LOAD_P(LocalView_g2m_b17_NestedView_0047359c_1, value->ptr_8);
  if (value->u8_8c != '\0')
  {
    call_ptr = GT_LOAD_P(void, value->voidptr_84) + ((u32) (((void *) call_ptr) != GT_LOAD_P(u32, value->ptr_4)));
    GT_STORE_P(value->voidptr_4 , (void *) GT_LOAD_P(void, value->voidptr_78));
    value->u32_c = value->u32_88;
    GT_STORE_P(value->ptr_84 , (void *) call_ptr);
    GT_STORE_P(value->ptr_8 , (void *) call_ptr);
    value->u8_8c = 0;
  }
  if (((void *) call_ptr) < GT_LOAD_P(void, value->voidptr_c))
  {
    return (u32) (*call_ptr);
  }
  object_ptr = (void *) GT_LOAD_P(LocalView_g2m_b17_0047359c_ptr2, value->ptr_90);
  frame.slot_30 = 1;
  if (1 < value->u32_7c)
  {
    frame.slot_30 = value->u32_7c - 1;
  }
  if (object_ptr == 0)
  {
    FUN_003569fc();
  }
  cursor = (void *) ((__INTPTR_TYPE__) GT_LOAD_FN(Vcall_0047359c_3, GT_LOAD_P(Vtable_0047359c_ptr2, object_ptr->ptr_0)->ptr_18)(object_ptr, gt_ptr_from_u32(*((u32 *) (((void *) value) + 0x90))), gt_ptr_from_u32(value3), 0, gt_ptr_from_u32(value5), gt_ptr_from_u32(value6), fvalue7));
  if (cursor != 0)
  {
    cursor = 0;
    value_ptr = (void *) FUN_0035d718(((void *) value) + 0x24, GT_LOAD_P(u32, value->ptr_4), frame.slot_30);
    if (value_ptr == 0)
    {
      label_1:
      aux_ptr = (void *) GT_LOAD_P(void, value->voidptr_78);

    }
    else
    {
      word = 0;
      cursor = 0;
      label_2:
      if (0 < ((s32) ((__INTPTR_TYPE__) value_ptr)))
      {
        if ((value->u32_2c & 8) == 0)
        {
          aux_ptr = (void *) GT_LOAD_P(void, value->voidptr_78);
          GT_STORE_P(value->ptr_c , (void *) aux_ptr);
          GT_STORE_P(value->ptr_4 , (void *) aux_ptr);
          GT_STORE_P(value->ptr_8 , (void *) aux_ptr);
        }
        else
        {
          cursor = (void *) GT_LOAD_P(void, value->voidptr_78);
          GT_STORE_P(value->ptr_c , (void *) (((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((u8 *) cursor) + (u32) (__UINTPTR_TYPE__) value_ptr))));
          GT_STORE_P(value->ptr_4 , (void *) cursor);
          GT_STORE_P(value->ptr_8 , (void *) cursor);
        }
        value->u8_81 = 1;
        value->u32_14 = 0;
        value->u32_10 = 0;
        value->u32_18 = 0;
        return (u32) GT_LOAD_P(LocalView_g2m_b17_NestedView_0047359c_1, value->ptr_8)->u32_0;
      }

      if (!word)
      {
        label_3:
        if (cursor == ((void *) ((__INTPTR_TYPE__) 2)))
        {
          FUN_00356a30(gen_str_004b1d04);
        }

        FUN_00356a30(gen_str_004b1d3c);
      }
      aux_ptr = (void *) GT_LOAD_P(void, value->voidptr_78);
    }
    value->u8_81 = 0;
    GT_STORE_P(value->ptr_c , (void *) aux_ptr);
    GT_STORE_P(value->ptr_4 , (void *) aux_ptr);
    GT_STORE_P(value->ptr_8 , (void *) aux_ptr);
    value->u32_14 = 0;
    value->u32_10 = 0;
    value->u32_18 = 0;
    if (cursor == ((void *) ((__INTPTR_TYPE__) 1)))
    {
      FUN_00356a30(gen_str_004b1ccc);
    }
    return 0xffffffff;
  }
  cursor = (void *) ((__INTPTR_TYPE__) GT_LOAD_FN(Vcall_0047359c_1, GT_LOAD_P(Vtable_0047359c_obj1, ((LocalView_g2m_b17_0047359c_obj1 *) GT_LOAD_P(LocalView_g2m_b17_0047359c_ptr2, value->ptr_90))->ptr_0)->ptr_14)(((LocalView_g2m_b17_0047359c_obj1 *) GT_LOAD_P(LocalView_g2m_b17_0047359c_ptr2, value->ptr_90))));
  if (((u32) ((__UINTPTR_TYPE__) cursor)) < 1)
  {
    cursor = (void *) ((__INTPTR_TYPE__) GT_LOAD_FN(Vcall_0047359c_1, GT_LOAD_P(Vtable_0047359c_obj1, ((LocalView_g2m_b17_0047359c_obj1 *) GT_LOAD_P(LocalView_g2m_b17_0047359c_ptr2, value->ptr_90))->ptr_0)->ptr_20)(((LocalView_g2m_b17_0047359c_obj1 *) GT_LOAD_P(LocalView_g2m_b17_0047359c_ptr2, value->ptr_90))));
    value_ptr = ((u8 *) (cursor + (s32) frame.slot_30)) - 1;
    data_ptr = (void *) ((__INTPTR_TYPE__) frame.slot_30);
  }
  else
  {
    value_ptr = (void *) ((__INTPTR_TYPE__) (frame.slot_30 * ((s32) ((__INTPTR_TYPE__) cursor))));
    data_ptr = value_ptr;
  }
  context_ptr = (void *) ((__INTPTR_TYPE__) (((u8 *) GT_LOAD_P(void, value->voidptr_a0)) - ((u8 *) GT_LOAD_P(u32, value->ptr_9c))));
  scan_ptr = 0;
  if (context_ptr < data_ptr)
  {
    scan_ptr = (void *) ((__INTPTR_TYPE__) (((u8 *) data_ptr) - ((u8 *) context_ptr)));
  }
  if (((u8) value->s8_81) != '\0')
  {
    cursor = 0;
    if (context_ptr == 0)
    {
      cursor = scan_ptr;
    }
    if (GT_LOAD_P(void, value->voidptr_c) == GT_LOAD_P(u32, value->ptr_4))
    {
      scan_ptr = cursor;
    }
  }
  if (value->s32_98 < ((s32) ((__INTPTR_TYPE__) value_ptr)))
  {
    aux_ptr = (void *) FUN_0036061c(value_ptr);
    if (context_ptr == 0)
    {
      cursor = (void *) GT_LOAD_P(void, value->voidptr_94);
    }
    else
    {
      FUN_f85e_00375a88(aux_ptr, GT_LOAD_P(u32, value->ptr_9c), context_ptr);
      cursor = (void *) GT_LOAD_P(void, value->voidptr_94);
    }
    if (cursor != 0)
    {
      thunk_FUN_af41_0035dfc0(gt_u32_from_ptr(GT_LOAD_P(void, value->voidptr_94)));
    }
    GT_STORE_P(value->ptr_94 , (void *) aux_ptr);
    GT_STORE_P(value->ptr_98 , (void *) value_ptr);
    cursor = context_ptr;
  }
  else
  {
    cursor = 0;
    if (context_ptr != 0)
    {
      FUN_00375bac(GT_LOAD_P(void, value->voidptr_94), GT_LOAD_P(u32, value->ptr_9c), context_ptr);
      work_ptr = (void *) GT_LOAD_P(void, value->voidptr_94);
      state_ptr = context_ptr;
      goto label_4;
    }
  }
  state_ptr = cursor;
  work_ptr = (void *) GT_LOAD_P(void, value->voidptr_94);
  label_4:
  state_ptr = ((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((u8 *) work_ptr) + (u32) (__UINTPTR_TYPE__) state_ptr));

  value->u32_60 = value->u32_48;
  word = 0;
  cursor = 0;
  value->u32_64 = value->u32_4c;
  value->u32_68 = value->u32_50;
  value->u32_6c = value->u32_54;
  value->u32_70 = value->u32_58;
  value->u32_74 = value->u32_5c;
  GT_STORE_P(value->ptr_9c , (void *) work_ptr);
  GT_STORE_P(value->ptr_a0 , (void *) state_ptr);
  if (((u32) ((__UINTPTR_TYPE__) scan_ptr)) < 1)
    goto label_5;
  do
  {
    if (GT_LOAD_P(void, value->voidptr_98) < ((((u8 *) GT_LOAD_P(void, value->voidptr_a0)) - ((u8 *) work_ptr)) + scan_ptr))
    {
      FUN_b23f_00356a30(gen_str_004b1c90, (void *) ((__INTPTR_TYPE__) value->s32_a0), scan_ptr);
    }
    scan_ptr = (void *) FUN_91c7_0035d718(((void *) value) + 0x24, GT_LOAD_P(u32, value->ptr_4), frame.slot_30);
    if (scan_ptr == 0)
    {
      word = 1;
      state_ptr = (void *) GT_LOAD_P(void, value->voidptr_a0);
    }
    else
    {
      if (scan_ptr == ((void *) ((__INTPTR_TYPE__) (-1))))
        goto label_3;
      state_ptr = (void *) GT_LOAD_P(void, value->voidptr_a0);
    }
    state_ptr = ((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((u8 *) state_ptr) + (u32) (__UINTPTR_TYPE__) scan_ptr));
    GT_STORE_P(value->ptr_a0 , (void *) state_ptr);
    label_5:
    cursor = (void *) ((__INTPTR_TYPE__) GT_LOAD_FN(Vcall_0047359c_2, GT_LOAD_P(Vtable_0047359c_obj1, ((LocalView_g2m_b17_0047359c_obj1 *) GT_LOAD_P(LocalView_g2m_b17_0047359c_ptr2, value->ptr_90))->ptr_0)->ptr_10)(GT_LOAD_P(LocalView_g2m_b17_0047359c_ptr2, value->ptr_90), &value->u32_48, GT_LOAD_P(u32, value->ptr_9c), state_ptr, &value->ptr_9c, GT_LOAD_P(u32, value->ptr_4), (void *) (GT_LOAD_P(u8, value->ptr_4) + (s32) frame.slot_30), &frame.slot_2c));

    if (cursor == ((void *) ((__INTPTR_TYPE__) 3)))
    {
      ((u32 *) frame.slot_28)[0] = ((s32) ((__INTPTR_TYPE__) value->s32_a0)) - value->s32_94;
      temp_ptr = (void *) frame.slot_28;
      if (frame.slot_30 < ((u32) ((u32 *) frame.slot_28)[0]))
      {
        temp_ptr = &frame.slot_30;
      }
      value_ptr = (void *) ((__INTPTR_TYPE__) (*temp_ptr));
      FUN_2b5e_00375a88(GT_LOAD_P(u32, value->ptr_4), GT_LOAD_P(void, value->voidptr_94), value_ptr);
      GT_STORE_P(value->ptr_9c , (void *) (((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((u8 *) GT_LOAD_P(void, value->voidptr_94)) + (u32) (__UINTPTR_TYPE__) value_ptr))));
    }
    else
    {
      value_ptr = (void *) ((__INTPTR_TYPE__) (frame.slot_2c - ((s32) ((__INTPTR_TYPE__) GT_LOAD_P(u32, value->ptr_4)))));
      if (cursor == ((void *) ((__INTPTR_TYPE__) 2)))
        goto label_2;
    }
    if (value_ptr != 0)
      goto label_2;
    scan_ptr = (void *) ((__INTPTR_TYPE__) 1);
    if (word)
      goto label_1;
    work_ptr = (void *) GT_LOAD_P(void, value->voidptr_94);
  }
  while (1);
}
