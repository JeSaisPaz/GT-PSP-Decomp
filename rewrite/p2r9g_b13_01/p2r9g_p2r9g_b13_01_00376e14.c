/* GT PSP EBOOT 0x00376e14 - leaf helper */
#include "p2r9g_b13_01.h"
void p2r9g_p2r9g_b13_01_00376e14(Arg0Object_ad9084 *object)
{
  s32 *aux_ptr;
  LocalView_p2r9g_b13_01_00376e14_ptr2 *object_ptr;
  LocalView_p2r9g_b13_01_00376e14_ptr3 *item_ptr;
  LocalView_p2r9g_b13_01_00376e14_tmp *node_ptr;
  LocalView_p2r9g_b13_01_00376e14_tmp2 *record_ptr;
  void *cursor;
  if (GT_LOAD_P(void, gen_ptr_004dce60) != object)
  {
    node_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b13_01_00376e14_tmp, object->ptr_40);
    if (node_ptr != 0)
    {
      node_ptr->u32_4 = object->u32_44;
      node_ptr->s32_8 = 1 << (object->u32_44 & 0x1f);
      FUN_0037e318(object, node_ptr);
    }
    object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b13_01_00376e14_ptr2, object->ptr_48);
    if (object_ptr == 0)
    {
      object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b13_01_00376e14_ptr2, object->ptr_4c);
    }
    else
    {
      do
      {
        object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b13_01_00376e14_ptr2, object_ptr->ptr_0);
        FUN_0037e318(object, GT_LOAD_P(void, object->voidptr_40));
      }
      while (object_ptr != 0);
      object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b13_01_00376e14_ptr2, object->ptr_4c);
    }
    if (object_ptr == 0)
    {
      item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b13_01_00376e14_ptr3, object->ptr_148);
    }
    else
    {
      node_ptr = 0;
      aux_ptr = (void *) object_ptr;
      do
      {
        object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b13_01_00376e14_ptr2, object_ptr->ptr_0);
        if (object_ptr != 0)
        {
          do
          {
            object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b13_01_00376e14_ptr2, object_ptr->ptr_0);
            FUN_fixa0436c_003314a4(object, GT_LOAD_P(LocalView_p2r9g_b13_01_00376e14_ptr2, object->ptr_4c));
          }
          while (object_ptr != 0);
          aux_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b13_01_00376e14_ptr2, object->ptr_4c);
        }
        node_ptr = (void *) (&node_ptr->u32_4);
        object_ptr = ((void *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((void *) node_ptr) + (u32) (__UINTPTR_TYPE__) aux_ptr));
      }
      while (node_ptr != ((void *) ((__INTPTR_TYPE__) 0x3c)));
      FUN_6c6e_003314a4(object, aux_ptr);
      item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b13_01_00376e14_ptr3, object->ptr_148);
    }
    if (item_ptr == 0)
    {
      node_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b13_01_00376e14_tmp, object->ptr_54);
    }
    else
      if (item_ptr == (((void *) object) + 0x14c))
    {
      node_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b13_01_00376e14_tmp, object->ptr_54);
    }
    else
    {
      do
      {
        item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b13_01_00376e14_ptr3, item_ptr->ptr_0);
        FUN_fixa0436c_003314a4(object, GT_LOAD_P(LocalView_p2r9g_b13_01_00376e14_ptr2, object->ptr_4c));
      }
      while ((((void *) object) + 0x14c) != item_ptr);
      node_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b13_01_00376e14_tmp, object->ptr_54);
    }
    if (node_ptr == 0)
    {
      node_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b13_01_00376e14_tmp, object->ptr_38);
    }
    else
    {
      FUN_fixa0436c_003314a4(object, GT_LOAD_P(LocalView_p2r9g_b13_01_00376e14_ptr2, object->ptr_4c));
      node_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b13_01_00376e14_tmp, object->ptr_38);
    }
    if (node_ptr != 0)
    {
      item_ptr = ((void *) object) + 0x25c;
      GT_LOAD_FN(Vcall_00376e14_1, object->ptr_3c)(object);
      if (item_ptr == 0)
      {
        node_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b13_01_00376e14_tmp, object->ptr_25c);
      }
      else
      {
        node_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b13_01_00376e14_tmp, object->ptr_260);
        while (1)
        {
          record_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b13_01_00376e14_tmp2, item_ptr->ptr_8);
          if ((-1) < ((s32) ((__UINTPTR_TYPE__) (((void *) node_ptr) + (-1)))))
          {
            cursor = 0;
            do
            {
              cursor = cursor + 1;
              if (((record_ptr->u16_c & 0x80) != 0) && (record_ptr->s32_10 != 0))
              {
                FUN_003314a4(object, record_ptr->s32_10);
                record_ptr->u32_10 = 0;
              }
              record_ptr = (LocalView_p2r9g_b13_01_00376e14_tmp2 *) (((u8 *) record_ptr) + 0x5c);
            }
            while (node_ptr != cursor);
          }
          item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b13_01_00376e14_ptr3, item_ptr->ptr_0);
          if (item_ptr == 0)
            break;
          node_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b13_01_00376e14_tmp, item_ptr->ptr_4);
        }

        node_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b13_01_00376e14_tmp, object->ptr_25c);
      }
      if (node_ptr != 0)
      {
        FUN_00376dcc(object, node_ptr);
        return;
      }
    }
  }
  return;
}
