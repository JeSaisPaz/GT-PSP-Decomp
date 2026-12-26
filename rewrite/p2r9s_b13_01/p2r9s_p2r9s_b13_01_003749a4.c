/* GT PSP EBOOT 0x003749a4 - leaf helper */
#include "p2r9s_b13_01.h"
u32 p2r9s_p2r9s_b13_01_003749a4(u32 *object, Arg1Object_da0594 *object2, void *value3, s32 value4)
{
  Frame_003749a4 frame;
  u8 word;
  LocalView_p2r9s_b13_01_003749a4_tmp *object_ptr;
  void *cursor;
  u16 value;
  void *aux_ptr;
  s32 offset;
  s32 *temp_ptr;
  u8 *scan_ptr;
  void *call_ptr;
  FnPtr_003749a4_ptr2 state;
  object_ptr = (void *) FUN_003756c4();
  if (object_ptr->s32_38 == 0)
  {
    aux_ptr = (void *) FUN_003756c4();
    FUN_00374430(aux_ptr);
    value = object2->u16_c;
  }
  else
  {
    value = object2->u16_c;
  }
  if ((value & 0x100) == 0)
  {
    state = (FnPtr_003749a4_ptr2) ((__INTPTR_TYPE__) object2->u32_28);
  }
  else
    if ((value & 8) == 0)
  {
    state = (FnPtr_003749a4_ptr2) ((__INTPTR_TYPE__) object2->u32_28);
  }
  else
  {
    FUN_0037407c(object2);
    state = (FnPtr_003749a4_ptr2) ((__INTPTR_TYPE__) object2->u32_28);
  }
  if (state == 0)
  {
    *object = 0x1d;
    return 0xffffffff;
  }
  if (value4 == 1)
  {
    FUN_0037407c(object2);
    value = object2->u16_c;
    if ((value & 0x1000) == 0)
    {
      scan_ptr = (void *) ((__INTPTR_TYPE__) (*state)(object2->u32_1c, 0, 1));
      if (scan_ptr == ((void *) ((__INTPTR_TYPE__) (-1))))
      {
        return 0xffffffff;
      }
      value = object2->u16_c;
    }
    else
    {
      scan_ptr = (void *) GT_LOAD_P(void, object2->voidptr_50);
    }
    if ((value & 4) == 0)
    {
      object_ptr = (void *) GT_LOAD_P(void, object2->voidptr_10);
      if (((value & 8) == 0) || (GT_LOAD_P(LocalView_p2r9s_b13_01_003749a4_tmp, object2->ptr_0) == 0))
        goto label_1;
      value4 = 0;
      word = 1;
      scan_ptr = (((u8 *) GT_LOAD_P(LocalView_p2r9s_b13_01_003749a4_tmp, object2->ptr_0)) - ((u8 *) object_ptr)) + scan_ptr;
      value3 = ((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((u8 *) value3) + (u32) (__UINTPTR_TYPE__) scan_ptr));
    }
    else
    {
      scan_ptr = (u8 *) ((__INTPTR_TYPE__) (scan_ptr - GT_LOAD_P(u8, object2->ptr_4)));
      if (object2->u32_30 == 0)
      {
        object_ptr = (void *) GT_LOAD_P(void, object2->voidptr_10);
        label_1:
        value3 = ((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((u8 *) value3) + (u32) (__UINTPTR_TYPE__) scan_ptr));

        value4 = 0;
        word = 1;
      }
      else
      {
        object_ptr = (void *) GT_LOAD_P(void, object2->voidptr_10);
        value4 = 0;
        scan_ptr = scan_ptr - object2->u32_3c;
        value3 = ((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((u8 *) value3) + (u32) (__UINTPTR_TYPE__) scan_ptr));
        word = 1;
      }
    }
  }
  else
  {
    if (value4 == 2)
    {
      object_ptr = (void *) GT_LOAD_P(void, object2->voidptr_10);
    }
    else
    {
      if (value4 != 0)
      {
        *object = 0x16;
        return 0xffffffff;
      }
      object_ptr = (void *) GT_LOAD_P(void, object2->voidptr_10);
    }
    word = 0;
  }
  if (object_ptr == 0)
  {
    FUN_003757f0(object2);
    value = object2->u16_c;
  }
  else
  {
    value = object2->u16_c;
  }
  if ((value & 0x81a) != 0)
    goto label_2;
  if ((value & 0x400) == 0)
  {
    if ((((void *) state) == ((void *) ((__INTPTR_TYPE__) gen_func_00377804))) && ((-1) < object2->s16_e))
    {
      object_ptr = (void *) FUN_00374ec8(object, (s32) object2->s16_e, frame.slot_70);
      value = object2->u16_c;
      if ((object_ptr == 0) && ((frame.slot_6c & 0xf000) == 0x8000))
      {
        object2->u32_4c = 0x400;
        value = value | 0x400;
        object2->u16_c = value;
        goto label_3;
      }
    }
    object2->u16_c = value | 0x800;
    goto label_2;
  }
  label_3:
  call_ptr = value3;

  if (value4 != 0)
  {
    object_ptr = (void *) FUN_00374ec8(object, (s32) object2->s16_e, frame.slot_70);
    if (object_ptr != 0)
      goto label_2;
    value = object2->u16_c;
    call_ptr = value3 + frame.slot_60;
  }
  if (word)
  {
    temp_ptr = (void *) GT_LOAD_P(void, object2->voidptr_30);
    cursor = (void *) GT_LOAD_P(u8, object2->ptr_4);
    if (temp_ptr != 0)
    {
      object_ptr = (void *) GT_LOAD_P(void, object2->voidptr_3c);
      goto label_4;
    }
    label_5:
    offset = object2->u32_10;

    object_ptr = ((u32) ((__UINTPTR_TYPE__) ((void *) (((u8 *) GT_LOAD_P(LocalView_p2r9s_b13_01_003749a4_tmp, object2->ptr_0)) - offset)))) + cursor;
    cursor = (void *) ((__INTPTR_TYPE__) (scan_ptr - (((u8 *) GT_LOAD_P(LocalView_p2r9s_b13_01_003749a4_tmp, object2->ptr_0)) - offset)));
  }
  else
  {
    if ((value & 0x1000) == 0)
    {
      object_ptr = (void *) ((__INTPTR_TYPE__) (*state)(object2->u32_1c, 0, 1));
      if (object_ptr == ((void *) ((__INTPTR_TYPE__) (-1))))
        goto label_2;
      value = object2->u16_c;
    }
    else
    {
      object_ptr = (void *) GT_LOAD_P(void, object2->voidptr_50);
    }
    cursor = (void *) GT_LOAD_P(u8, object2->ptr_4);
    temp_ptr = (void *) GT_LOAD_P(void, object2->voidptr_30);
    scan_ptr = (u8 *) ((__INTPTR_TYPE__) (((u8 *) object_ptr) - ((u8 *) cursor)));
    if (temp_ptr == 0)
      goto label_5;
    object_ptr = (void *) GT_LOAD_P(void, object2->voidptr_3c);
    scan_ptr = (u8 *) ((__INTPTR_TYPE__) (scan_ptr - ((u8 *) object_ptr)));
    label_4:
    offset = object2->u32_10;

    object_ptr = (LocalView_p2r9s_b13_01_003749a4_tmp *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) ((void *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) GT_LOAD_P(void, object2->voidptr_38))) - offset))))) + ((u32) ((__UINTPTR_TYPE__) object_ptr))));
    cursor = (void *) ((__INTPTR_TYPE__) ((((u32) ((__UINTPTR_TYPE__) cursor)) + ((u32) ((__UINTPTR_TYPE__) scan_ptr))) - (object2->u32_38 - offset)));
  }
  if ((value & 0x2000) == 0)
  {
    if (call_ptr < cursor)
    {
      object_ptr = (void *) GT_LOAD_P(void, object2->voidptr_4c);
    }
    else
    {
      if (((u32) ((__UINTPTR_TYPE__) call_ptr)) < ((u32) (((u32) ((__UINTPTR_TYPE__) ((void *) object_ptr))) + ((u32) ((__UINTPTR_TYPE__) cursor)))))
      {
        GT_STORE_P(object2->ptr_0 , (LocalView_p2r9s_b13_01_003749a4_tmp *) ((__INTPTR_TYPE__) (offset + (((u8 *) call_ptr) - ((u8 *) cursor)))));
        GT_STORE_P(object2->ptr_4 , (void *) ((__INTPTR_TYPE__) (((s32) ((__INTPTR_TYPE__) ((void *) object_ptr))) - (((u8 *) call_ptr) - ((u8 *) cursor)))));
        if (temp_ptr != 0)
        {
          if (temp_ptr == (((void *) object2) + 0x40))
          {
            object2->u32_30 = 0;
          }
          else
          {
            aux_ptr = (void *) FUN_003756c4();
            FUN_003314a4(aux_ptr, object2->u32_30);
            value = object2->u16_c;
            object2->u32_30 = 0;
          }
        }
        object2->u16_c = value & 0xffdf;
        return 0;
      }
      object_ptr = (void *) GT_LOAD_P(void, object2->voidptr_4c);
    }
  }
  else
  {
    object_ptr = (void *) GT_LOAD_P(void, object2->voidptr_4c);
  }
  cursor = (void *) ((__INTPTR_TYPE__) (*state)(object2->u32_1c, ((u32) ((__UINTPTR_TYPE__) call_ptr)) & (-((s32) ((__INTPTR_TYPE__) object_ptr))), 0));
  if (((u32) ((__UINTPTR_TYPE__) cursor)) != (-1))
  {
    GT_STORE_P(object2->ptr_4 , 0);
    GT_STORE_P(object2->voidptr_0 , (void *) GT_LOAD_P(void, object2->voidptr_10));
    if (((void *) GT_LOAD_P(void, object2->voidptr_30)) != 0)
    {
      if (((void *) GT_LOAD_P(void, object2->voidptr_30)) == (((void *) object2) + 0x40))
      {
        object2->u32_30 = 0;
      }
      else
      {
        aux_ptr = (void *) FUN_003756c4();
        FUN_003314a4(aux_ptr, object2->u32_30);
        object2->u32_30 = 0;
      }
    }
    call_ptr = (void *) ((__INTPTR_TYPE__) (((s32) ((__INTPTR_TYPE__) call_ptr)) - (((u32) ((__UINTPTR_TYPE__) call_ptr)) & (-((s32) ((__INTPTR_TYPE__) object_ptr))))));
    object2->u16_c = object2->u16_c & 0xffdf;
    if (call_ptr == 0)
    {
      return 0;
    }
    object_ptr = (void *) FUN_003770cc(object2);
    if ((object_ptr == 0) && (call_ptr <= ((void *) GT_LOAD_P(u8, object2->ptr_4))))
    {
      GT_STORE_P(object2->ptr_4 , (void *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) GT_LOAD_P(u8, object2->ptr_4))) - ((s32) ((__INTPTR_TYPE__) call_ptr)))));
      GT_STORE_P(object2->ptr_0 , (LocalView_p2r9s_b13_01_003749a4_tmp *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) GT_LOAD_P(LocalView_p2r9s_b13_01_003749a4_tmp, object2->ptr_0))) + ((u32) ((__UINTPTR_TYPE__) call_ptr)))));
      return 0;
    }
  }
  label_2:
  object_ptr = (void *) FUN_91c7_0037407c(object2);

  if (object_ptr == 0)
  {
    object_ptr = (void *) ((__INTPTR_TYPE__) (*state)(object2->u32_1c, value3, value4));
    aux_ptr = (void *) ((__INTPTR_TYPE__) 0xffffffff);
    if (((u32) ((__UINTPTR_TYPE__) object_ptr)) != (-1))
    {
      if (((void *) GT_LOAD_P(void, object2->voidptr_30)) != 0)
      {
        if (((void *) GT_LOAD_P(void, object2->voidptr_30)) == (((void *) object2) + 0x40))
        {
          object2->u32_30 = 0;
        }
        else
        {
          aux_ptr = (void *) FUN_003756c4();
          FUN_003314a4(aux_ptr, object2->u32_30);
          object2->u32_30 = 0;
        }
      }
      aux_ptr = 0;
      object2->u16_c = object2->u16_c & 0xffdf;
      GT_STORE_P(object2->voidptr_0 , (void *) GT_LOAD_P(void, object2->voidptr_10));
      GT_STORE_P(object2->ptr_4 , 0);
    }
  }
  else
  {
    aux_ptr = (void *) ((__INTPTR_TYPE__) 0xffffffff);
  }
  return (u32) ((__UINTPTR_TYPE__) aux_ptr);
}
