/* GT PSP EBOOT 0x003432ac - leaf helper */
#include "p2r4_b13_00.h"
void gen_p2r4_b13_00_003432ac(Arg0Object_f57187 *object)
{
  Frame_003432ac frame;
  u8 word;
  s32 offset;
  FnPtr_003432ac_ptr value;
  LocalView_p2r4_b13_00_003432ac_ptr2 *object_ptr;
  u32 state;
  s32 delta;
  LocalView_p2r4_b13_00_003432ac_ptr3 *item_ptr;
  LocalView_p2r4_b13_00_003432ac_ptr4 *node_ptr;
  LocalView_p2r4_b13_00_003432ac_ptr5 *record_ptr;
  u32 result;
  LocalView_p2r4_b13_00_003432ac_ptr6 *owner_ptr;
  LocalView_p2r4_b13_00_003432ac_ptr7 *target_ptr;
  s32 distance;
  offset = FUN_0031bdb0(((void *) object) + 0x2c);
  if (offset != 0)
  {
    item_ptr = GT_LOAD_P(LocalView_p2r4_b13_00_003432ac_ptr3, object->ptr_30);
    delta = (s32) ((u8 *) __builtin_alloca(((offset * 0xc) + 0x1eU) & 0xfffffff0) - (u8 *) frame.slot_40);
    node_ptr = (LocalView_p2r4_b13_00_003432ac_ptr4 *) (((u8 *) frame.slot_40) + delta);
    owner_ptr = (LocalView_p2r4_b13_00_003432ac_ptr6 *) (((u8 *) frame.slot_40) + delta);
    distance = (s32) ((u8 *) __builtin_alloca(((offset * 4) + 0x1eU) & 0xfffffff0) - (u8 *) node_ptr);
    record_ptr = (LocalView_p2r4_b13_00_003432ac_ptr5 *) ((((u8 *) frame.slot_40) + distance) + delta);
    target_ptr = (LocalView_p2r4_b13_00_003432ac_ptr7 *) ((((u8 *) frame.slot_40) + distance) + delta);
    distance = 0;
    if (item_ptr != 0)
    {
      distance = 0;
      do
      {
        object_ptr = (void *) GT_LOAD_P(void, item_ptr->voidptr_0);
        if (object_ptr->s8_30 == '\0')
        {
          item_ptr = GT_LOAD_P(LocalView_p2r4_b13_00_003432ac_ptr3, item_ptr->ptr_8);
        }
        else
        {
          GT_STORE_P(record_ptr->ptr_0 , object_ptr);
          distance = distance + 1;
          record_ptr = ((void *) record_ptr) + 4;
          result = object_ptr->u32_0;
          node_ptr->u32_4 = 0xb0e;
          node_ptr->u32_0 = result;
          node_ptr->u32_8 = 0;
          node_ptr = ((void *) node_ptr) + 0xc;
          if (offset == distance)
            break;
          item_ptr = GT_LOAD_P(LocalView_p2r4_b13_00_003432ac_ptr3, item_ptr->ptr_8);
        }
      }
      while (item_ptr != 0);
    }
    offset = sceNetAdhocPollSocket_00476e18(((u8 *) frame.slot_40) + delta, distance, 0, 1);
    if ((offset != 0) && (((offset == (-0x7fbef8e9)) || ((-1) < offset)) && (distance != 0)))
    {
      offset = 0;
      do
      {
        state = owner_ptr->u32_8;
        if (state != 0)
        {
          if ((state & 0x100) == 0)
          {
            if ((state & 0x200) != 0)
            {
              delta = (s32) (__UINTPTR_TYPE__) GT_LOAD_P(Vtable_003432ac_object, object->ptr_0);
              goto label_1;
            }
            if ((state & 0x800) != 0)
            {
              delta = (s32) (__UINTPTR_TYPE__) GT_LOAD_P(Vtable_003432ac_object, object->ptr_0);
              goto label_1;
            }
            if ((state & 2) == 0)
            {
              if ((state & 4) == 0)
              {
                if ((state & 8) == 0)
                  goto label_2;
                item_ptr = GT_LOAD_P(LocalView_p2r4_b13_00_003432ac_ptr3, target_ptr->ptr_0);
              }
              else
              {
                item_ptr = GT_LOAD_P(LocalView_p2r4_b13_00_003432ac_ptr3, target_ptr->ptr_0);
              }
            }
            else
            {
              item_ptr = GT_LOAD_P(LocalView_p2r4_b13_00_003432ac_ptr3, target_ptr->ptr_0);
            }
            if (item_ptr->s8_31 != '\0')
            {
              FUN_00342aa0(object, item_ptr);
              goto label_2;
            }
            delta = FUN_0033b910(((u8 *) item_ptr) + 0x1a);
            if (delta == 0)
            {
              label_3:
              word = 0;

              result = 0;
            }
            else
            {
              delta = FUN_003423d4(object, ((u8 *) item_ptr) + 0x1a);
              word = 1;
              result = 1;
              if (delta == 0)
                goto label_3;
            }
            if (item_ptr->s8_32 == '\0')
            {
              FUN_0034265c(object, item_ptr, result);
            }
            else
            {
              FUN_003431fc(object, item_ptr, (s8) result);
            }
            if (!word)
              goto label_2;
            value = GT_LOAD_FN(FnPtr_003432ac_ptr, GT_LOAD_P(Vtable_003432ac_object, object->ptr_0)->ptr_94);
          }
          else
          {
            delta = (s32) (__UINTPTR_TYPE__) GT_LOAD_P(Vtable_003432ac_object, object->ptr_0);
            label_1:
            item_ptr = GT_LOAD_P(LocalView_p2r4_b13_00_003432ac_ptr3, target_ptr->ptr_0);

            value = GT_LOAD_FN(FnPtr_003432ac_ptr, GT_LOAD_P(Vtable_003432ac_object, object->ptr_0)->ptr_94);
          }
          (*value)(object, item_ptr);
          GT_LOAD_FN(Vcall_003432ac_1, GT_LOAD_P(Vtable_003432ac_object, object->ptr_0)->ptr_a4)(object, item_ptr->u32_0);
        }
        label_2:
        offset = offset + 1;

        owner_ptr = ((void *) owner_ptr) + 0xc;
        target_ptr = ((void *) target_ptr) + 4;
      }
      while (distance != offset);
    }
  }
  return;
}
