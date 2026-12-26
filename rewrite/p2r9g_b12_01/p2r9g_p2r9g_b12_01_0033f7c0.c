/* GT PSP EBOOT 0x0033f7c0 - leaf helper */
#include "p2r9g_b12_01.h"
void p2r9g_p2r9g_b12_01_0033f7c0(Arg0Object_33ad23 *object)
{
  Frame_0033f7c0 frame;
  s8 *aux_ptr;
  s16 state;
  u16 result;
  u32 call_result;
  LocalView_p2r9g_b12_01_0033f7c0_tmp2 *object_ptr;
  s32 status;
  LocalView_p2r9g_b12_01_0033f7c0_ptr2 *item_ptr;
  u64 out_value;
  call_result = GT_LOAD_FN(Vcall_0033f7c0_1, GT_LOAD_P(Vtable_0033f7c0_object, object->ptr_0)->ptr_90)(object);
  object_ptr = (void *) thunk_FUN_f2d4_0033ae8c(((void *) object) + 0x8dc, call_result);
  if (object_ptr == 0)
  {
    GT_LOAD_FN(Vcall_0033f7c0_2, GT_LOAD_P(Vtable_0033f7c0_object, object->ptr_0)->ptr_40)(object);
    return;
  }
  object_ptr->u8_4 = 1;
  if (object->s32_8d4 == 0)
  {
    (void) object_ptr;
  }
  else
  {
    object_ptr = 0;
    item_ptr = ((void *) object) + 0x454;
    if (((s8) object->u8_854) == '\0')
    {
      do
      {
        object_ptr = ((void *) object_ptr) + 1;
        if (((void *) object_ptr) == GT_LOAD_P(void, object->voidptr_8d4))
        {
          (void) object_ptr;
          goto label_1;
        }
        aux_ptr = (void *) (((u8 *) item_ptr) + 0x401);
        item_ptr = (LocalView_p2r9g_b12_01_0033f7c0_ptr2 *) (((u8 *) item_ptr) + 1);
      }
      while ((*aux_ptr) == '\0');
      if (((s32) ((__UINTPTR_TYPE__) object_ptr)) < 0)
      {
        (void) object_ptr;
        goto label_1;
      }
      object_ptr = (LocalView_p2r9g_b12_01_0033f7c0_tmp2 *) ((__INTPTR_TYPE__) (((s32) ((__INTPTR_TYPE__) object_ptr)) * 4));
    }
    else
    {
      object_ptr = 0;
    }
    item_ptr = (void *) (GT_LOAD_P(s32, *((GT_PTR32(s32) *) (((void *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((void *) object_ptr) + (u32) (__UINTPTR_TYPE__) (((void *) object) + 0x454)))))));
    if (item_ptr == 0)
    {
      (void) object_ptr;
    }
    else
    {
      object_ptr = (void *) GT_LOAD_P(void, *((GT_PTR32(void) *) (void *) item_ptr));
      while (1)
      {
        if (object_ptr == 0)
        {
          item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b12_01_0033f7c0_ptr2, item_ptr->ptr_8);
        }
        else
        {
          if ((object_ptr->s8_8 != '\0') && ((state = object_ptr->s16_16, status = GT_LOAD_FN(Vcall_0033f7c0_1, GT_LOAD_P(Vtable_0033f7c0_object, object->ptr_0)->ptr_90)(object), state != status)))
          {
            result = GT_LOAD_FN(Vcall_0033f7c0_1, GT_LOAD_P(Vtable_0033f7c0_object, object->ptr_0)->ptr_90)(object);
            object_ptr->u16_16 = result;
          }
          item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b12_01_0033f7c0_ptr2, item_ptr->ptr_8);
        }
        if (item_ptr == 0)
          break;
        object_ptr = (void *) GT_LOAD_P(void, *((GT_PTR32(void) *) (void *) item_ptr));
      }

      (void) object_ptr;
    }
  }
  label_1:
  frame.slot_30 = 0;

  frame.slot_2c = 0;
  frame.slot_28 = 0;
  result = GT_LOAD_FN(Vcall_0033f7c0_1, GT_LOAD_P(Vtable_0033f7c0_object, object->ptr_0)->ptr_90)(object);
  frame.slot_28 = (((u32) ((u16) result)) << 16) | ((u16) frame.slot_28);
  object_ptr = (void *) FUN_07b6_0033ea90(object, 0x4e23, &frame.slot_30, 0xc, 1, 1, 0, 0);
  if (object_ptr != 0)
  {
    out_value = GT_LOAD_FN(Vcall_0033f7c0_3, GT_LOAD_P(Vtable_0033f7c0_object, object->ptr_0)->ptr_8c)(object, 0);
    item_ptr = (void *) thunk_FUN_91c7_0033b3c8(((void *) object) + 0x8dc);
    if (item_ptr != 0)
    {
      object_ptr = (void *) GT_LOAD_P(void, *((GT_PTR32(void) *) (void *) item_ptr));
      while (1)
      {
        if (object_ptr == 0)
        {
          item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b12_01_0033f7c0_ptr2, item_ptr->ptr_8);
        }
        else
        {
          object_ptr->u64_30 = out_value;
          item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b12_01_0033f7c0_ptr2, item_ptr->ptr_8);
        }
        if (item_ptr == 0)
          break;
        object_ptr = (void *) GT_LOAD_P(void, *((GT_PTR32(void) *) (void *) item_ptr));
      }

    }
  }
  return;
}
