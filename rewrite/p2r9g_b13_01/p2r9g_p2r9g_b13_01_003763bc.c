/* GT PSP EBOOT 0x003763bc - leaf helper */
#include "p2r9g_b13_01.h"
void p2r9g_p2r9g_b13_01_003763bc(u32 *object, u32 value2, u8 *object3, void *object4)
{
  u8 word;
  u8 value;
  u8 state;
  u8 data_word;
  s32 offset;
  LocalView_p2r9g_b13_01_003763bc_ptr7 *object_ptr;
  s32 status;
  u32 field_value;
  LocalView_p2r9g_b13_01_003763bc_ptr7 *item_ptr;
  LocalView_p2r9g_b13_01_003763bc_ptr7 *node_ptr;
  u8 *cursor;
  LocalView_p2r9g_b13_01_003763bc_ptr7 *record_ptr;
  u8 *scan_ptr;
  LocalView_p2r9g_b13_01_003763bc_ptr7 *owner_ptr;
  u32 delta;
  LocalView_p2r9g_b13_01_003763bc_ptr7 *target_ptr;
  LocalView_p2r9g_b13_01_003763bc_ptr7 *slot_ptr;
  u8 *aux_ptr;
  u8 *object3_bytes = (u8 *) object3;
  if ((((u32) ((__UINTPTR_TYPE__) object)) & 3) != 0)
    goto label_1;
  label_2:
  state = object3 != ((u8 *) ((__INTPTR_TYPE__) 0x4));

  if ((((u32) ((__UINTPTR_TYPE__) object3)) & 3) != 0)
    goto label_1;
  if (6 < value2)
  {
    do
    {
      owner_ptr = (LocalView_p2r9g_b13_01_003763bc_ptr7 *) (((u8 *) object) + ((value2 >> 1) * ((s32) ((__INTPTR_TYPE__) object3))));
      if (7 < value2)
      {
        slot_ptr = (LocalView_p2r9g_b13_01_003763bc_ptr7 *) gt_ptr_from_u32(gt_u32_from_ptr((u8 *) object) + (u32) ((s32) (((s32) ((__INTPTR_TYPE__) object3)) * (value2 - 1))));
        target_ptr = (void *) object;
        object_ptr = slot_ptr;
        if (value2 < 0x29)
        {
          label_3:
          offset = ((u32 (*)(void *, void *)) ((__INTPTR_TYPE__) (object4)))(target_ptr, owner_ptr);

        }
        else
        {
          offset = ((s32) ((__INTPTR_TYPE__) object3)) * (value2 >> 3);
          target_ptr = (LocalView_p2r9g_b13_01_003763bc_ptr7 *) (((u8 *) object) + offset);
          object_ptr = (LocalView_p2r9g_b13_01_003763bc_ptr7 *) (((u8 *) object) + (offset * 2));
          status = ((u32 (*)(void *, void *)) ((__INTPTR_TYPE__) (object4)))(object, target_ptr);
          if (status < 0)
          {
            status = ((u32 (*)(void *, void *)) ((__INTPTR_TYPE__) (object4)))(target_ptr, object_ptr);
            if ((-1) < status)
            {
              status = ((u32 (*)(void *, void *)) ((__INTPTR_TYPE__) (object4)))(object, object_ptr);
              if (status < 0)
              {
                target_ptr = object_ptr;
              }
              else
              {
                target_ptr = (void *) object;
              }
            }
          }
          else
          {
            status = ((u32 (*)(void *, void *)) ((__INTPTR_TYPE__) (object4)))(target_ptr, object_ptr);
            if (status < 1)
            {
              status = ((u32 (*)(void *, void *)) ((__INTPTR_TYPE__) (object4)))(object, object_ptr);
              if (status < 0)
              {
                target_ptr = (void *) object;
              }
              else
              {
                target_ptr = object_ptr;
              }
            }
          }
          object_ptr = (LocalView_p2r9g_b13_01_003763bc_ptr7 *) (((u8 *) owner_ptr) - offset);
          item_ptr = (LocalView_p2r9g_b13_01_003763bc_ptr7 *) (((u8 *) owner_ptr) + offset);
          status = ((u32 (*)(void *, void *)) ((__INTPTR_TYPE__) (object4)))(object_ptr, owner_ptr);
          if (status < 0)
          {
            status = ((u32 (*)(void *, void *)) ((__INTPTR_TYPE__) (object4)))(owner_ptr, item_ptr);
            if ((-1) < status)
            {
              status = ((u32 (*)(void *, void *)) ((__INTPTR_TYPE__) (object4)))(object_ptr, item_ptr);
              if (status < 0)
              {
                owner_ptr = item_ptr;
              }
              else
              {
                owner_ptr = object_ptr;
              }
            }
          }
          else
          {
            status = ((u32 (*)(void *, void *)) ((__INTPTR_TYPE__) (object4)))(owner_ptr, item_ptr);
            if (status < 1)
            {
              status = ((u32 (*)(void *, void *)) ((__INTPTR_TYPE__) (object4)))(object_ptr, item_ptr);
              if (status < 0)
              {
                owner_ptr = object_ptr;
              }
              else
              {
                owner_ptr = item_ptr;
              }
            }
          }
          item_ptr = (LocalView_p2r9g_b13_01_003763bc_ptr7 *) (((u8 *) slot_ptr) + (offset * (-2)));
          object_ptr = (LocalView_p2r9g_b13_01_003763bc_ptr7 *) (((u8 *) slot_ptr) - offset);
          offset = ((u32 (*)(void *, void *)) ((__INTPTR_TYPE__) (object4)))(item_ptr, object_ptr);
          if (offset < 0)
          {
            offset = ((u32 (*)(void *, void *)) ((__INTPTR_TYPE__) (object4)))(object_ptr, slot_ptr);
            if ((-1) < offset)
            {
              offset = ((u32 (*)(void *, void *)) ((__INTPTR_TYPE__) (object4)))(item_ptr, slot_ptr);
              object_ptr = slot_ptr;
              if ((-1) < offset)
              {
                object_ptr = item_ptr;
              }
              goto label_3;
            }
          }
          else
          {
            offset = ((u32 (*)(void *, void *)) ((__INTPTR_TYPE__) (object4)))(object_ptr, slot_ptr);
            if (offset < 1)
            {
              offset = ((u32 (*)(void *, void *)) ((__INTPTR_TYPE__) (object4)))(item_ptr, slot_ptr);
              object_ptr = slot_ptr;
              if (offset < 0)
              {
                object_ptr = item_ptr;
              }
              goto label_3;
            }
          }
          offset = ((u32 (*)(void *, void *)) ((__INTPTR_TYPE__) (object4)))(target_ptr, owner_ptr);
        }
        if (offset < 0)
        {
          offset = ((u32 (*)(void *, void *)) ((__INTPTR_TYPE__) (object4)))(owner_ptr, object_ptr);
          if ((-1) < offset)
          {
            offset = ((u32 (*)(void *, void *)) ((__INTPTR_TYPE__) (object4)))(target_ptr, object_ptr);
            if (offset < 0)
            {
              owner_ptr = object_ptr;
            }
            else
            {
              owner_ptr = target_ptr;
            }
          }
        }
        else
        {
          offset = ((u32 (*)(void *, void *)) ((__INTPTR_TYPE__) (object4)))(owner_ptr, object_ptr);
          if (offset < 1)
          {
            offset = ((u32 (*)(void *, void *)) ((__INTPTR_TYPE__) (object4)))(target_ptr, object_ptr);
            if (offset < 0)
            {
              owner_ptr = target_ptr;
            }
            else
            {
              owner_ptr = object_ptr;
            }
          }
        }
      }
      if (state == 0)
      {
        field_value = *object;
        *object = owner_ptr->u32_0;
        owner_ptr->u32_0 = field_value;
      }
      else
      {
        slot_ptr = (void *) object;
        cursor = object3;
        if (state < 2)
        {
          delta = ((u32) ((__UINTPTR_TYPE__) object3)) >> 2;
          do
          {
            field_value = slot_ptr->u32_0;
            delta = delta - 1;
            slot_ptr->u32_0 = owner_ptr->u32_0;
            slot_ptr = ((void *) slot_ptr) + 4;
            owner_ptr->u32_0 = field_value;
            owner_ptr = ((void *) owner_ptr) + 4;
          }
          while (0 < ((s32) delta));
        }
        else
        {
          do
          {
            word = slot_ptr->u8_0;
            cursor = cursor + (-1);
            slot_ptr->u8_0 = owner_ptr->u8_0;
            slot_ptr = (LocalView_p2r9g_b13_01_003763bc_ptr7 *) (((u8 *) slot_ptr) + 1);
            owner_ptr->u8_0 = word;
            owner_ptr = (LocalView_p2r9g_b13_01_003763bc_ptr7 *) (((u8 *) owner_ptr) + 1);
          }
          while (0 < ((s32) ((__INTPTR_TYPE__) cursor)));
        }
      }
      owner_ptr = (LocalView_p2r9g_b13_01_003763bc_ptr7 *) gt_ptr_from_u32(gt_u32_from_ptr((u8 *) object) + (u32) ((s32) (((s32) ((__INTPTR_TYPE__) object3)) * (value2 - 1))));
      object_ptr = (void *) (((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) object3 + (u32) (__UINTPTR_TYPE__) object)));
      value = state < 2;
      data_word = 0;
      target_ptr = object_ptr;
      slot_ptr = owner_ptr;
      item_ptr = object_ptr;
      while (target_ptr <= owner_ptr)
      {
        offset = ((u32 (*)(void *, void *)) ((__INTPTR_TYPE__) (object4)))(target_ptr, object);
        if (offset < 1)
        {
          if (offset == 0)
          {
            if (state == 0)
            {
              field_value = item_ptr->u32_0;
              item_ptr->u32_0 = target_ptr->u32_0;
              target_ptr->u32_0 = field_value;
            }
            else
              if (value)
            {
              delta = ((u32) ((__UINTPTR_TYPE__) object3)) >> 2;
              node_ptr = target_ptr;
              record_ptr = item_ptr;
              do
              {
                field_value = record_ptr->u32_0;
                delta = delta - 1;
                record_ptr->u32_0 = node_ptr->u32_0;
                record_ptr = ((void *) record_ptr) + 4;
                node_ptr->u32_0 = field_value;
                node_ptr = ((void *) node_ptr) + 4;
              }
              while (0 < ((s32) delta));
            }
            else
            {
              node_ptr = target_ptr;
              record_ptr = item_ptr;
              cursor = object3;
              do
              {
                word = record_ptr->u8_0;
                cursor = cursor + (-1);
                record_ptr->u8_0 = node_ptr->u8_0;
                record_ptr = (LocalView_p2r9g_b13_01_003763bc_ptr7 *) (((u8 *) record_ptr) + 1);
                node_ptr->u8_0 = word;
                node_ptr = (LocalView_p2r9g_b13_01_003763bc_ptr7 *) (((u8 *) node_ptr) + 1);
              }
              while (0 < ((s32) ((__INTPTR_TYPE__) cursor)));
            }
            data_word = 1;
            item_ptr = (LocalView_p2r9g_b13_01_003763bc_ptr7 *) (((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((u8 *) item_ptr) + (u32) (__UINTPTR_TYPE__) object3)));
            target_ptr = (LocalView_p2r9g_b13_01_003763bc_ptr7 *) (((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((u8 *) target_ptr) + (u32) (__UINTPTR_TYPE__) object3)));
          }
          else
          {
            target_ptr = (LocalView_p2r9g_b13_01_003763bc_ptr7 *) (((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((u8 *) target_ptr) + (u32) (__UINTPTR_TYPE__) object3)));
          }
        }
        else
        {
          offset = ((u32 (*)(void *, void *)) ((__INTPTR_TYPE__) (object4)))(owner_ptr, object);
          while ((-1) < offset)
          {
            if (offset == 0)
            {
              if (state == 0)
              {
                field_value = owner_ptr->u32_0;
                owner_ptr->u32_0 = slot_ptr->u32_0;
                slot_ptr->u32_0 = field_value;
                slot_ptr = (LocalView_p2r9g_b13_01_003763bc_ptr7 *) ((__INTPTR_TYPE__) (((u8 *) slot_ptr) - object3));
              }
              else
                if (value)
              {
                delta = ((u32) ((__UINTPTR_TYPE__) object3)) >> 2;
                node_ptr = slot_ptr;
                record_ptr = owner_ptr;
                do
                {
                  field_value = record_ptr->u32_0;
                  delta = delta - 1;
                  record_ptr->u32_0 = node_ptr->u32_0;
                  record_ptr = ((void *) record_ptr) + 4;
                  node_ptr->u32_0 = field_value;
                  node_ptr = ((void *) node_ptr) + 4;
                }
                while (0 < ((s32) delta));
                slot_ptr = (LocalView_p2r9g_b13_01_003763bc_ptr7 *) ((__INTPTR_TYPE__) (((u8 *) slot_ptr) - object3));
              }
              else
              {
                node_ptr = slot_ptr;
                record_ptr = owner_ptr;
                cursor = object3;
                do
                {
                  word = record_ptr->u8_0;
                  cursor = cursor + (-1);
                  record_ptr->u8_0 = node_ptr->u8_0;
                  record_ptr = (LocalView_p2r9g_b13_01_003763bc_ptr7 *) (((u8 *) record_ptr) + 1);
                  node_ptr->u8_0 = word;
                  node_ptr = (LocalView_p2r9g_b13_01_003763bc_ptr7 *) (((u8 *) node_ptr) + 1);
                }
                while (0 < ((s32) ((__INTPTR_TYPE__) cursor)));
                slot_ptr = (LocalView_p2r9g_b13_01_003763bc_ptr7 *) ((__INTPTR_TYPE__) (((u8 *) slot_ptr) - object3));
              }
              data_word = 1;
            }
            owner_ptr = (LocalView_p2r9g_b13_01_003763bc_ptr7 *) ((__INTPTR_TYPE__) (((u8 *) owner_ptr) - object3_bytes));
            if (owner_ptr < target_ptr)
              goto label_4;
            offset = ((u32 (*)(void *, void *)) ((__INTPTR_TYPE__) (object4)))(owner_ptr, object);
          }

          if (state == 0)
          {
            field_value = target_ptr->u32_0;
            data_word = 1;
            target_ptr->u32_0 = owner_ptr->u32_0;
            target_ptr = (LocalView_p2r9g_b13_01_003763bc_ptr7 *) ((__INTPTR_TYPE__) (((s32) ((__INTPTR_TYPE__) target_ptr)) + ((s32) ((__INTPTR_TYPE__) object3))));
            owner_ptr->u32_0 = field_value;
            owner_ptr = (LocalView_p2r9g_b13_01_003763bc_ptr7 *) ((__INTPTR_TYPE__) (((u8 *) owner_ptr) - object3_bytes));
          }
          else
            if (value)
          {
            delta = ((u32) ((__UINTPTR_TYPE__) object3)) >> 2;
            node_ptr = owner_ptr;
            record_ptr = target_ptr;
            do
            {
              field_value = record_ptr->u32_0;
              delta = delta - 1;
              record_ptr->u32_0 = node_ptr->u32_0;
              record_ptr = (LocalView_p2r9g_b13_01_003763bc_ptr7 *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) record_ptr)) + 4));
              node_ptr->u32_0 = field_value;
              node_ptr = (LocalView_p2r9g_b13_01_003763bc_ptr7 *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) node_ptr)) + 4));
            }
            while (0 < ((s32) delta));
            target_ptr = (LocalView_p2r9g_b13_01_003763bc_ptr7 *) ((__INTPTR_TYPE__) (((s32) ((__INTPTR_TYPE__) target_ptr)) + ((s32) ((__INTPTR_TYPE__) object3))));
            owner_ptr = (LocalView_p2r9g_b13_01_003763bc_ptr7 *) ((__INTPTR_TYPE__) (((u8 *) owner_ptr) - object3_bytes));
            data_word = 1;
          }
          else
          {
            node_ptr = owner_ptr;
            record_ptr = target_ptr;
            cursor = object3;
            do
            {
              word = record_ptr->u8_0;
              cursor = (u8 *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) cursor)) + (-1)));
              record_ptr->u8_0 = node_ptr->u8_0;
              record_ptr = (LocalView_p2r9g_b13_01_003763bc_ptr7 *) ((__INTPTR_TYPE__) (((s32) ((__INTPTR_TYPE__) record_ptr)) + 1));
              node_ptr->u8_0 = word;
              node_ptr = (LocalView_p2r9g_b13_01_003763bc_ptr7 *) ((__INTPTR_TYPE__) (((s32) ((__INTPTR_TYPE__) node_ptr)) + 1));
            }
            while (0 < ((s32) ((__INTPTR_TYPE__) cursor)));
            target_ptr = (LocalView_p2r9g_b13_01_003763bc_ptr7 *) ((__INTPTR_TYPE__) (((s32) ((__INTPTR_TYPE__) target_ptr)) + ((s32) ((__INTPTR_TYPE__) object3))));
            owner_ptr = (LocalView_p2r9g_b13_01_003763bc_ptr7 *) ((__INTPTR_TYPE__) (((s32) ((__INTPTR_TYPE__) owner_ptr)) - ((s32) ((__INTPTR_TYPE__) object3))));
            data_word = 1;
          }
        }
      }

      label_4:
      if (!data_word)
      {
        goto label_5;
      }

      offset = value2 * ((s32) ((__INTPTR_TYPE__) object3));
      cursor = (u8 *) ((__INTPTR_TYPE__) (((s32) ((__INTPTR_TYPE__) target_ptr)) - ((s32) ((__INTPTR_TYPE__) item_ptr))));
      if ((((s32) ((__INTPTR_TYPE__) item_ptr)) - ((s32) ((__INTPTR_TYPE__) object))) < ((s32) ((__INTPTR_TYPE__) cursor)))
      {
        scan_ptr = (u8 *) ((__INTPTR_TYPE__) (((s32) ((__INTPTR_TYPE__) item_ptr)) - ((s32) ((__INTPTR_TYPE__) object))));
      }
      else
      {
        scan_ptr = cursor;
      }
      if (0 < ((s32) ((__INTPTR_TYPE__) scan_ptr)))
      {
        item_ptr = (LocalView_p2r9g_b13_01_003763bc_ptr7 *) ((__INTPTR_TYPE__) (((s32) ((__INTPTR_TYPE__) target_ptr)) - ((s32) ((__INTPTR_TYPE__) scan_ptr))));
        object_ptr = (void *) object;
        if (state < 2)
        {
          delta = ((u32) ((__UINTPTR_TYPE__) scan_ptr)) >> 2;
          do
          {
            field_value = object_ptr->u32_0;
            delta = delta - 1;
            object_ptr->u32_0 = item_ptr->u32_0;
            object_ptr = (LocalView_p2r9g_b13_01_003763bc_ptr7 *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) object_ptr)) + 4));
            item_ptr->u32_0 = field_value;
            item_ptr = (LocalView_p2r9g_b13_01_003763bc_ptr7 *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) item_ptr)) + 4));
          }
          while (0 < ((s32) delta));
        }
        else
        {
          do
          {
            word = object_ptr->u8_0;
            scan_ptr = (u8 *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) scan_ptr)) + (-1)));
            object_ptr->u8_0 = item_ptr->u8_0;
            object_ptr = (LocalView_p2r9g_b13_01_003763bc_ptr7 *) ((__INTPTR_TYPE__) (((s32) ((__INTPTR_TYPE__) object_ptr)) + 1));
            item_ptr->u8_0 = word;
            item_ptr = (LocalView_p2r9g_b13_01_003763bc_ptr7 *) ((__INTPTR_TYPE__) (((s32) ((__INTPTR_TYPE__) item_ptr)) + 1));
          }
          while (0 < ((s32) ((__INTPTR_TYPE__) scan_ptr)));
        }
      }
      aux_ptr = (u8 *) ((__INTPTR_TYPE__) (((s32) ((__INTPTR_TYPE__) slot_ptr)) - ((s32) ((__INTPTR_TYPE__) owner_ptr))));
      scan_ptr = (u8 *) ((__INTPTR_TYPE__) (((s32) ((__INTPTR_TYPE__) object)) + ((offset - ((s32) ((__INTPTR_TYPE__) slot_ptr))) - ((s32) ((__INTPTR_TYPE__) object3)))));
      if (aux_ptr < scan_ptr)
      {
        scan_ptr = aux_ptr;
      }
      if (0 < ((s32) ((__INTPTR_TYPE__) scan_ptr)))
      {
        owner_ptr = (LocalView_p2r9g_b13_01_003763bc_ptr7 *) ((__INTPTR_TYPE__) (((s32) ((__INTPTR_TYPE__) object)) + (offset - ((s32) ((__INTPTR_TYPE__) scan_ptr)))));
        if (state < 2)
        {
          delta = ((u32) ((__UINTPTR_TYPE__) scan_ptr)) >> 2;
          do
          {
            field_value = target_ptr->u32_0;
            delta = delta - 1;
            target_ptr->u32_0 = owner_ptr->u32_0;
            target_ptr = (LocalView_p2r9g_b13_01_003763bc_ptr7 *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) target_ptr)) + 4));
            owner_ptr->u32_0 = field_value;
            owner_ptr = (LocalView_p2r9g_b13_01_003763bc_ptr7 *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) owner_ptr)) + 4));
          }
          while (0 < ((s32) delta));
        }
        else
        {
          do
          {
            word = target_ptr->u8_0;
            scan_ptr = scan_ptr + (-1);
            target_ptr->u8_0 = owner_ptr->u8_0;
            target_ptr = (LocalView_p2r9g_b13_01_003763bc_ptr7 *) ((__INTPTR_TYPE__) (((s32) ((__INTPTR_TYPE__) target_ptr)) + 1));
            owner_ptr->u8_0 = word;
            owner_ptr = (LocalView_p2r9g_b13_01_003763bc_ptr7 *) ((__INTPTR_TYPE__) (((s32) ((__INTPTR_TYPE__) owner_ptr)) + 1));
          }
          while (0 < ((s32) ((__INTPTR_TYPE__) scan_ptr)));
        }
      }
      if (object3 < cursor)
      {
        if (object3 == 0)
        {
          GenTrap();
        }
        p2r9g_p2r9g_b13_01_003763bc(object, ((u32) ((__UINTPTR_TYPE__) cursor)) / ((u32) ((__UINTPTR_TYPE__) object3)), object3, object4);
      }
      object = (u32 *) ((__INTPTR_TYPE__) (((s32) ((__INTPTR_TYPE__) object)) + (offset - ((s32) ((__INTPTR_TYPE__) aux_ptr)))));
      if (aux_ptr <= object3)
      {
        return;
      }
      value2 = ((u32) ((__UINTPTR_TYPE__) aux_ptr)) / ((u32) ((__UINTPTR_TYPE__) object3));
      if (object3 == 0)
      {
        GenTrap();
      }
      if ((((u32) ((__UINTPTR_TYPE__) object)) & 3) == 0)
        goto label_2;
      label_1:
      state = 2;

      if (value2 < 7)
        break;
    }
    while (1);
  }
  owner_ptr = (void *) object;
  do
  {
    owner_ptr = (void *) (((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) object3 + (u32) (__UINTPTR_TYPE__) owner_ptr)));
    while (1)
    {
      if (((void *) ((u32 *) ((__INTPTR_TYPE__) (((s32) ((__INTPTR_TYPE__) object)) + (((s32) ((__INTPTR_TYPE__) object3)) * value2))))) <= ((void *) owner_ptr))
      {
        return;
      }
      slot_ptr = owner_ptr;
      if (((void *) object) < ((void *) owner_ptr))
        break;
      owner_ptr = (LocalView_p2r9g_b13_01_003763bc_ptr7 *) ((__INTPTR_TYPE__) (((s32) ((__INTPTR_TYPE__) owner_ptr)) + ((s32) ((__INTPTR_TYPE__) object3))));
    }

    do
    {
      object_ptr = (LocalView_p2r9g_b13_01_003763bc_ptr7 *) ((__INTPTR_TYPE__) (((s32) ((__INTPTR_TYPE__) slot_ptr)) - ((s32) ((__INTPTR_TYPE__) object3))));
      offset = ((u32 (*)(void *, void *)) ((__INTPTR_TYPE__) (object4)))(object_ptr, slot_ptr);
      if (offset < 1)
        break;
      if (state == 0)
      {
        field_value = slot_ptr->u32_0;
        slot_ptr->u32_0 = object_ptr->u32_0;
        object_ptr->u32_0 = field_value;
      }
      else
      {
        target_ptr = object_ptr;
        cursor = object3;
        if (state < 2)
        {
          delta = ((u32) ((__UINTPTR_TYPE__) object3)) >> 2;
          do
          {
            field_value = slot_ptr->u32_0;
            delta = delta - 1;
            slot_ptr->u32_0 = target_ptr->u32_0;
            slot_ptr = slot_ptr + 1;
            target_ptr->u32_0 = field_value;
            target_ptr = target_ptr + 1;
          }
          while (0 < ((s32) delta));
        }
        else
        {
          do
          {
            word = slot_ptr->u8_0;
            cursor = cursor + (-1);
            slot_ptr->u8_0 = target_ptr->u8_0;
            slot_ptr = (LocalView_p2r9g_b13_01_003763bc_ptr7 *) ((__INTPTR_TYPE__) (((s32) ((__INTPTR_TYPE__) slot_ptr)) + 1));
            target_ptr->u8_0 = word;
            target_ptr = (LocalView_p2r9g_b13_01_003763bc_ptr7 *) ((__INTPTR_TYPE__) (((s32) ((__INTPTR_TYPE__) target_ptr)) + 1));
          }
          while (0 < ((s32) ((__INTPTR_TYPE__) cursor)));
        }
      }
      slot_ptr = object_ptr;
    }
    while (((void *) object) < ((void *) object_ptr));
  }
  while (1);
  label_5:
  if (((void *) ((u32 *) ((__INTPTR_TYPE__) (((s32) ((__INTPTR_TYPE__) object)) + (((s32) ((__INTPTR_TYPE__) object3)) * value2))))) <= ((void *) object_ptr))
  {
    return;
  }

  owner_ptr = object_ptr;
  while (slot_ptr = owner_ptr, ((void *) object) < ((void *) slot_ptr))
  {
    owner_ptr = (LocalView_p2r9g_b13_01_003763bc_ptr7 *) ((__INTPTR_TYPE__) (((s32) ((__INTPTR_TYPE__) slot_ptr)) - ((s32) ((__INTPTR_TYPE__) object3))));
    offset = ((u32 (*)(void *, void *)) ((__INTPTR_TYPE__) (object4)))(owner_ptr, slot_ptr);
    if (offset < 1)
      break;
    if (state == 0)
    {
      field_value = slot_ptr->u32_0;
      slot_ptr->u32_0 = owner_ptr->u32_0;
      owner_ptr->u32_0 = field_value;
    }
    else
    {
      target_ptr = owner_ptr;
      cursor = object3;
      if (state < 2)
      {
        delta = ((u32) ((__UINTPTR_TYPE__) object3)) >> 2;
        do
        {
          field_value = slot_ptr->u32_0;
          delta = delta - 1;
          slot_ptr->u32_0 = target_ptr->u32_0;
          slot_ptr = slot_ptr + 1;
          target_ptr->u32_0 = field_value;
          target_ptr = target_ptr + 1;
        }
        while (0 < ((s32) delta));
      }
      else
      {
        do
        {
          word = slot_ptr->u8_0;
          cursor = cursor + (-1);
          slot_ptr->u8_0 = target_ptr->u8_0;
          slot_ptr = (LocalView_p2r9g_b13_01_003763bc_ptr7 *) ((__INTPTR_TYPE__) (((s32) ((__INTPTR_TYPE__) slot_ptr)) + 1));
          target_ptr->u8_0 = word;
          target_ptr = (LocalView_p2r9g_b13_01_003763bc_ptr7 *) ((__INTPTR_TYPE__) (((s32) ((__INTPTR_TYPE__) target_ptr)) + 1));
        }
        while (0 < ((s32) ((__INTPTR_TYPE__) cursor)));
      }
    }
  }

  object_ptr = (LocalView_p2r9g_b13_01_003763bc_ptr7 *) ((__INTPTR_TYPE__) (((s32) ((__INTPTR_TYPE__) object_ptr)) + ((s32) ((__INTPTR_TYPE__) object3))));
  goto label_5;
}
