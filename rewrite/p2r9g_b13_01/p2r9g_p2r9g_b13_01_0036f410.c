/* GT PSP EBOOT 0x0036f410 - leaf helper */
#include "p2r9g_b13_01.h"
void p2r9g_p2r9g_b13_01_0036f410(u16 *object, u16 *object2, Arg2Object_dc184e *value3, Arg3Object_3bfc82 *object4)
{
  Frame_0036f410 frame;
  u8 result;
  u16 word;
  u32 *aux_ptr;
  void *temp_ptr;
  u32 value;
  u32 state;
  s32 data_word;
  void *cursor;
  s32 *call_ptr;
  u32 field_value;
  u32 raw_word;
  u32 offset;
  LocalView_p2r9g_b13_01_0036f410_ptr3 *object_ptr;
  LocalView_p2r9g_b13_01_0036f410_ptr4 *item_ptr;
  LocalView_p2r9g_b13_01_0036f410_ptr5 *node_ptr;
  LocalView_p2r9g_b13_01_0036f410_ptr9 *record_ptr;
  LocalView_p2r9g_b13_01_0036f410_ptr4 *owner_ptr;
  LocalView_p2r9g_b13_01_0036f410_ptr8 *target_ptr;
  LocalView_p2r9g_b13_01_0036f410_ptr9 *slot_ptr;
  u32 *data_ptr;
  u8 *object4_bytes = (u8 *) object4;
  data_ptr = &frame.slot_40;
  object4->u32_998 = 0;
  if (object < object2)
  {
    offset = (u32) ((__UINTPTR_TYPE__) GT_LOAD_P(LocalView_p2r9g_b13_01_0036f410_ptr8, object4->ptr_9ac));
    slot_ptr = 0;
    if (offset < value3->u32_4d0)
    {
      value = (u32) ((u8) (*object));
      state = value & 0xc0;
      target_ptr = (LocalView_p2r9g_b13_01_0036f410_ptr8 *) (((u8 *) object) + 1);
      aux_ptr = &frame.slot_40;
      if (state == 0x40)
        goto label_1;
      do
      {
        if (state == 0x80)
        {
          frame.slot_40 = value & 0x3f;
          label_2:
          target_ptr = (void *) FUN_0036e7a4(target_ptr, &frame.slot_3c);

          data_word = object4->u32_9b4;
          cursor = (void *) ((__INTPTR_TYPE__) frame.slot_3c);
          label_3:
          ((u32 *) (((void *) object4) + ((frame.slot_40 * 2) * 4)))[1] = 1;

          ((u32 *) object4)[frame.slot_40 * 2] = data_word * ((s32) ((__INTPTR_TYPE__) cursor));
        }
        else
          if (state == 0xc0)
        {
          frame.slot_40 = value & 0x3f;
          ((u32 *) object4)[(frame.slot_40 * 2) + 1] = 0;
        }
        else
        {
          switch (value)
          {
            case 0:
              break;

            case 1:
              result = object4->u8_9c0;
              temp_ptr = (void *) FUN_0036e704(result, value3);
              target_ptr = (void *) FUN_0036e830(result, temp_ptr, target_ptr, &object4->ptr_9ac);
              break;

            case 2:
              word = target_ptr->u16_0;
              target_ptr = (LocalView_p2r9g_b13_01_0036f410_ptr8 *) (((u8 *) object) + 2);
              GT_STORE_P(object4->ptr_9ac , (LocalView_p2r9g_b13_01_0036f410_ptr8 *) ((__INTPTR_TYPE__) (offset + (((u32) ((u8) word)) * object4->u32_9b8))));
              break;

            case 3:
              word = target_ptr->u16_0;
              target_ptr = (LocalView_p2r9g_b13_01_0036f410_ptr8 *) (((u8 *) object) + 3);
              GT_STORE_P(object4->ptr_9ac , (LocalView_p2r9g_b13_01_0036f410_ptr8 *) ((__INTPTR_TYPE__) (offset + (((u32) word) * object4->u32_9b8))));
              break;

            case 4:
              cursor = (void *) GT_LOAD_P(void, target_ptr->voidptr_0);
              target_ptr = (LocalView_p2r9g_b13_01_0036f410_ptr8 *) (((u8 *) object) + 5);
              GT_STORE_P(object4->ptr_9ac , (LocalView_p2r9g_b13_01_0036f410_ptr8 *) ((__INTPTR_TYPE__) (offset + (((s32) ((__INTPTR_TYPE__) cursor)) * object4->u32_9b8))));
              break;

            case 5:
              target_ptr = (void *) FUN_b338_0036e7a4(target_ptr, &frame.slot_40);
              goto label_2;

            case 6:

            case 7:

            case 8:
              target_ptr = (void *) FUN_b338_0036e7a4(target_ptr, &frame.slot_40);
              ((u32 *) object4)[(frame.slot_40 * 2) + 1] = 0;
              break;

            case 9:
              temp_ptr = (void *) FUN_b338_0036e7a4(target_ptr, &frame.slot_40);
              target_ptr = (void *) FUN_5b91_0036e7a4(temp_ptr, frame.slot_34);
              ((u32 *) object4)[frame.slot_40 * 2] = frame.slot_34[0];
              ((u32 *) (((void *) object4) + ((frame.slot_40 * 2) * 4)))[1] = 2;
              break;

            case 10:
              if (slot_ptr == 0)
            {
              owner_ptr = (LocalView_p2r9g_b13_01_0036f410_ptr4 *) (((u8 *) data_ptr) + (-0x9b0));
              data_ptr = (u32 *) (((u8 *) data_ptr) + (-0x9b0));
            }
            else
            {
              owner_ptr = (void *) slot_ptr;
              slot_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b13_01_0036f410_ptr9, slot_ptr->ptr_998);
            }
              item_ptr = (void *) object4;
              record_ptr = (void *) owner_ptr;
              do
            {
              node_ptr = (void *) record_ptr;
              object_ptr = (void *) item_ptr;
              temp_ptr = (void *) GT_LOAD_P(void, object_ptr->voidptr_4);
              field_value = object_ptr->u32_8;
              raw_word = object_ptr->u32_c;
              node_ptr->u32_0 = object_ptr->u32_0;
              item_ptr = ((void *) object_ptr) + 0x10;
              GT_STORE_P(node_ptr->ptr_4 , (void *) temp_ptr);
              node_ptr->u32_8 = field_value;
              node_ptr->u32_c = raw_word;
              record_ptr = (void *) (&node_ptr->ptr_10);
            }
            while (item_ptr != (((void *) object4) + 0x990));
              temp_ptr = (void *) GT_LOAD_P(void, item_ptr->voidptr_0);
              field_value = object_ptr->u32_14;
              node_ptr->u32_18 = object_ptr->u32_18;
              GT_STORE_P(node_ptr->ptr_10 , (void *) temp_ptr);
              node_ptr->u32_14 = field_value;
              GT_STORE_P(object4->ptr_998 , (void *) ((void *) owner_ptr));
              break;

            case 0xb:
              record_ptr = (void *) GT_LOAD_P(void, object4->voidptr_998);
              owner_ptr = (void *) record_ptr;
              item_ptr = (void *) object4;
              do
            {
              node_ptr = (void *) item_ptr;
              object_ptr = (void *) owner_ptr;
              temp_ptr = (void *) GT_LOAD_P(void, object_ptr->voidptr_4);
              field_value = object_ptr->u32_8;
              raw_word = object_ptr->u32_c;
              node_ptr->u32_0 = object_ptr->u32_0;
              owner_ptr = (LocalView_p2r9g_b13_01_0036f410_ptr4 *) (((u8 *) object_ptr) + 16);
              GT_STORE_P(node_ptr->ptr_4 , (void *) temp_ptr);
              node_ptr->u32_8 = field_value;
              node_ptr->u32_c = raw_word;
              item_ptr = (LocalView_p2r9g_b13_01_0036f410_ptr4 *) (((u8 *) node_ptr) + 16);
            }
            while (((void *) owner_ptr) != ((LocalView_p2r9g_b13_01_0036f410_ptr9 *) (((u8 *) record_ptr) + 2448)));
              temp_ptr = (void *) GT_LOAD_P(void, owner_ptr->voidptr_0);
              field_value = object_ptr->u32_14;
              node_ptr->u32_18 = object_ptr->u32_18;
              GT_STORE_P(node_ptr->ptr_10 , (void *) temp_ptr);
              node_ptr->u32_14 = field_value;
              GT_STORE_P(record_ptr->ptr_998 , (void *) slot_ptr);
              slot_ptr = record_ptr;
              break;

            case 0xc:
              temp_ptr = (void *) FUN_0036e7a4(target_ptr, (Arg3Object_3bfc82 *) (object4_bytes + 2464));
              target_ptr = (void *) FUN_dbe8_0036e7a4(temp_ptr, &frame.slot_3c);
              object4->u32_9a8 = 1;
              object4->u32_99c = frame.slot_3c;
              break;

            case 0xd:
              target_ptr = (void *) FUN_0036e7a4(target_ptr, (Arg3Object_3bfc82 *) (object4_bytes + 2464));
              object4->u32_9a8 = 1;
              break;

            case 0xe:
              target_ptr = (void *) FUN_0036e7a4(target_ptr, &frame.slot_3c);
              object4->u32_99c = frame.slot_3c;
              break;

            case 0xf:
              GT_STORE_P(object4->ptr_9a4 , (void *) target_ptr);
              object4->u32_9a8 = 2;
              cursor = (void *) FUN_0036e7a4(target_ptr, &frame.slot_3c);
              target_ptr = cursor + frame.slot_3c;
              break;

            case 0x10:
              temp_ptr = (void *) FUN_b338_0036e7a4(target_ptr, &frame.slot_40);
              ((u32 *) (object4_bytes + ((frame.slot_40 * 2) * 4)))[1] = 3;
              ((u32 *) object4)[frame.slot_40 * 2] = gt_u32_from_ptr(temp_ptr);
              cursor = (void *) FUN_dbe8_0036e7a4(temp_ptr, &frame.slot_3c);
              target_ptr = cursor + frame.slot_3c;
              break;

            case 0x11:
              temp_ptr = (void *) FUN_b338_0036e7a4(target_ptr, &frame.slot_40);
              target_ptr = (void *) FUN_0036e7d8(temp_ptr, &frame.slot_38);
              data_word = object4->u32_9b4;
              cursor = (void *) ((__INTPTR_TYPE__) frame.slot_38);
              goto label_3;

            case 0x12:
              temp_ptr = (void *) FUN_0036e7a4(target_ptr, (Arg3Object_3bfc82 *) (object4_bytes + 2464));
              target_ptr = (void *) FUN_0036e7d8(temp_ptr, (Arg3Object_3bfc82 *) (object4_bytes + 2460));
              object4->u32_9a8 = 1;
              break;

            case 0x13:
              target_ptr = (void *) FUN_cbb1_0036e7d8(target_ptr, (Arg3Object_3bfc82 *) (object4_bytes + 2460));
              break;

            default:
              FUN_00373b04();

            case 0x2d:
              call_ptr = (void *) (object4_bytes + 128);
              cursor = 0;
              offset = 0x10;
              do
            {
              frame.slot_40 = offset + 1;
              *call_ptr = (s32) ((__INTPTR_TYPE__) cursor);
              cursor = cursor + 4;
              call_ptr = (s32 *) (((u8 *) call_ptr) + 8);
              ((u32 *) object4)[(offset * 2) + 1] = 1;
              offset = frame.slot_40;
              object = (void *) target_ptr;
              if (0x1f < frame.slot_40)
                goto label_4;
            }
            while (1);

            case 0x2e:
              target_ptr = (void *) FUN_0036e7a4(target_ptr, ((Arg2Object_dc184e *) ((void *) value3 + 0x4e4)));
              break;

            case 0x2f:
              temp_ptr = (void *) FUN_b338_0036e7a4(target_ptr, &frame.slot_40);
              target_ptr = (void *) FUN_dbe8_0036e7a4(temp_ptr, &frame.slot_3c);
              cursor = (void *) GT_LOAD_P(void, object4->voidptr_9b4);
              ((u32 *) object4)[(frame.slot_40 * 2) + 1] = 1;
              ((u32 *) object4)[frame.slot_40 * 2] = -(((s32) ((__INTPTR_TYPE__) cursor)) * frame.slot_3c);

          }

        }
        while (1)
        {
          object = (void *) target_ptr;
          label_4:
          if (object2 <= object)
          {
            return;
          }

          offset = (u32) ((__UINTPTR_TYPE__) GT_LOAD_P(LocalView_p2r9g_b13_01_0036f410_ptr8, object4->ptr_9ac));
          if (value3->u32_4d0 <= offset)
          {
            return;
          }
          value = (u32) ((u8) (*object));
          state = value & 0xc0;
          target_ptr = (LocalView_p2r9g_b13_01_0036f410_ptr8 *) (((u8 *) object) + 1);
          aux_ptr = data_ptr;
          if (state != 0x40)
            break;
          label_1:
          data_ptr = aux_ptr;

          GT_STORE_P(object4->ptr_9ac , (LocalView_p2r9g_b13_01_0036f410_ptr8 *) ((__INTPTR_TYPE__) (offset + ((value & 0x3f) * object4->u32_9b8))));
        }

      }
      while (1);
    }
  }
  return;
}
/* gt-local-literal: compiler-generated switch jump table */
