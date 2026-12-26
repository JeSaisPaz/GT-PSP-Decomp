/* GT PSP EBOOT 0x0033ea90 - leaf helper */
#include "p2_b12_01.h"
u32 gen_p2_b12_01_0033ea90(Arg0Object_4aca2d *object, s32 value2, u8 *object3, u32 value4, s8 value5, u8 value6, s32 value7, s32 value8)
{
  Frame_0033ea90 frame;
  u8 state;
  u16 status;
  s32 mode;
  u32 result;
  u32 flag;
  LocalView_p2_b12_01_0033ea90_ptr *object_ptr;
  LocalView_p2_b12_01_0033ea90_ptr2 *item_ptr;
  mode = GT_LOAD_FN(Vcall_0033ea90_2, GT_LOAD_P(Vtable_0033ea90_object, object->ptr_0)->ptr_a4)(object, gt_ptr_from_u32(value2), object3, value4, value5);
  result = 0;
  if (mode != 0)
  {
    state = *object3;
    mode = GT_LOAD_FN(Vcall_0033ea90_3, GT_LOAD_P(Vtable_0033ea90_object, object->ptr_0)->ptr_a0)(object);
    if (mode == 0)
    {
      if (state != '\0')
      {
        if (value5 != '\0')
        {
          GT_LOAD_FN(Vcall_0033ea90_1, GT_LOAD_P(Vtable_0033ea90_obj1, ((LocalView_p2_b12_01_0033ea90_obj1 *) GT_LOAD_P(void, object->voidptr_b0))->ptr_0)->ptr_98)(GT_LOAD_P(void, object->voidptr_b0), value2, object3, value4);
        }
        result = FUN_0033e9d0(object, value2, object3, value4, 1);
        return result;
      }
      (void) mode;
    }
    else
    {
      *object3 = '\0';
      (void) mode;
    }
    frame.slot_3c = 0;
    frame.slot_40 = 0;
    flag = GT_LOAD_FN(Vcall_0033ea90_4, GT_LOAD_P(Vtable_0033ea90_object, object->ptr_0)->ptr_90)(object);
    FUN_003304e0(((void *) object) + 0x12c);
    object_ptr = FUN_0033b360(((void *) object) + 0x8dc);
    if (object_ptr != 0)
    {
      frame.slot_40 = 0;
      frame.slot_3c = 0;
      item_ptr = GT_LOAD_P(LocalView_p2_b12_01_0033ea90_ptr2, object_ptr->ptr_0);
      do
      {
        if (item_ptr->s32_38 == value7)
        {
          if (item_ptr->s32_3c != value8)
          {
            status = item_ptr->u16_0;
            goto label_1;
          }
          object_ptr = GT_LOAD_P(LocalView_p2_b12_01_0033ea90_ptr, object_ptr->ptr_8);
        }
        else
        {
          status = item_ptr->u16_0;
          label_1:
          if (flag == status)
          {
            if (value5 == '\0')
            {
              object_ptr = GT_LOAD_P(LocalView_p2_b12_01_0033ea90_ptr, object_ptr->ptr_8);
            }
            else
            {
              frame.slot_40 = frame.slot_40 + 1;
              GT_LOAD_FN(Vcall_0033ea90_1, GT_LOAD_P(Vtable_0033ea90_obj1, ((LocalView_p2_b12_01_0033ea90_obj1 *) GT_LOAD_P(void, object->voidptr_b0))->ptr_0)->ptr_98)(GT_LOAD_P(void, object->voidptr_b0), value2, object3, value4);
              object_ptr = GT_LOAD_P(LocalView_p2_b12_01_0033ea90_ptr, object_ptr->ptr_8);
            }
          }
          else
          {
            if (object->s32_944 == 0)
            {
              if (item_ptr->s32_28 != 4)
              {
                object_ptr = GT_LOAD_P(LocalView_p2_b12_01_0033ea90_ptr, object_ptr->ptr_8);
                goto label_2;
              }
              state = item_ptr->s8_5;
            }
            else
            {
              state = item_ptr->s8_5;
            }
            if ((state != '\0') || ((((value2 != 0x4e27) && (value2 != 6)) && (value2 != 0x4e28)) && (((value2 != 0x4e29) && (value2 != 7)) && ((value2 != 0x2715) && (value2 != 0x4e2a)))))
            {
              mode = FUN_716e_0033c950(object, item_ptr, value2, object3, value4, value6);
              if (mode == 0)
              {
                frame.slot_3c = frame.slot_3c + 1;
              }
              else
              {
                frame.slot_40 = frame.slot_40 + 1;
              }
            }
            object_ptr = GT_LOAD_P(LocalView_p2_b12_01_0033ea90_ptr, object_ptr->ptr_8);
          }

        }
        label_2:
        if (object_ptr == 0)
          break;

        item_ptr = GT_LOAD_P(LocalView_p2_b12_01_0033ea90_ptr2, object_ptr->ptr_0);
      }
      while (1);
    }
    FUN_0033057c(((void *) object) + 0x12c);
    if (frame.slot_3c == 0)
    {
      result = 1;
      if (frame.slot_40 < 1)
      {
        if ((value7 == 0) && (value8 == 0))
        {
          result = 0;
        }
        else
        {
          result = 1;
        }
      }
    }
    else
    {
      result = 0;
    }
  }
  return result;
}
