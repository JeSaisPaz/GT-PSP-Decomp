/* GT PSP EBOOT 0x0033fb3c - leaf helper */
#include "p2r9s_b12_01.h"
void p2r9s_p2r9s_b12_01_0033fb3c(Arg0Object_411d5b *object, u32 value2, u32 value3, s32 value4)
{
  Frame_0033fb3c frame;
  s8 *aux_ptr;
  s16 state;
  u16 status;
  LocalView_p2r9s_b12_01_0033fb3c_ptr2 *object_ptr;
  u32 word;
  u32 offset;
  u32 value;
  s32 delta;
  s32 *temp_ptr;
  u32 distance;
  u32 mode;
  LocalView_p2r9s_b12_01_0033fb3c_ptr4 *item_ptr;
  LocalView_p2r9s_b12_01_0033fb3c_ptr5 *node_ptr;
  LocalView_p2r9s_b12_01_0033fb3c_ptr6 *record_ptr;
  u64 result;
  (void) value2;
  result = GT_LOAD_FN(Vcall_0033fb3c_1, GT_LOAD_P(Vtable_0033fb3c_obj1, ((LocalView_p2r9s_b12_01_0033fb3c_obj1 *) GT_LOAD_P(void, object->voidptr_b0))->ptr_0)->ptr_3c)(((LocalView_p2r9s_b12_01_0033fb3c_obj1 *) GT_LOAD_P(void, object->voidptr_b0)), gt_ptr_from_u32(value2), gt_ptr_from_u32(value3), value4);
  if (object->s32_8d4 != 0)
  {
    delta = 0;
    temp_ptr = ((void *) object) + 0x454;
    if (((s8) object->s32_854) == '\0')
    {
      do
      {
        delta = delta + 1;
        if (delta == object->s32_8d4)
        {
          return;
        }
        aux_ptr = (void *) (((u8 *) temp_ptr) + 0x401);
        temp_ptr = (s32 *) (((u8 *) temp_ptr) + 1);
      }
      while ((*aux_ptr) == '\0');
      if (delta < 0)
      {
        return;
      }
      delta = delta * 4;
    }
    else
    {
      delta = 0;
    }
    record_ptr = (void *) (GT_LOAD_P(u32, *((GT_PTR32(u32) *) (((u8 *) (((void *) object) + 0x454)) + delta))));
    if (record_ptr != 0)
    {
      item_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b12_01_0033fb3c_ptr4, record_ptr->ptr_0);
      do
      {
        if (item_ptr == 0)
        {
          record_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b12_01_0033fb3c_ptr6, record_ptr->ptr_8);
        }
        else
        {
          delta = FUN_0033a6e8(item_ptr);
          if (delta == 0)
          {
            record_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b12_01_0033fb3c_ptr6, record_ptr->ptr_8);
          }
          else
            if (item_ptr->s32_10 == 0)
          {
            record_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b12_01_0033fb3c_ptr6, record_ptr->ptr_8);
          }
          else
          {
            value = (value4 - item_ptr->s32_24) - ((u32) (value3 < (value3 - item_ptr->s32_20)));
            distance = ((s32) value) >> 0x1f;
            offset = distance ^ (value3 - item_ptr->s32_20);
            mode = offset - distance;
            offset = (u32) (offset < mode);
            distance = (distance ^ value) - distance;
            if (((s32) (distance - offset)) < 0)
            {
              label_1:
              record_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b12_01_0033fb3c_ptr6, record_ptr->ptr_8);

            }
            else
            {
              if (distance == offset)
              {
                if (mode < item_ptr->u32_10)
                {
                  record_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b12_01_0033fb3c_ptr6, record_ptr->ptr_8);
                  goto label_2;
                }
                delta = GT_LOAD_P(Vtable_0033fb3c_object, object->ptr_0);
              }
              else
              {
                delta = GT_LOAD_P(Vtable_0033fb3c_object, object->ptr_0);
              }
              state = item_ptr->u16_16;
              delta = GT_LOAD_FN(Vcall_0033fb3c_2, GT_LOAD_P(Vtable_0033fb3c_object, object->ptr_0)->ptr_90)(object);
              if (state == delta)
              {
                item_ptr->u32_20 = value3;
                item_ptr->s32_24 = value4;
                delta = FUN_0033a6bc(item_ptr);
                if (delta != 0)
                {
                  FUN_0033a65c(item_ptr);
                  item_ptr->u32_18 = value3;
                  item_ptr->s32_1c = value4;
                  FUN_00343ab8(frame.slot_560);
                  frame.slot_54c = 0x4e29;
                  frame.slot_558 = result;
                  FUN_5271_00343ad4(frame.slot_560, item_ptr->s32_c + 0x18);
                  object_ptr = (void *) thunk_FUN_f4dd_00343b40(frame.slot_560, 0);
                  object_ptr->u32_0 = 0;
                  object_ptr->u32_8 = 0;
                  object_ptr->u32_c = 0;
                  object_ptr->u32_10 = 0;
                  object_ptr->u32_14 = 0;
                  object_ptr->u32_4 = 0;
                  object_ptr->u8_0 = 0;
                  object_ptr->u16_8 = item_ptr->u16_0;
                  object_ptr->u16_a = item_ptr->u16_16;
                  object_ptr->u32_c = item_ptr->u32_c;
                  word = item_ptr->u32_18;
                  object_ptr->u32_14 = item_ptr->u32_1c;
                  object_ptr->u32_10 = word;
                  FUN_00375a88(((void *) object_ptr) + 0x18, GT_LOAD_P(u32, item_ptr->ptr_58), item_ptr->u32_c);
                  if ((item_ptr->s8_14 == '\0') && (item_ptr->s8_15 == '\0'))
                  {
                    object_ptr = (void *) thunk_FUN_0033b360(((void *) object) + 0x8dc);
                    if (object_ptr != 0)
                    {
                      delta = GT_LOAD_P(Vtable_0033fb3c_object, object->ptr_0);
                      while (1)
                      {
                        node_ptr = (void *) GT_LOAD_P(void, object_ptr->voidptr_0);
                        status = node_ptr->u16_0;
                        offset = GT_LOAD_FN(Vcall_0033fb3c_2, GT_LOAD_P(Vtable_0033fb3c_object, object->ptr_0)->ptr_90)(object);
                        if ((status == offset) || (node_ptr->s8_5 == '\0'))
                        {
                          object_ptr = (void *) GT_LOAD_P(void, object_ptr->voidptr_8);
                        }
                        else
                        {
                          FUN_8d12_0033e618(object, node_ptr, frame.slot_560, 1);
                          object_ptr = (void *) GT_LOAD_P(void, object_ptr->voidptr_8);
                        }
                        if (object_ptr == 0)
                          break;
                        delta = GT_LOAD_P(Vtable_0033fb3c_object, object->ptr_0);
                      }

                    }
                  }
                  else
                  {
                    FUN_0033ea90(object, 0x4e29, object_ptr, frame.slot_560[0], 0, 1, 0, 0);
                  }
                  FUN_00343acc(frame.slot_560);
                  goto label_1;
                }
                record_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b12_01_0033fb3c_ptr6, record_ptr->ptr_8);
              }
              else
              {
                record_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b12_01_0033fb3c_ptr6, record_ptr->ptr_8);
              }
            }
          }
        }
        label_2:
        if (record_ptr == 0)
        {
          return;
        }

        item_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b12_01_0033fb3c_ptr4, record_ptr->ptr_0);
      }
      while (1);
    }
  }
  return;
}
