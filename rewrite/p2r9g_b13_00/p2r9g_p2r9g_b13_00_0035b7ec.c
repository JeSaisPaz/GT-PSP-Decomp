/* GT PSP EBOOT 0x0035b7ec - leaf helper */
#include "p2r9g_b13_00.h"
Arg1Object_312eb1 *p2r9g_p2r9g_b13_00_0035b7ec(Arg1Object_312eb1 *object, Arg1Object_312eb1 *object2, u8 value3)
{
  Frame_0035b7ec frame;
  LocalView_p2r9g_b13_00_0035b7ec_tmp *object_ptr;
  Arg1Object_312eb1 *item_ptr;
  u8 *aux_ptr;
  u32 offset;
  u8 *temp_ptr;
  u32 state;
  LocalView_p2r9g_b13_00_0035b7ec_ptr3 *node_ptr;
  void *cursor;
  FUN_00451fdc(frame.slot_50, object, 1);
  if (frame.slot_50[0] == '\0')
  {
    offset = 4;
  }
  else
  {
    FUN_00470b68(object2, 0, *((u32 *) (((u8 *) GT_LOAD_P(LocalView_p2r9g_b13_00_0035b7ec_tmp, object2->ptr_0)) + (-0xc))), 0);
    node_ptr = (void *) (GT_LOAD_P(s32, *((GT_PTR32(s32) *) ((((u8 *) object) + (*((s32 *) (((u8 *) GT_LOAD_P(LocalView_p2r9g_b13_00_0035b7ec_tmp, object->ptr_0)) + (-0xc))))) + 0x78))));
    if (((void *) GT_LOAD_P(LocalView_p2r9g_b13_00_0035b7ec_tmp, node_ptr->ptr_8)) < ((void *) ((void *) GT_LOAD_P(u8, node_ptr->ptr_c))))
    {
      state = (u32) GT_LOAD_P(LocalView_p2r9g_b13_00_0035b7ec_tmp, node_ptr->ptr_8)->u8_0;
    }
    else
    {
      state = GT_LOAD_FN(Vcall_0035b7ec_1, GT_LOAD_P(Vtable_0035b7ec_ptr3, node_ptr->ptr_0)->ptr_24)(node_ptr);
    }
    cursor = 0;
    frame.slot_40 = gen_u8_004d7e28;
    do
    {
      offset = 2;
      if (state == 0xffffffff)
        goto label_1;
      if (value3 == state)
        goto label_2;
      GT_STORE_P(frame.slot_48[0] , (Arg1Object_312eb1 *) ((__INTPTR_TYPE__) (((u8 *) GT_LOAD_P(u8, node_ptr->ptr_c)) - ((u8 *) GT_LOAD_P(LocalView_p2r9g_b13_00_0035b7ec_tmp, node_ptr->ptr_8)))));
      frame.slot_4c = 0x3ffffffc - ((s32) ((__INTPTR_TYPE__) cursor));
      item_ptr = (void *) frame.slot_48;
      if ((0x3ffffffc - ((s32) ((__INTPTR_TYPE__) cursor))) < ((u32) ((__UINTPTR_TYPE__) GT_LOAD_P(Arg1Object_312eb1, frame.slot_48[0]))))
      {
        item_ptr = (void *) (&frame.slot_4c);
      }
      object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b13_00_0035b7ec_tmp, item_ptr->ptr_0);
      if (((s32) (((u32) ((__UINTPTR_TYPE__) object_ptr)))) < 2)
      {
        object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b13_00_0035b7ec_tmp, object2->ptr_0);
        offset = (*((s32 *) (((void *) object_ptr) + (-12)))) + 1;
        if (((*((u32 *) (((void *) object_ptr) + (-8)))) < offset) || (0 < (*((s32 *) (((void *) object_ptr) + (-4))))))
        {
          FUN_00471840(object2, offset);
          object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b13_00_0035b7ec_tmp, object2->ptr_0);
          aux_ptr = GT_LOAD_P(void, *((GT_PTR32(void) *) (((void *) object_ptr) + (-12))));
        }
        else
        {
          aux_ptr = GT_LOAD_P(void, *((GT_PTR32(void) *) (((void *) object_ptr) + (-12))));
        }
        *((s8 *) (((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((u8 *) object_ptr) + (u32) (__UINTPTR_TYPE__) aux_ptr)))) = (s8) state;
        object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b13_00_0035b7ec_tmp, object2->ptr_0);
        *((u32 *) (((u8 *) object_ptr) + (-4))) = 0;
        *((u32 *) (((u8 *) object_ptr) + (-0xc))) = offset;
        *(((u8 *) object_ptr) + offset) = frame.slot_40;
        temp_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b13_00_0035b7ec_tmp, node_ptr->ptr_8);
        cursor = cursor + 1;
        if (temp_ptr < GT_LOAD_P(u8, node_ptr->ptr_c))
        {
          offset = (u32) (*temp_ptr);
          GT_STORE_P(node_ptr->ptr_8 , (void *) (temp_ptr + 1));
        }
        else
        {
          offset = GT_LOAD_FN(Vcall_0035b7ec_1, GT_LOAD_P(Vtable_0035b7ec_ptr3, node_ptr->ptr_0)->ptr_28)(node_ptr);
        }
        state = 0xffffffff;
        if (offset != 0xffffffff)
        {
          if (((void *) GT_LOAD_P(LocalView_p2r9g_b13_00_0035b7ec_tmp, node_ptr->ptr_8)) < ((void *) ((void *) GT_LOAD_P(u8, node_ptr->ptr_c))))
          {
            state = (u32) GT_LOAD_P(LocalView_p2r9g_b13_00_0035b7ec_tmp, node_ptr->ptr_8)->u8_0;
          }
          else
          {
            state = GT_LOAD_FN(Vcall_0035b7ec_1, GT_LOAD_P(Vtable_0035b7ec_ptr3, node_ptr->ptr_0)->ptr_24)(node_ptr);
          }
        }
      }
      else
      {
        aux_ptr = (void *) FUN_00375998(GT_LOAD_P(LocalView_p2r9g_b13_00_0035b7ec_tmp, node_ptr->ptr_8), (s32) ((s8) value3), gt_u32_from_ptr(object_ptr));
        if (aux_ptr != 0)
        {
          object_ptr = (LocalView_p2r9g_b13_00_0035b7ec_tmp *) ((__INTPTR_TYPE__) (((u8 *) aux_ptr) - ((u8 *) GT_LOAD_P(LocalView_p2r9g_b13_00_0035b7ec_tmp, node_ptr->ptr_8))));
        }
        fn_str_basic_string_append_00471af8(object2, GT_LOAD_P(LocalView_p2r9g_b13_00_0035b7ec_tmp, node_ptr->ptr_8), object_ptr);
        cursor = ((u32) ((__UINTPTR_TYPE__) object_ptr)) + cursor;
        temp_ptr = (u8 *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) GT_LOAD_P(LocalView_p2r9g_b13_00_0035b7ec_tmp, node_ptr->ptr_8))) + ((u32) ((__UINTPTR_TYPE__) object_ptr))));
        GT_STORE_P(node_ptr->ptr_8 , (void *) temp_ptr);
        if (temp_ptr < GT_LOAD_P(u8, node_ptr->ptr_c))
        {
          state = (u32) (*temp_ptr);
        }
        else
        {
          state = GT_LOAD_FN(Vcall_0035b7ec_1, GT_LOAD_P(Vtable_0035b7ec_ptr3, node_ptr->ptr_0)->ptr_24)(node_ptr);
        }
      }
    }
    while (((u32) ((__UINTPTR_TYPE__) cursor)) < 0x3ffffffc);
    offset = 2;
    if ((state != 0xffffffff) && ((offset = 4, value3 == state)))
    {
      label_2:
      cursor = cursor + 1;

      if (((void *) GT_LOAD_P(LocalView_p2r9g_b13_00_0035b7ec_tmp, node_ptr->ptr_8)) < ((void *) GT_LOAD_P(u8, node_ptr->ptr_c)))
      {
        offset = 0;
        GT_STORE_P(node_ptr->ptr_8 , (void *) ((LocalView_p2r9g_b13_00_NestedView_0035b7ec_1 *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) GT_LOAD_P(LocalView_p2r9g_b13_00_0035b7ec_tmp, node_ptr->ptr_8))) + 1))));
      }
      else
      {
        GT_LOAD_FN(Vcall_0035b7ec_1, GT_LOAD_P(Vtable_0035b7ec_ptr3, node_ptr->ptr_0)->ptr_28)(node_ptr);
        offset = 0;
      }
    }
    label_1:
    if (cursor != 0)
    {
      if (offset == 0)
      {
        return object;
      }
      object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b13_00_0035b7ec_tmp, object->ptr_0);
      goto label_3;
    }

    offset = offset | 4;
  }
  object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b13_00_0035b7ec_tmp, object->ptr_0);
  label_3:
  object_ptr = (LocalView_p2r9g_b13_00_0035b7ec_tmp *) ((__INTPTR_TYPE__) (((s32) ((__INTPTR_TYPE__) object)) + (*((s32 *) ((LocalView_p2r9g_b13_00_0035b7ec_tmp *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) object_ptr)) + (-0xc))))))));

  fn_str_basic_ios_clear_00450cfc(object_ptr, object_ptr->u32_14 | offset);
  return object;
}
