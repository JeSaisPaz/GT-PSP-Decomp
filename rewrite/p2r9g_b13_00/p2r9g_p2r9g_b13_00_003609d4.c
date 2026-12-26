/* GT PSP EBOOT 0x003609d4 - leaf helper */
#include "p2r9g_b13_00.h"
LocalView_p2r9g_b13_00_003609d4_ptr4 *p2r9g_p2r9g_b13_00_003609d4(Arg0Object_dd8ebb *object, u8 *value2)
{
  Frame_003609d4 frame;
  u8 word;
  u32 state;
  u32 status;
  LocalView_p2r9g_b13_00_003609d4_ptr *object_ptr;
  LocalView_p2r9g_b13_00_003609d4_tmp3 *item_ptr;
  u8 *aux_ptr;
  u8 *temp_ptr;
  LocalView_p2r9g_b13_00_003609d4_ptr4 *node_ptr;
  u8 *object_bytes = (u8 *) object;
  if (value2 == ((void *) ((__INTPTR_TYPE__) 1)))
  {
    node_ptr = (void *) FUN_00452cb4(object);
    return node_ptr;
  }
  object->s32_4 = 0;
  FUN_00451fdc(frame.slot_30, object, 1);
  if ((frame.slot_30[0] == '\0') || (((s32) (((u32) ((__UINTPTR_TYPE__) value2)))) < 1))
  {
    return (void *) object;
  }
  node_ptr = (void *) (GT_LOAD_P(s32, *((GT_PTR32(s32) *) ((object_bytes + (*((s32 *) (((u8 *) GT_LOAD_P(LocalView_p2r9g_b13_00_003609d4_tmp3, object->ptr_0)) + (-0xc))))) + 0x78))));
  if (((void *) GT_LOAD_P(LocalView_p2r9g_b13_00_NestedView_003609d4_1, node_ptr->ptr_8)) < ((void *) GT_LOAD_P(void, node_ptr->voidptr_c)))
  {
    status = (u32) GT_LOAD_P(LocalView_p2r9g_b13_00_NestedView_003609d4_1, node_ptr->ptr_8)->u8_0;
  }
  else
  {
    status = GT_LOAD_FN(Vcall_003609d4_1, GT_LOAD_P(Vtable_003609d4_ptr4, node_ptr->ptr_0)->ptr_24)(node_ptr);
  }
  item_ptr = (void *) GT_LOAD_P(void, object->voidptr_4);
  word = 0;
  do
  {
    while (1)
    {
      while (1)
      {
        while ((((void *) value2) <= ((void *) item_ptr)) || (status == 0xffffffff))
        {
          if ((value2 != ((void *) ((__INTPTR_TYPE__) 0x7fffffff))) || ((item_ptr = (LocalView_p2r9g_b13_00_003609d4_tmp3 *) ((__INTPTR_TYPE__) (-0x80000000)), status == 0xffffffff)))
          {
            if (word)
            {
              object->s32_4 = 0x7fffffff;
            }
            if (status == 0xffffffff)
            {
              item_ptr = (LocalView_p2r9g_b13_00_003609d4_tmp3 *) (object_bytes + (*((s32 *) (((u8 *) GT_LOAD_P(LocalView_p2r9g_b13_00_003609d4_tmp3, object->ptr_0)) + (-0xc)))));
              fn_str_basic_ios_clear_00450cfc(item_ptr, item_ptr->u32_14 | 2);
              return (void *) object;
            }
            return (void *) object;
          }
          word = 1;
          object->s32_4 = -0x80000000;
        }

        temp_ptr = (void *) GT_LOAD_P(void, node_ptr->voidptr_c);
        aux_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b13_00_NestedView_003609d4_1, node_ptr->ptr_8);
        frame.slot_2c = value2 - ((u8 *) item_ptr);
        GT_STORE_P(frame.slot_28[0] , (LocalView_p2r9g_b13_00_003609d4_ptr *) ((__INTPTR_TYPE__) (temp_ptr - aux_ptr)));
        object_ptr = (void *) frame.slot_28;
        if ((value2 - ((u8 *) item_ptr)) < (temp_ptr - aux_ptr))
        {
          object_ptr = (void *) (&frame.slot_2c);
        }
        item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b13_00_003609d4_tmp3, object_ptr->ptr_0);
        if (((s32) (((u32) ((__UINTPTR_TYPE__) item_ptr)))) < 2)
          break;
        aux_ptr = ((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) aux_ptr + (u32) (__UINTPTR_TYPE__) item_ptr));
        item_ptr = (LocalView_p2r9g_b13_00_003609d4_tmp3 *) (((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((u8 *) item_ptr) + (u32) (__UINTPTR_TYPE__) (GT_LOAD_P(void, object->voidptr_4)))));
        GT_STORE_P(node_ptr->ptr_8 , (void *) aux_ptr);
        GT_STORE_P(object->ptr_4 , (void *) ((void *) item_ptr));
        if (aux_ptr < temp_ptr)
        {
          status = (u32) (*aux_ptr);
        }
        else
        {
          status = GT_LOAD_FN(Vcall_003609d4_1, GT_LOAD_P(Vtable_003609d4_ptr4, node_ptr->ptr_0)->ptr_24)(node_ptr);
          item_ptr = (void *) GT_LOAD_P(void, object->voidptr_4);
        }
      }

      object->s32_4 = object->s32_4 + 1;
      if (aux_ptr < temp_ptr)
      {
        state = (u32) (*aux_ptr);
        GT_STORE_P(node_ptr->ptr_8 , (void *) (aux_ptr + 1));
      }
      else
      {
        state = GT_LOAD_FN(Vcall_003609d4_1, GT_LOAD_P(Vtable_003609d4_ptr4, node_ptr->ptr_0)->ptr_28)(node_ptr);
      }
      status = 0xffffffff;
      if (state != 0xffffffff)
        break;
      label_1:
      item_ptr = (void *) GT_LOAD_P(void, object->voidptr_4);

    }

    if (((void *) GT_LOAD_P(LocalView_p2r9g_b13_00_NestedView_003609d4_1, node_ptr->ptr_8)) < ((void *) GT_LOAD_P(void, node_ptr->voidptr_c)))
    {
      status = (u32) GT_LOAD_P(LocalView_p2r9g_b13_00_NestedView_003609d4_1, node_ptr->ptr_8)->u8_0;
      goto label_1;
    }
    status = GT_LOAD_FN(Vcall_003609d4_1, GT_LOAD_P(Vtable_003609d4_ptr4, node_ptr->ptr_0)->ptr_24)(node_ptr);
    item_ptr = (void *) GT_LOAD_P(void, object->voidptr_4);
  }
  while (1);
}
