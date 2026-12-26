/* GT PSP EBOOT 0x00328b18 - leaf helper */
#include "p2r9g_b12_00.h"
void *p2r9g_p2r9g_b12_00_00328b18(Arg0Object_b7c220 *value, s32 value2, u32 value3)
{
  void *cursor;
  void *aux_ptr;
  LocalView_p2r9g_b12_00_00328b18_tmp3 *object_ptr;
  void *scan_ptr;
  LocalView_p2r9g_b12_00_00328b18_ptr *item_ptr;
  void *temp_ptr;
  LocalView_p2r9g_b12_00_00328b18_tmp6 *node_ptr;
  u32 offset;
  u32 delta;
  u32 word;
  u32 distance;
  offset = value3 - 1;
  if (value3 < 0x10)
  {
    value3 = 0x10;
    offset = 0xf;
  }
  if (value2 == 0)
  {
    value2 = 1;
  }
  word = ~offset;
  distance = (value2 + offset) & word;
  delta = distance + 0x10;
  cursor = (void *) FUN_f2d4_003284a4(value, delta);
  FUN_00330d40(((void *) value) + 0x58);
  if (value->u32_54 == 0xffffffff)
  {
    label_1:
    if (((u32) ((__UINTPTR_TYPE__) cursor)) < 0x10)
    {
      item_ptr = (void *) (((u8 *) (((void *) value) + (((s32) ((__INTPTR_TYPE__) cursor)) * 4))) + 0x10);
      object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b12_00_00328b18_tmp3, item_ptr->ptr_0);
      node_ptr = 0;
      while (1)
      {
        temp_ptr = node_ptr;
        if ((object_ptr != 0) && ((temp_ptr = object_ptr, (GT_LOAD_P(u8, object_ptr->ptr_4) - ((u8 *) object_ptr)) < ((((u8 *) ((__INTPTR_TYPE__) (word & ((u32) ((__UINTPTR_TYPE__) (((u8 *) (((void *) object_ptr) + 0x10)) + (s32) offset)))))) - ((u8 *) (((void *) object_ptr) + 0x10))) + delta))))
        {
          for (object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b12_00_00328b18_tmp3, object_ptr->ptr_c); temp_ptr = node_ptr, (object_ptr != 0) && ((temp_ptr = object_ptr, (GT_LOAD_P(u8, object_ptr->ptr_4) - ((u8 *) object_ptr)) < ((((u8 *) ((__INTPTR_TYPE__) (word & ((u32) ((__UINTPTR_TYPE__) (((u8 *) (((void *) object_ptr) + (s32) offset)) + 0x10)))))) - ((u8 *) (((void *) object_ptr) + 0x10))) + delta))); object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b12_00_00328b18_tmp3, object_ptr->ptr_c))
          {
          }

        }
        cursor = cursor + 1;
        item_ptr = (LocalView_p2r9g_b12_00_00328b18_ptr *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) item_ptr)) + 4));
        if (0xf < ((u32) ((__UINTPTR_TYPE__) cursor)))
          break;
        if (temp_ptr != 0)
          goto label_2;
        object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b12_00_00328b18_tmp3, item_ptr->ptr_0);
        node_ptr = temp_ptr;
      }

      node_ptr = 0;
      if (temp_ptr == 0)
        goto label_3;
      label_2:
      FUN_00328720(value, temp_ptr);

      if (delta < value->u32_54)
      {
        node_ptr = (void *) FUN_00328a08(value, temp_ptr, value3);
        if ((distance + 0x30) <= ((s32) ((__INTPTR_TYPE__) (((u8 *) ((void *) GT_LOAD_P(u8, node_ptr->ptr_4))) - ((u8 *) ((void *) node_ptr))))))
        {
          aux_ptr = (void *) FUN_8f78_0032842c(value, node_ptr, delta);
          FUN_00328504(value, aux_ptr);
        }
      }
      else
      {
        node_ptr = (void *) FUN_0032862c(value, temp_ptr, delta, value3);
      }
      node_ptr->u32_c = 0xffffffff;
      node_ptr->u32_8 = 0xffffffff;
    }
    else
    {
      node_ptr = 0;
    }

  }
  else
    if (delta < value->u32_54)
  {
    node_ptr = 0;
    if (((u32) ((__UINTPTR_TYPE__) cursor)) < 0x10)
    {
      item_ptr = (void *) ((Arg0Object_b7c220 *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) (((u8 *) value) + (((s32) ((__INTPTR_TYPE__) cursor)) * 4)))) + 0x10)));
      object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b12_00_00328b18_tmp3, item_ptr->ptr_0);
      scan_ptr = cursor;
      do
      {
        temp_ptr = node_ptr;
        if (object_ptr != 0)
        {
          do
          {
            if (((void *) GT_LOAD_P(void, value->voidptr_50)) < ((void *) object_ptr))
            {
              object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b12_00_00328b18_tmp3, object_ptr->ptr_c);
            }
            else
            {
              temp_ptr = object_ptr;
              if (((u32) (delta + ((word & ((u32) ((__UINTPTR_TYPE__) ((((u8 *) object_ptr) + (s32) offset) + 0x10)))) - ((s32) ((__INTPTR_TYPE__) (((u8 *) object_ptr) + 0x10)))))) <= (((u8 *) GT_LOAD_P(u8, object_ptr->ptr_4)) - ((u8 *) object_ptr)))
                break;
              object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b12_00_00328b18_tmp3, object_ptr->ptr_c);
            }
            temp_ptr = node_ptr;
          }
          while (object_ptr != 0);
        }
        scan_ptr = scan_ptr + 1;
        item_ptr = (void *) (((u8 *) item_ptr) + 4);
        if (temp_ptr != 0)
          goto label_2;
        if (0xf < ((u32) ((__UINTPTR_TYPE__) scan_ptr)))
          goto label_1;
        object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b12_00_00328b18_tmp3, item_ptr->ptr_0);
        node_ptr = temp_ptr;
      }
      while (1);
    }
  }
  else
  {
    node_ptr = 0;
    if (((u32) ((__UINTPTR_TYPE__) cursor)) < 0x10)
    {
      item_ptr = (void *) ((((u8 *) value) + (((s32) ((__INTPTR_TYPE__) cursor)) * 4)) + 0x10);
      object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b12_00_00328b18_tmp3, item_ptr->ptr_0);
      scan_ptr = cursor;
      do
      {
        temp_ptr = node_ptr;
        if (object_ptr != 0)
        {
          do
          {
            if (((void *) ((void *) object_ptr)) < ((void *) GT_LOAD_P(void, value->voidptr_50)))
            {
              object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b12_00_00328b18_tmp3, object_ptr->ptr_c);
            }
            else
            {
              temp_ptr = object_ptr;
              if (((u32) (delta + ((word & ((u32) ((__UINTPTR_TYPE__) ((((u8 *) object_ptr) + (s32) offset) + 0x10)))) - ((s32) ((__INTPTR_TYPE__) (((u8 *) object_ptr) + 0x10)))))) <= (((u8 *) GT_LOAD_P(u8, object_ptr->ptr_4)) - ((u8 *) object_ptr)))
                break;
              object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b12_00_00328b18_tmp3, object_ptr->ptr_c);
            }
            temp_ptr = node_ptr;
          }
          while (object_ptr != 0);
        }
        scan_ptr = scan_ptr + 1;
        item_ptr = (void *) (((u8 *) item_ptr) + 4);
        if (0xf < ((u32) ((__UINTPTR_TYPE__) scan_ptr)))
        {
          if (temp_ptr == 0)
            goto label_1;
          goto label_2;
        }
        if (temp_ptr != 0)
          goto label_2;
        object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b12_00_00328b18_tmp3, item_ptr->ptr_0);
        node_ptr = temp_ptr;
      }
      while (1);
    }
  }
  label_3:
  FUN_00330d80(((Arg0Object_b7c220 *) ((void *) value + 0x58)));

  cursor = (void *) (((u8 *) node_ptr) + 0x10);
  if (node_ptr == 0)
  {
    cursor = 0;
  }
  return cursor;
}
