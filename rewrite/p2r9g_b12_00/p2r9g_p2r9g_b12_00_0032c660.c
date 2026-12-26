/* GT PSP EBOOT 0x0032c660 - leaf helper */
#include "p2r9g_b12_00.h"
u32 p2r9g_p2r9g_b12_00_0032c660(Arg0Object_5581ad *value, u32 value2, u32 value3, u32 value4, void *value5, s32 value6, u32 value7, s8 value8, s8 value9, u8 *object10)
{
  Frame_0032c660 frame;
  s32 *aux_ptr;
  u8 word;
  u8 data_word;
  u32 field_value;
  LocalView_p2r9g_b12_00_0032c660_tmp2 *object_ptr;
  LocalView_p2r9g_b12_00_0032c660_ptr2 *item_ptr;
  u32 result;
  s32 offset;
  u8 *value_bytes = (u8 *) value;
  (void) value2;
  if (value->s32_c < 0)
  {
    label_1:
    result = 0;

  }
  else
  {
    result = 0;
    frame.slot_58 = 0;
    frame.slot_54 = 0;
    frame.slot_4c = value4;
    if ((value3 & 1) == 0)
    {
      frame.slot_50 = value3;
      if (value->u8_5 == '\0')
      {
        frame.slot_50 = value->u32_a8;
        frame.slot_4c = value->u32_ac;
        frame.slot_58 = value3;
        frame.slot_54 = value4;
      }
    }
    else
    {
      frame.slot_50 = value3 & 0xfffffffe;
      result = 0xffffffff;
      frame.slot_58 = 0xffffffff;
      frame.slot_54 = 0xffffffff;
    }
    frame.slot_48 = value7;
    if (value9 == '\0')
    {
      word = value6 < 0x401;
      data_word = value8 != '\0';
      object_ptr = (void *) FUN_0032b704(value, result, frame.slot_50, frame.slot_4c);
      field_value = frame.slot_58;
      if (object_ptr != 0)
      {
        if (data_word && word)
        {
          result = FUN_0032c538(value, 0, frame.slot_50, frame.slot_4c, value5, value6, frame.slot_48);
          return result;
        }
        return 0;
      }
      object_ptr = (LocalView_p2r9g_b12_00_0032c660_tmp2 *) ((__INTPTR_TYPE__) (((u8 *) __builtin_alloca((value6 + 0x2aU) & 0xfffffff0) - (u8 *) frame.slot_5c)));
      *((u32 *) (((u8 *) (((void *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((void *) object_ptr) + (u32) (__UINTPTR_TYPE__) (frame.slot_5c))))) + (-4))) = frame.slot_48;
      result = frame.slot_54;
      *((u32 *) (((void *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((void *) object_ptr) + (u32) (__UINTPTR_TYPE__) (frame.slot_5c))))) = field_value;
      *((u32 *) (((u8 *) (((void *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((void *) object_ptr) + (u32) (__UINTPTR_TYPE__) (frame.slot_5c))))) + 4)) = result;
      frame.slot_60 = frame.slot_50;
      frame.slot_5c[0] = (u16) frame.slot_4c;
      FUN_33d3_00375a88(((u8 *) (((void *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((void *) object_ptr) + (u32) (__UINTPTR_TYPE__) (frame.slot_5c))))) + 8, value5, value6);
      object_ptr = (void *) sceNetAdhocMatchingSendData_00476ec0(value->u32_c, &frame.slot_60, value6 + 0xc, ((u8 *) (((void *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((void *) object_ptr) + (u32) (__UINTPTR_TYPE__) (frame.slot_5c))))) + (-4));
      if ((-1) < ((s32) ((__INTPTR_TYPE__) object_ptr)))
      {
        if (data_word && word)
        {
          FUN_003304e0(((void *) value) + 0x8fc);
        }
        item_ptr = (void *) (value_bytes + 0x95b8);
        offset = 0;
        object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b12_00_0032c660_tmp2, item_ptr->ptr_0);
        while (aux_ptr = (void *) (((u8 *) item_ptr) + 4), item_ptr = (LocalView_p2r9g_b12_00_0032c660_ptr2 *) (((u8 *) item_ptr) + 8), (object_ptr != 0) || ((*aux_ptr) != 0))
        {
          offset = offset + 1;
          if (offset == 0x10)
            goto label_2;
          object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b12_00_0032c660_tmp2, item_ptr->ptr_0);
        }

        object_ptr = (LocalView_p2r9g_b12_00_0032c660_tmp2 *) (value_bytes + (offset * 8));
        object_ptr->u32_95b8 = frame.slot_50;
        object_ptr->u32_95bc = frame.slot_4c;
        label_2:
        if (data_word && word)
        {
          FUN_0033057c((Arg0Object_5581ad *) (value_bytes + 0x8fc));
          return 1;
        }

        return 1;
      }
      if (object_ptr != ((void *) ((__INTPTR_TYPE__) (-0x7fbef7e8))))
      {
        return 0;
      }
      if ((!data_word) || (!word))
      {
        if (object10 != 0)
        {
          *object10 = 1;
          return 0;
        }
        goto label_1;
      }
    }
    else
      if (0x400 < value6)
    {
      return 0;
    }
    result = FUN_0032c538(value, 0, frame.slot_50, frame.slot_4c, value5, value6, frame.slot_48);
  }
  return result;
}
