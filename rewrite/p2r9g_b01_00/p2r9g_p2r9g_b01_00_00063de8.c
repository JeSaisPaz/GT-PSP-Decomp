/* GT PSP EBOOT 0x00063de8 - leaf helper */
#include "p2r9g_b01_00.h"
void p2r9g_p2r9g_b01_00_00063de8(void *value, s32 *object2, Arg2Object_221e1b *object3, u32 value4)
{
  (void) value4;
  Frame_00063de8 frame;
  u16 *aux_ptr;
  void *temp_ptr;
  u8 word;
  u8 data_word;
  u8 field_value;
  u8 result;
  u8 call_result;
  u8 out_value;
  u8 status_value;
  u8 op_result;
  void *call_ptr;
  u16 computed;
  s16 state;
  LocalView_p2r9g_b01_00_00063de8_tmp *object_ptr;
  LocalView_p2r9g_b01_00_00063de8_tmp2 *item_ptr;
  LocalView_p2r9g_b01_00_00063de8_ptr2 *node_ptr;
  void *data_ptr;
  LocalView_p2r9g_b01_00_00063de8_ptr3 *record_ptr;
  LocalView_p2r9g_b01_00_00063de8_tmp15 *owner_ptr;
  LocalView_p2r9g_b01_00_00063de8_ptr5 *target_ptr;
  void *cursor;
  LocalView_p2r9g_b01_00_00063de8_tmp5 *slot_ptr;
  float value_f;
  s32 index;
  LocalView_p2r9g_b01_00_00063de8_ptr6 *entry_ptr;
  void *scan_ptr;
  void *walk_ptr;
  s32 offset;
  float scale_f;
  s32 index_i;
  s32 response;
  LocalView_p2r9g_b01_00_00063de8_ptr7 *context_ptr;
  LocalView_p2r9g_b01_00_00063de8_ptr8 *link_ptr;
  LocalView_p2r9g_b01_00_00063de8_ptr9 *handle_ptr;
  u8 *offset_ptr;
  void *work_ptr;
  s32 delta;
  void *position_ptr;
  LocalView_p2r9g_b01_00_00063de8_tmp15 *ref_ptr;
  float ratio_f;
  float factor_f;
  float weight_f;
  u64 outcome;
  u32 *state_ptr;
  void *value_ptr;
  work_ptr = value + 0x600;
  GT_STORE_P(frame.slot_5c , (void *) value);
  GT_STORE_P(frame.slot_58 , (void *) object2);
  GT_STORE_P(frame.slot_54 , (void *) object3);
  if (object2 == 0)
  {
    label_1:
    object_ptr = 0;

  }
  else
    if (object3 == 0)
  {
    object_ptr = 0;
  }
  else
  {
    object_ptr = (void *) ((__INTPTR_TYPE__) GT_LOAD_FN(Vcall_00063de8_1, GT_LOAD_P(Vtable_00063de8_object3, object3->ptr_0)->ptr_8)(object3));
    if (object_ptr != 0)
    {
      object_ptr = (void *) ((__INTPTR_TYPE__) GT_LOAD_FN(Vcall_00063de8_1, GT_LOAD_P(Vtable_00063de8_obj1, ((LocalView_p2r9g_b01_00_00063de8_obj1 *) GT_LOAD_P(LocalView_p2r9g_b01_00_00063de8_tmp, frame.slot_58))->ptr_0)->ptr_6c)(GT_LOAD_P(LocalView_p2r9g_b01_00_00063de8_tmp, frame.slot_58)));
      if (object_ptr != 0)
      {
        object_ptr = (void *) ((__INTPTR_TYPE__) GT_LOAD_FN(Vcall_00063de8_1, GT_LOAD_P(Vtable_00063de8_obj1, ((LocalView_p2r9g_b01_00_00063de8_obj1 *) GT_LOAD_P(LocalView_p2r9g_b01_00_00063de8_tmp, frame.slot_58))->ptr_0)->ptr_7c)(GT_LOAD_P(LocalView_p2r9g_b01_00_00063de8_tmp, frame.slot_58)));
        if (object_ptr == 0)
        {
          u64 pair = GT_LOAD_FN(Vcall_00063de8_3, GT_LOAD_P(Vtable_00063de8_obj1, ((LocalView_p2r9g_b01_00_00063de8_obj1 *) GT_LOAD_P(LocalView_p2r9g_b01_00_00063de8_tmp, frame.slot_58))->ptr_0)->ptr_80)(((LocalView_p2r9g_b01_00_00063de8_obj1 *) GT_LOAD_P(LocalView_p2r9g_b01_00_00063de8_tmp, frame.slot_58)));
          FUN_0008f694(work_ptr, 0, (u32) pair, (u32) (pair >> 32));
        }
        frame.slot_68 = GT_LOAD_FN(Vcall_00063de8_1, GT_LOAD_P(Vtable_00063de8_obj1, ((LocalView_p2r9g_b01_00_00063de8_obj1 *) GT_LOAD_P(LocalView_p2r9g_b01_00_00063de8_tmp, frame.slot_58))->ptr_0)->ptr_8)(GT_LOAD_P(LocalView_p2r9g_b01_00_00063de8_tmp, frame.slot_58));
        object_ptr = (void *) ((__INTPTR_TYPE__) GT_LOAD_FN(Vcall_00063de8_1, GT_LOAD_P(Vtable_00063de8_obj1, ((LocalView_p2r9g_b01_00_00063de8_obj1 *) GT_LOAD_P(LocalView_p2r9g_b01_00_00063de8_tmp, frame.slot_58))->ptr_0)->ptr_14)(GT_LOAD_P(LocalView_p2r9g_b01_00_00063de8_tmp, frame.slot_58)));
        GT_STORE_P(frame.slot_8c , (void *) FUN_0008f788(work_ptr));
        item_ptr = (LocalView_p2r9g_b01_00_00063de8_tmp2 *) (((u8 *) GT_LOAD_P(LocalView_p2r9g_b01_00_00063de8_tmp, frame.slot_5c)) + (GT_LOAD_P(LocalView_p2r9g_b01_00_00063de8_tmp, frame.slot_5c)->s32_3e78 * 0x1c38));
        position_ptr = ((void *) item_ptr) + 0x608;
        GT_STORE_P(frame.slot_6c , (LocalView_p2r9g_b01_00_00063de8_tmp *) ((__INTPTR_TYPE__) GT_LOAD_FN(Vcall_00063de8_1, GT_LOAD_P(Vtable_00063de8_obj1, ((LocalView_p2r9g_b01_00_00063de8_obj1 *) GT_LOAD_P(LocalView_p2r9g_b01_00_00063de8_tmp, frame.slot_58))->ptr_0)->ptr_3c)(GT_LOAD_P(LocalView_p2r9g_b01_00_00063de8_tmp, frame.slot_58))));
        GT_LOAD_P(LocalView_p2r9g_b01_00_00063de8_ptr7, frame.slot_8c)->s16_4 = (s16) ((__INTPTR_TYPE__) object_ptr);
        GT_LOAD_P(LocalView_p2r9g_b01_00_00063de8_ptr7, frame.slot_8c)->u16_6 = item_ptr->u16_2230;
        computed = GT_LOAD_FN(Vcall_00063de8_4, GT_LOAD_P(Vtable_00063de8_obj1, ((LocalView_p2r9g_b01_00_00063de8_obj1 *) GT_LOAD_P(LocalView_p2r9g_b01_00_00063de8_tmp, frame.slot_58))->ptr_0)->ptr_54)(GT_LOAD_P(LocalView_p2r9g_b01_00_00063de8_tmp, frame.slot_58));
        GT_LOAD_P(LocalView_p2r9g_b01_00_00063de8_ptr7, frame.slot_8c)->u16_a = computed;
        if (((s32) frame.slot_68) < 1)
        {
          state = item_ptr->s16_223a;
        }
        else
        {
          index_i = 0;
          context_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b01_00_00063de8_ptr7, frame.slot_8c);
          slot_ptr = position_ptr;
          do
          {
            if (((u32) index_i) < ((u32) ((__UINTPTR_TYPE__) object_ptr)))
            {
              computed = FUN_543d_000d6170(GT_LOAD_P(LocalView_p2r9g_b01_00_00063de8_tmp, frame.slot_5c)->u32_5ac, index_i);
              context_ptr->u16_558 = computed;
            }
            else
            {
              context_ptr->u16_558 = 0xffff;
            }
            if (index_i < ((s32) item_ptr->s16_2230))
            {
              context_ptr->u16_560 = slot_ptr->u16_1c20;
            }
            else
            {
              context_ptr->u16_560 = 0xffff;
            }
            index_i = index_i + 1;
            slot_ptr = ((void *) slot_ptr) + 2;
            context_ptr = ((void *) context_ptr) + 2;
          }
          while (frame.slot_68 != (u32) index_i);
          state = item_ptr->s16_223a;
        }
        if (0 < state)
        {
          frame.slot_70 = 0;
          GT_STORE_P(frame.slot_88 , (void *) position_ptr);
          do
          {
            response = (s32) GT_LOAD_P(LocalView_p2r9g_b01_00_NestedView_00063de8_3, frame.slot_88)->s16_1c2a;
            node_ptr = (void *) ((__INTPTR_TYPE__) GT_LOAD_FN(Vcall_00063de8_5, GT_LOAD_P(Vtable_00063de8_obj1, ((LocalView_p2r9g_b01_00_00063de8_obj1 *) GT_LOAD_P(LocalView_p2r9g_b01_00_00063de8_tmp, frame.slot_58))->ptr_0)->ptr_18)(GT_LOAD_P(LocalView_p2r9g_b01_00_00063de8_tmp, frame.slot_58), response));
            frame.slot_50 = response * 0x20;
            frame.slot_4c = response * 0x40;
            slot_ptr = (LocalView_p2r9g_b01_00_00063de8_tmp5 *) (((u8 *) position_ptr) + (response * 0xa8));
            object_ptr = ((void *) slot_ptr) + 0xd78;
            ref_ptr = ((void *) slot_ptr) + 0x1018;
            GT_STORE_P(frame.slot_90 , (void *) (((u32) ((__UINTPTR_TYPE__) slot_ptr)) + ((u8 *) ((__INTPTR_TYPE__) 0x12b8))));
            handle_ptr = (LocalView_p2r9g_b01_00_00063de8_ptr9 *) ((((u8 *) position_ptr) + 0x1560) + (response * 0x1b0));
            data_ptr = (void *) ((__INTPTR_TYPE__) GT_LOAD_FN(Vcall_00063de8_1, GT_LOAD_P(Vtable_00063de8_ptr2, node_ptr->ptr_0)->ptr_24)(node_ptr));
            context_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b01_00_00063de8_ptr7, frame.slot_8c);
            offset = response * 4;
            delta = response * 2;
            GT_STORE_P(*((GT_PTR32(void) *) (void *) ((((u8 *) GT_LOAD_P(LocalView_p2r9g_b01_00_00063de8_ptr7, frame.slot_8c)) + offset) + 24)), data_ptr);
            value_f = GenBitsF32((u32) 0x481907ff);
            *((u16 *) (void *) ((((u8 *) GT_LOAD_P(LocalView_p2r9g_b01_00_00063de8_ptr7, frame.slot_8c)) + delta) + 1272)) = slot_ptr->u16_d8c;
            *((u32 *) (void *) ((((u8 *) GT_LOAD_P(LocalView_p2r9g_b01_00_00063de8_ptr7, frame.slot_8c)) + offset) + 72)) = slot_ptr->u32_d98;
            *((u16 *) (void *) ((((u8 *) GT_LOAD_P(LocalView_p2r9g_b01_00_00063de8_ptr7, frame.slot_8c)) + delta) + 1296)) = (u16) slot_ptr->u8_d8b;
            data_ptr = (void *) GT_LOAD_P(void, slot_ptr->voidptr_d94);
            *((u32 *) (void *) ((((u8 *) GT_LOAD_P(LocalView_p2r9g_b01_00_00063de8_ptr7, frame.slot_8c)) + (response * 8)) + 0x518)) = slot_ptr->u32_d90;
            GT_STORE_P(*((GT_PTR32(void) *) (void *) ((((u8 *) GT_LOAD_P(LocalView_p2r9g_b01_00_00063de8_ptr7, frame.slot_8c)) + (response * 8)) + 0x51c)), data_ptr);
            *((u16 *) (void *) ((((u8 *) GT_LOAD_P(LocalView_p2r9g_b01_00_00063de8_ptr7, frame.slot_8c)) + delta) + 0x500)) = *((u16 *) (void *) (((u8 *) slot_ptr) + 0x102c));
            data_ptr = (void *) GT_LOAD_P(void, slot_ptr->voidptr_1034);
            *((u32 *) (void *) ((((u8 *) GT_LOAD_P(LocalView_p2r9g_b01_00_00063de8_ptr7, frame.slot_8c)) + (response * 8)) + 0x538)) = *((u32 *) (void *) (((u8 *) slot_ptr) + 0x1030));
            GT_STORE_P(*((GT_PTR32(void) *) (void *) ((((u8 *) GT_LOAD_P(LocalView_p2r9g_b01_00_00063de8_ptr7, frame.slot_8c)) + (response * 8)) + 0x53c)), data_ptr);
            *((u32 *) (void *) ((((u8 *) GT_LOAD_P(LocalView_p2r9g_b01_00_00063de8_ptr7, frame.slot_8c)) + offset) + 0x28)) = slot_ptr->u32_1038;
            if (((u8 *) GT_LOAD_P(LocalView_p2r9g_b01_00_00063de8_tmp15, frame.slot_90))[0x12] != 0)
            {
              value_f = GenBitsF32((u32) GT_LOAD_P(LocalView_p2r9g_b01_00_00063de8_tmp15, frame.slot_90)->u32_20);
            }
            *((u32 *) (void *) ((((u8 *) GT_LOAD_P(LocalView_p2r9g_b01_00_00063de8_ptr7, frame.slot_8c)) + offset) + 0x38)) = gt_fpu_bits(value_f);
            *((u16 *) (void *) ((((u8 *) GT_LOAD_P(LocalView_p2r9g_b01_00_00063de8_ptr7, frame.slot_8c)) + delta) + 0x4f0)) = handle_ptr->u16_4;
            *((u16 *) (void *) ((((u8 *) GT_LOAD_P(LocalView_p2r9g_b01_00_00063de8_ptr7, frame.slot_8c)) + delta) + 0x4e8)) = handle_ptr->u16_0;
            FUN_0008ebf8(GT_LOAD_P(LocalView_p2r9g_b01_00_00063de8_ptr7, frame.slot_8c), response, ((void *) handle_ptr) + 0x18);
            data_ptr = (void *) FUN_000d64dc(GT_LOAD_P(LocalView_p2r9g_b01_00_00063de8_tmp, frame.slot_5c)->u32_5ac, response);
            GT_STORE_P(*((GT_PTR32(void) *) (void *) ((((u8 *) context_ptr) + offset) + 0x568)), (void *) data_ptr);
            *((u16 *) (void *) ((((u8 *) context_ptr) + delta) + 0x508)) = *((u16 *) ((delta + position_ptr) + 0x1558));
            if (GT_LOAD_P(LocalView_p2r9g_b01_00_00063de8_tmp, frame.slot_6c) != 0)
            {
              entry_ptr = (void *) ((((u8 *) GT_LOAD_P(LocalView_p2r9g_b01_00_00063de8_ptr7, frame.slot_8c)) + frame.slot_50) + 0x368);
              target_ptr = (void *) ((((u8 *) GT_LOAD_P(LocalView_p2r9g_b01_00_00063de8_ptr7, frame.slot_8c)) + frame.slot_4c) + 0x58);
              slot_ptr = 0;
              owner_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b01_00_00063de8_tmp15, frame.slot_90);
              do
              {
                data_ptr = (void *) GT_LOAD_P(void, object_ptr->voidptr_28);
                slot_ptr = (void *) (((u8 *) slot_ptr) + 1);
                entry_ptr->u16_0 = object_ptr->u16_68;
                object_ptr = (void *) (((u8 *) object_ptr) + 4);
                GT_STORE_P(target_ptr->ptr_100 , (void *) data_ptr);
                aux_ptr = (void *) (((u8 *) ref_ptr) + 0x68);
                data_ptr = (void *) GT_LOAD_P(void, ref_ptr->voidptr_28);
                ref_ptr = (void *) (((u8 *) ref_ptr) + 4);
                entry_ptr->u16_80 = *aux_ptr;
                GT_STORE_P(target_ptr->ptr_0 , (void *) data_ptr);
                aux_ptr = (void *) (((u8 *) owner_ptr) + 0x68);
                data_ptr = (void *) GT_LOAD_P(void, owner_ptr->voidptr_28);
                owner_ptr = (void *) (((u8 *) owner_ptr) + 4);
                entry_ptr->u16_100 = *aux_ptr;
                entry_ptr = (void *) (((u8 *) entry_ptr) + 2);
                GT_STORE_P(target_ptr->ptr_200 , (void *) data_ptr);
                target_ptr = (void *) (((u8 *) target_ptr) + 4);
              }
              while (((void *) GT_LOAD_P(LocalView_p2r9g_b01_00_00063de8_tmp, frame.slot_6c)) != slot_ptr);
            }
            frame.slot_70 = frame.slot_70 + 1;
            GT_STORE_P(frame.slot_88 , (void *) (((u8 *) GT_LOAD_P(LocalView_p2r9g_b01_00_NestedView_00063de8_3, frame.slot_88)) + 2));
          }
          while (frame.slot_70 < item_ptr->s16_223a);
        }
        if (0 < ((s32) frame.slot_68))
        {
          index_i = 0;
          context_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b01_00_00063de8_ptr7, frame.slot_8c);
          offset_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b01_00_00063de8_ptr7, frame.slot_8c);
          do
          {
            node_ptr = (void *) ((__INTPTR_TYPE__) GT_LOAD_FN(Vcall_00063de8_5, GT_LOAD_P(Vtable_00063de8_obj1, ((LocalView_p2r9g_b01_00_00063de8_obj1 *) GT_LOAD_P(LocalView_p2r9g_b01_00_00063de8_tmp, frame.slot_58))->ptr_0)->ptr_1c)(GT_LOAD_P(LocalView_p2r9g_b01_00_00063de8_tmp, frame.slot_58), (void *) ((__INTPTR_TYPE__) index_i)));
            if (node_ptr != 0)
            {
              GT_LOAD_FN(Vcall_00063de8_8, GT_LOAD_P(Vtable_00063de8_ptr2, node_ptr->ptr_0)->ptr_10)(node_ptr, frame.slot_a8);
              context_ptr->u32_2288 = frame.slot_a8[0];
              context_ptr->u32_228c = frame.slot_a0;
            }
            node_ptr = (void *) ((__INTPTR_TYPE__) GT_LOAD_FN(Vcall_00063de8_5, GT_LOAD_P(Vtable_00063de8_obj1, ((LocalView_p2r9g_b01_00_00063de8_obj1 *) GT_LOAD_P(LocalView_p2r9g_b01_00_00063de8_tmp, frame.slot_58))->ptr_0)->ptr_18)(GT_LOAD_P(LocalView_p2r9g_b01_00_00063de8_tmp, frame.slot_58), (void *) ((__INTPTR_TYPE__) index_i)));
            if ((node_ptr == 0) || ((object_ptr = (void *) ((__INTPTR_TYPE__) GT_LOAD_FN(Vcall_00063de8_1, GT_LOAD_P(Vtable_00063de8_ptr2, node_ptr->ptr_0)->ptr_14)(node_ptr)), object_ptr == 0)))
            {
              *offset_ptr = 0;
            }
            else
            {
              call_ptr = (void *) ((__INTPTR_TYPE__) GT_LOAD_FN(Vcall_00063de8_1, GT_LOAD_P(Vtable_00063de8_ptr2, node_ptr->ptr_0)->ptr_44)(node_ptr));
              *offset_ptr = (u8) ((__UINTPTR_TYPE__) call_ptr);
              node_ptr = (void *) FUN_000d6588(*((u32 *) (((LocalView_p2r9g_b01_00_00063de8_tmp *) ((void *) GT_LOAD_P(LocalView_p2r9g_b01_00_00063de8_tmp, frame.slot_5c) + 0x5ac)))), index_i);
              if (node_ptr != 0)
              {
                data_ptr = (void *) ((__INTPTR_TYPE__) GT_LOAD_FN(Vcall_00063de8_1, GT_LOAD_P(Vtable_00063de8_ptr2, node_ptr->ptr_0)->ptr_50)(node_ptr));
                FUN_0008ebe0(GT_LOAD_P(LocalView_p2r9g_b01_00_00063de8_ptr7, frame.slot_8c), index_i, data_ptr);
                object_ptr = (void *) ((__INTPTR_TYPE__) GT_LOAD_FN(Vcall_00063de8_1, GT_LOAD_P(Vtable_00063de8_ptr2, node_ptr->ptr_0)->ptr_58)(node_ptr));
                if (object_ptr == 0)
                {
                  *((u32 *) (((LocalView_p2r9g_b01_00_00063de8_ptr7 *) ((void *) GT_LOAD_P(LocalView_p2r9g_b01_00_00063de8_ptr7, frame.slot_8c) + 0x14)))) = (*((u32 *) (((LocalView_p2r9g_b01_00_00063de8_ptr7 *) ((void *) GT_LOAD_P(LocalView_p2r9g_b01_00_00063de8_ptr7, frame.slot_8c) + 0x14))))) & (~(1 << (index_i & 0x1f)));
                }
                else
                {
                  *((u32 *) (((LocalView_p2r9g_b01_00_00063de8_ptr7 *) ((void *) GT_LOAD_P(LocalView_p2r9g_b01_00_00063de8_ptr7, frame.slot_8c) + 0x14)))) = (*((u32 *) (((LocalView_p2r9g_b01_00_00063de8_ptr7 *) ((void *) GT_LOAD_P(LocalView_p2r9g_b01_00_00063de8_ptr7, frame.slot_8c) + 0x14))))) | (1 << (index_i & 0x1f));
                }
              }
            }
            index_i = index_i + 1;
            offset_ptr = offset_ptr + 1;
            context_ptr = (void *) (((u8 *) context_ptr) + 8);
          }
          while (frame.slot_68 != (u32) index_i);
        }
        item_ptr = (LocalView_p2r9g_b01_00_00063de8_tmp2 *) ((__INTPTR_TYPE__) ((*((s32 *) (((LocalView_p2r9g_b01_00_00063de8_tmp *) ((void *) GT_LOAD_P(LocalView_p2r9g_b01_00_00063de8_tmp, frame.slot_5c) + 0x5ac))))) + 4));
        outcome = GT_LOAD_FN(Vcall_00063de8_6, GT_LOAD_P(Vtable_00063de8_obj1, ((LocalView_p2r9g_b01_00_00063de8_obj1 *) GT_LOAD_P(LocalView_p2r9g_b01_00_00063de8_tmp, frame.slot_58))->ptr_0)->ptr_38)(GT_LOAD_P(LocalView_p2r9g_b01_00_00063de8_tmp, frame.slot_58));
        *((u64 *) (((LocalView_p2r9g_b01_00_00063de8_ptr7 *) ((void *) GT_LOAD_P(LocalView_p2r9g_b01_00_00063de8_ptr7, frame.slot_8c) + 0x22a8)))) = outcome;
        value_ptr = (void *) FUN_000d22fc(item_ptr);
        ((u8 *) GT_LOAD_P(LocalView_p2r9g_b01_00_00063de8_ptr7, frame.slot_8c))[0xc] = (u8) ((__UINTPTR_TYPE__) value_ptr);
        value_ptr = (void *) FUN_000d2358(item_ptr);
        ((u8 *) GT_LOAD_P(LocalView_p2r9g_b01_00_00063de8_ptr7, frame.slot_8c))[0xd] = (u8) ((__UINTPTR_TYPE__) value_ptr);
        value_ptr = (void *) FUN_000d0c9c(item_ptr);
        ((u8 *) GT_LOAD_P(LocalView_p2r9g_b01_00_00063de8_ptr7, frame.slot_8c))[0xf] = (u8) ((__UINTPTR_TYPE__) value_ptr);
        value_ptr = (void *) ((__INTPTR_TYPE__) GT_LOAD_FN(Vcall_00063de8_1, GT_LOAD_P(Vtable_00063de8_obj1, ((LocalView_p2r9g_b01_00_00063de8_obj1 *) GT_LOAD_P(LocalView_p2r9g_b01_00_00063de8_tmp, frame.slot_58))->ptr_0)->ptr_44)(GT_LOAD_P(LocalView_p2r9g_b01_00_00063de8_tmp, frame.slot_58)));
        ((u8 *) GT_LOAD_P(LocalView_p2r9g_b01_00_00063de8_ptr7, frame.slot_8c))[0xe] = (u8) ((__UINTPTR_TYPE__) value_ptr);
        object_ptr = (void *) ((__INTPTR_TYPE__) GT_LOAD_FN(Vcall_00063de8_1, GT_LOAD_P(Vtable_00063de8_obj1, ((LocalView_p2r9g_b01_00_00063de8_obj1 *) GT_LOAD_P(LocalView_p2r9g_b01_00_00063de8_tmp, frame.slot_58))->ptr_0)->ptr_48)(GT_LOAD_P(LocalView_p2r9g_b01_00_00063de8_tmp, frame.slot_58)));
        if (object_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
        {
          object_ptr = (void *) ((__INTPTR_TYPE__) GT_LOAD_FN(Vcall_00063de8_1, GT_LOAD_P(Vtable_00063de8_obj1, ((LocalView_p2r9g_b01_00_00063de8_obj1 *) GT_LOAD_P(LocalView_p2r9g_b01_00_00063de8_tmp, frame.slot_58))->ptr_0)->ptr_4c)(GT_LOAD_P(LocalView_p2r9g_b01_00_00063de8_tmp, frame.slot_58)));
          value_ptr = (void *) ((__INTPTR_TYPE__) 1);
          if (object_ptr == 0)
          {
            value_ptr = 0;
          }
        }
        else
        {
          value_ptr = 0;
        }
        ((u8 *) GT_LOAD_P(LocalView_p2r9g_b01_00_00063de8_ptr7, frame.slot_8c))[0x10] = (u8) ((__UINTPTR_TYPE__) value_ptr);
        object_ptr = (void *) FUN_000d22fc(item_ptr);
        ((u8 *) GT_LOAD_P(LocalView_p2r9g_b01_00_00063de8_ptr7, frame.slot_8c))[0x11] = object_ptr == ((void *) ((__INTPTR_TYPE__) 2));
        value_ptr = (void *) FUN_000d0c84(item_ptr);
        ((u8 *) GT_LOAD_P(LocalView_p2r9g_b01_00_00063de8_ptr7, frame.slot_8c))[0x12] = (u8) ((__UINTPTR_TYPE__) value_ptr);
        temp_ptr = (void *) ((__INTPTR_TYPE__) *((u8 *) ((__INTPTR_TYPE__) ((*((s32 *) (((LocalView_p2r9g_b01_00_00063de8_tmp *) ((void *) GT_LOAD_P(LocalView_p2r9g_b01_00_00063de8_tmp, frame.slot_5c) + 0x5ac))))) + 0x624))));
        ((u8 *) GT_LOAD_P(LocalView_p2r9g_b01_00_00063de8_ptr7, frame.slot_8c))[0x22b0] = (u8) ((__UINTPTR_TYPE__) temp_ptr);
        if (temp_ptr == ((void *) ((__INTPTR_TYPE__) '\0')))
        {
          *((u32 *) (((LocalView_p2r9g_b01_00_00063de8_ptr7 *) ((void *) GT_LOAD_P(LocalView_p2r9g_b01_00_00063de8_ptr7, frame.slot_8c) + 0x263c)))) = 0;
        }
        else
        {
          node_ptr = (void *) ((__INTPTR_TYPE__) GT_LOAD_FN(Vcall_00063de8_7, GT_LOAD_P(Vtable_00063de8_obj2, ((LocalView_p2r9g_b01_00_00063de8_obj2 *) GT_LOAD_P(LocalView_p2r9g_b01_00_00063de8_ptr2, frame.slot_54))->ptr_0)->ptr_c)(GT_LOAD_P(LocalView_p2r9g_b01_00_00063de8_ptr2, frame.slot_54), 0, 0));
          node_ptr = (void *) ((__INTPTR_TYPE__) GT_LOAD_FN(Vcall_00063de8_9, GT_LOAD_P(Vtable_00063de8_ptr2, node_ptr->ptr_0)->ptr_c)(node_ptr, 0));
          index = (s32) GT_LOAD_FN(Vcall_00063de8_1, GT_LOAD_P(Vtable_00063de8_ptr2, node_ptr->ptr_0)->ptr_64)(node_ptr);
          if (index != -1)
          {
            scan_ptr = 0;
            node_ptr = (void *) ((__INTPTR_TYPE__) GT_LOAD_FN(Vcall_00063de8_5, GT_LOAD_P(Vtable_00063de8_obj1, ((LocalView_p2r9g_b01_00_00063de8_obj1 *) GT_LOAD_P(LocalView_p2r9g_b01_00_00063de8_tmp, frame.slot_58))->ptr_0)->ptr_18)(GT_LOAD_P(LocalView_p2r9g_b01_00_00063de8_tmp, frame.slot_58), (void *) ((__INTPTR_TYPE__) index)));
            data_ptr = gt_ptr_from_u32(gt_fpu_bits(GT_LOAD_FN(Vcall_00063de8_1_f, GT_LOAD_P(Vtable_00063de8_ptr2, node_ptr->ptr_0)->ptr_50)(node_ptr)));
            value_f = FUN_000d6460(*((u32 *) (((LocalView_p2r9g_b01_00_00063de8_tmp *) ((void *) GT_LOAD_P(LocalView_p2r9g_b01_00_00063de8_tmp, frame.slot_5c) + 0x5ac)))));
            cursor = 0;
            if (0 < ((s32) frame.slot_68))
            {
              weight_f = 0.0f;
              cursor = 0;
              walk_ptr = scan_ptr;
              scan_ptr = 0;
              do
              {
                node_ptr = (void *) ((__INTPTR_TYPE__) GT_LOAD_FN(Vcall_00063de8_5, GT_LOAD_P(Vtable_00063de8_obj1, ((LocalView_p2r9g_b01_00_00063de8_obj1 *) GT_LOAD_P(LocalView_p2r9g_b01_00_00063de8_tmp, frame.slot_58))->ptr_0)->ptr_18)(GT_LOAD_P(LocalView_p2r9g_b01_00_00063de8_tmp, frame.slot_58), walk_ptr));
                ratio_f = GT_LOAD_FN(Vcall_00063de8_1_f, GT_LOAD_P(Vtable_00063de8_ptr2, node_ptr->ptr_0)->ptr_50)(node_ptr);
                factor_f = (float) FUN_000636b0(gt_fpu_from_bits(gt_u32_from_ptr(data_ptr)), ratio_f, value_f);
                if (((s32) ((__INTPTR_TYPE__) walk_ptr)) != index)
                {
                  node_ptr = (void *) ((__INTPTR_TYPE__) GT_LOAD_FN(Vcall_00063de8_5, GT_LOAD_P(Vtable_00063de8_obj1, ((LocalView_p2r9g_b01_00_00063de8_obj1 *) GT_LOAD_P(LocalView_p2r9g_b01_00_00063de8_tmp, frame.slot_58))->ptr_0)->ptr_18)(GT_LOAD_P(LocalView_p2r9g_b01_00_00063de8_tmp, frame.slot_58), walk_ptr));
                  object_ptr = (void *) ((__INTPTR_TYPE__) GT_LOAD_FN(Vcall_00063de8_1, GT_LOAD_P(Vtable_00063de8_ptr2, node_ptr->ptr_0)->ptr_54)(node_ptr));
                  if (object_ptr == 0)
                  {
                    item_ptr = (LocalView_p2r9g_b01_00_00063de8_tmp2 *) ((__INTPTR_TYPE__) (((s32) ((__INTPTR_TYPE__) cursor)) * 8));
                    object_ptr = (LocalView_p2r9g_b01_00_00063de8_tmp *) ((__INTPTR_TYPE__) (((s32) ((__INTPTR_TYPE__) scan_ptr)) * 8));
                    if (factor_f < weight_f)
                    {
                      cursor = cursor + 1;
                      *((float *) gt_ptr_from_u32(((u32) (*((s32 *) (((LocalView_p2r9g_b01_00_00063de8_tmp *) gt_ptr_from_u32(gt_u32_from_ptr(GT_LOAD_P(LocalView_p2r9g_b01_00_00063de8_tmp, frame.slot_5c)) + 0x4270)))))) + gt_u32_from_ptr(item_ptr))) = factor_f;
                      GT_STORE_P(*((GT_PTR32(void) *) gt_ptr_from_u32(((u32) (*((s32 *) (((LocalView_p2r9g_b01_00_00063de8_tmp *) gt_ptr_from_u32(gt_u32_from_ptr(GT_LOAD_P(LocalView_p2r9g_b01_00_00063de8_tmp, frame.slot_5c)) + 0x4270)))))) + gt_u32_from_ptr(item_ptr) + 4)), (void *) walk_ptr);
                    }
                    else
                    {
                      scan_ptr = scan_ptr + 1;
                      *((float *) gt_ptr_from_u32(((u32) (*((s32 *) (((LocalView_p2r9g_b01_00_00063de8_tmp *) gt_ptr_from_u32(gt_u32_from_ptr(GT_LOAD_P(LocalView_p2r9g_b01_00_00063de8_tmp, frame.slot_5c)) + 0x427c)))))) + gt_u32_from_ptr(object_ptr))) = GenNegF(factor_f);
                      GT_STORE_P(*((GT_PTR32(void) *) gt_ptr_from_u32(((u32) (*((s32 *) (((LocalView_p2r9g_b01_00_00063de8_tmp *) gt_ptr_from_u32(gt_u32_from_ptr(GT_LOAD_P(LocalView_p2r9g_b01_00_00063de8_tmp, frame.slot_5c)) + 0x427c)))))) + gt_u32_from_ptr(object_ptr) + 4)), (void *) walk_ptr);
                    }
                  }
                }
                walk_ptr = walk_ptr + 1;
              }
              while (frame.slot_68 != ((u32) ((__UINTPTR_TYPE__) walk_ptr)));
            }
            object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b01_00_00063de8_tmp, frame.slot_5c);
            node_ptr = (void *) (((LocalView_p2r9g_b01_00_00063de8_tmp *) ((void *) GT_LOAD_P(LocalView_p2r9g_b01_00_00063de8_tmp, frame.slot_5c) + 0x4270)));
            item_ptr = GT_LOAD_P(void, *((GT_PTR32(void) *) (((LocalView_p2r9g_b01_00_00063de8_tmp *) ((void *) GT_LOAD_P(LocalView_p2r9g_b01_00_00063de8_tmp, frame.slot_5c) + 0x4274)))));
            frame.slot_b0 = 0;
            walk_ptr = (void *) ((__INTPTR_TYPE__) (((u32) (((s32) (((s32) ((__INTPTR_TYPE__) item_ptr)) - (*((s32 *) (((LocalView_p2r9g_b01_00_00063de8_tmp *) ((void *) GT_LOAD_P(LocalView_p2r9g_b01_00_00063de8_tmp, frame.slot_5c) + 0x4270))))))) >> 3))));
            frame.slot_ac = 0;
            if (((s32) (__INTPTR_TYPE__) (cursor)) < ((s32) (__INTPTR_TYPE__) (walk_ptr)))
            {
              FUN_fixf3244a_0038cdb0(node_ptr, (*((s32 *) (((LocalView_p2r9g_b01_00_00063de8_tmp *) ((void *) GT_LOAD_P(LocalView_p2r9g_b01_00_00063de8_tmp, frame.slot_5c) + 0x4270))))) + (((s32) ((__INTPTR_TYPE__) cursor)) * 8), item_ptr);
            }
            else
            {
              fn_str_vector_m_fill_insert_0038f1bc(node_ptr, item_ptr, ((u8 *) cursor) - ((u8 *) walk_ptr), &frame.slot_b0);
            }
            item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b01_00_00063de8_tmp, frame.slot_5c);
            link_ptr = (void *) (((LocalView_p2r9g_b01_00_00063de8_tmp *) ((void *) GT_LOAD_P(LocalView_p2r9g_b01_00_00063de8_tmp, frame.slot_5c) + 0x427c)));
            position_ptr = GT_LOAD_P(void, *((GT_PTR32(void) *) (((LocalView_p2r9g_b01_00_00063de8_tmp *) ((void *) GT_LOAD_P(LocalView_p2r9g_b01_00_00063de8_tmp, frame.slot_5c) + 0x4280)))));
            frame.slot_b8 = 0;
            cursor = (void *) ((__INTPTR_TYPE__) (((u32) (((s32) (((s32) ((__INTPTR_TYPE__) position_ptr)) - (*((s32 *) (((LocalView_p2r9g_b01_00_00063de8_tmp *) ((void *) GT_LOAD_P(LocalView_p2r9g_b01_00_00063de8_tmp, frame.slot_5c) + 0x427c))))))) >> 3))));
            frame.slot_b4 = 0;
            if (((s32) (__INTPTR_TYPE__) (scan_ptr)) < ((s32) (__INTPTR_TYPE__) (cursor)))
            {
              FUN_3a7d_fix934e03_0038cdb0(link_ptr, (*((s32 *) (((LocalView_p2r9g_b01_00_00063de8_tmp *) ((void *) GT_LOAD_P(LocalView_p2r9g_b01_00_00063de8_tmp, frame.slot_5c) + 0x427c))))) + (((s32) ((__INTPTR_TYPE__) scan_ptr)) * 8), position_ptr);
              position_ptr = (void *) GT_LOAD_P(void, node_ptr->voidptr_0);
            }
            else
            {
              fn_str_vector_m_fill_insert_0038f1bc(link_ptr, position_ptr, ((u8 *) scan_ptr) - ((u8 *) cursor), &frame.slot_b8);
              position_ptr = (void *) GT_LOAD_P(void, node_ptr->voidptr_0);
            }
            object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b01_00_00063de8_tmp, object_ptr->ptr_4274);
            if (position_ptr != object_ptr)
            {
              slot_ptr = (LocalView_p2r9g_b01_00_00063de8_tmp5 *) ((__INTPTR_TYPE__) ((((u8 *) object_ptr) - ((u8 *) position_ptr)) >> 3));
              ref_ptr = 0;
              if (slot_ptr != ((void *) ((__INTPTR_TYPE__) 1)))
              {
                do
                {
                  slot_ptr = (LocalView_p2r9g_b01_00_00063de8_tmp5 *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) slot_ptr)) >> 1));
                  ref_ptr = (void *) (((u8 *) ref_ptr) + 1);
                }
                while (slot_ptr != ((void *) ((__INTPTR_TYPE__) 1)));
                ref_ptr = (LocalView_p2r9g_b01_00_00063de8_tmp15 *) ((__INTPTR_TYPE__) (((s32) ((__INTPTR_TYPE__) ref_ptr)) * 2));
              }
              FUN_0038ef48(position_ptr, object_ptr, ref_ptr);
              FUN_0038ed1c(position_ptr, object_ptr);
            }
            position_ptr = (void *) GT_LOAD_P(void, link_ptr->voidptr_0);
            object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b01_00_00063de8_tmp, item_ptr->ptr_4280);
            if (position_ptr != object_ptr)
            {
              item_ptr = (LocalView_p2r9g_b01_00_00063de8_tmp2 *) ((__INTPTR_TYPE__) ((((u8 *) object_ptr) - ((u8 *) position_ptr)) >> 3));
              slot_ptr = 0;
              if (item_ptr != ((void *) ((__INTPTR_TYPE__) 1)))
              {
                do
                {
                  item_ptr = (LocalView_p2r9g_b01_00_00063de8_tmp2 *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) item_ptr)) >> 1));
                  slot_ptr = (void *) (((u8 *) slot_ptr) + 1);
                }
                while (item_ptr != ((void *) ((__INTPTR_TYPE__) 1)));
                slot_ptr = (LocalView_p2r9g_b01_00_00063de8_tmp5 *) ((__INTPTR_TYPE__) (((s32) ((__INTPTR_TYPE__) slot_ptr)) * 2));
              }
              FUN_0038ef48(position_ptr, object_ptr, slot_ptr);
              FUN_0038ed1c(position_ptr, object_ptr);
            }
            frame.slot_bc = 0;
            frame.slot_c0 = 0;
            FUN_000636f0(GT_LOAD_P(LocalView_p2r9g_b01_00_00063de8_tmp, frame.slot_5c), GT_LOAD_P(LocalView_p2r9g_b01_00_00063de8_tmp, frame.slot_58), node_ptr, &frame.slot_bc, &frame.slot_c0, index);
            FUN_000636f0(GT_LOAD_P(LocalView_p2r9g_b01_00_00063de8_tmp, frame.slot_5c), GT_LOAD_P(LocalView_p2r9g_b01_00_00063de8_tmp, frame.slot_58), link_ptr, &frame.slot_bc, &frame.slot_c0, index);
            *((u32 *) (((LocalView_p2r9g_b01_00_00063de8_ptr7 *) ((void *) GT_LOAD_P(LocalView_p2r9g_b01_00_00063de8_ptr7, frame.slot_8c) + 0x263c)))) = frame.slot_bc;
          }
        }
        state_ptr = (void *) FUN_000c7fd4();
        ((u8 *) GT_LOAD_P(LocalView_p2r9g_b01_00_00063de8_ptr7, frame.slot_8c))[0x26a4] = 1;
        target_ptr = (void *) FUN_000c7938(state_ptr);
        GT_STORE_P(frame.slot_60 , (void *) (((LocalView_p2r9g_b01_00_00063de8_tmp *) ((void *) GT_LOAD_P(LocalView_p2r9g_b01_00_00063de8_tmp, frame.slot_5c) + 0x3f88))));
        *((u32 *) (((LocalView_p2r9g_b01_00_00063de8_ptr7 *) ((void *) GT_LOAD_P(LocalView_p2r9g_b01_00_00063de8_ptr7, frame.slot_8c) + 0x26a8)))) = target_ptr->u32_0;
        *((u32 *) (((LocalView_p2r9g_b01_00_00063de8_ptr7 *) ((void *) GT_LOAD_P(LocalView_p2r9g_b01_00_00063de8_ptr7, frame.slot_8c) + 0x26ac)))) = target_ptr->u32_4;
        *((u32 *) (((LocalView_p2r9g_b01_00_00063de8_ptr7 *) ((void *) GT_LOAD_P(LocalView_p2r9g_b01_00_00063de8_ptr7, frame.slot_8c) + 0x26b0)))) = target_ptr->u32_8;
        target_ptr = (void *) FUN_000c751c(state_ptr);
        *((u32 *) (((LocalView_p2r9g_b01_00_00063de8_ptr7 *) ((void *) GT_LOAD_P(LocalView_p2r9g_b01_00_00063de8_ptr7, frame.slot_8c) + 0x26b4)))) = target_ptr->u32_0;
        *((u32 *) (((LocalView_p2r9g_b01_00_00063de8_ptr7 *) ((void *) GT_LOAD_P(LocalView_p2r9g_b01_00_00063de8_ptr7, frame.slot_8c) + 0x26b8)))) = target_ptr->u32_4;
        *((u32 *) (((LocalView_p2r9g_b01_00_00063de8_ptr7 *) ((void *) GT_LOAD_P(LocalView_p2r9g_b01_00_00063de8_ptr7, frame.slot_8c) + 0x26bc)))) = target_ptr->u32_8;
        data_ptr = (void *) gt_ptr_from_u32(gt_fpu_bits(FUN_000c74fc(state_ptr)));
        GT_STORE_P(*((GT_PTR32(void) *) (((LocalView_p2r9g_b01_00_00063de8_ptr7 *) ((void *) GT_LOAD_P(LocalView_p2r9g_b01_00_00063de8_ptr7, frame.slot_8c) + 0x26c4)))), (void *) data_ptr);
        node_ptr = (void *) FUN_0009014c(GT_LOAD_P(LocalView_p2r9g_b01_00_00063de8_ptr8, frame.slot_60));
        if ((node_ptr->s32_0 == 1) || ((node_ptr = (void *) FUN_0009014c(GT_LOAD_P(LocalView_p2r9g_b01_00_00063de8_ptr8, frame.slot_60)), node_ptr->s32_0 == 2)))
        {
          ((u8 *) GT_LOAD_P(LocalView_p2r9g_b01_00_00063de8_ptr7, frame.slot_8c))[0x26c8] = 1;
        }
        else
        {
          ((u8 *) GT_LOAD_P(LocalView_p2r9g_b01_00_00063de8_ptr7, frame.slot_8c))[0x26c8] = 0;
        }
        frame.slot_74 = 0;
        while (object_ptr = (void *) FUN_0008f674(work_ptr), ((u32) frame.slot_74) < ((u32) ((__UINTPTR_TYPE__) object_ptr)))
        {
          entry_ptr = (void *) FUN_0008f7a8(work_ptr, frame.slot_74);
          node_ptr = (void *) ((__INTPTR_TYPE__) GT_LOAD_FN(Vcall_00063de8_7, GT_LOAD_P(Vtable_00063de8_obj2, ((LocalView_p2r9g_b01_00_00063de8_obj2 *) GT_LOAD_P(LocalView_p2r9g_b01_00_00063de8_ptr2, frame.slot_54))->ptr_0)->ptr_c)(GT_LOAD_P(LocalView_p2r9g_b01_00_00063de8_ptr2, frame.slot_54), frame.slot_74, 0));
          GT_STORE_P(frame.slot_78 , (void *) ((__INTPTR_TYPE__) GT_LOAD_FN(Vcall_00063de8_9, GT_LOAD_P(Vtable_00063de8_ptr2, node_ptr->ptr_0)->ptr_c)(node_ptr, 0)));
          object_ptr = (void *) ((__INTPTR_TYPE__) GT_LOAD_FN(Vcall_00063de8_1, GT_LOAD_P(Vtable_00063de8_obj3, ((LocalView_p2r9g_b01_00_00063de8_obj3 *) GT_LOAD_P(LocalView_p2r9g_b01_00_00063de8_tmp, frame.slot_78))->ptr_0)->ptr_64)(GT_LOAD_P(LocalView_p2r9g_b01_00_00063de8_tmp, frame.slot_78)));
          node_ptr = (void *) ((__INTPTR_TYPE__) GT_LOAD_FN(Vcall_00063de8_5, GT_LOAD_P(Vtable_00063de8_obj1, ((LocalView_p2r9g_b01_00_00063de8_obj1 *) GT_LOAD_P(LocalView_p2r9g_b01_00_00063de8_tmp, frame.slot_58))->ptr_0)->ptr_18)(GT_LOAD_P(LocalView_p2r9g_b01_00_00063de8_tmp, frame.slot_58), object_ptr));
          if (node_ptr == 0)
          {
            object_ptr = 0;
            node_ptr = (void *) ((__INTPTR_TYPE__) GT_LOAD_FN(Vcall_00063de8_5, GT_LOAD_P(Vtable_00063de8_obj1, ((LocalView_p2r9g_b01_00_00063de8_obj1 *) GT_LOAD_P(LocalView_p2r9g_b01_00_00063de8_tmp, frame.slot_58))->ptr_0)->ptr_18)(GT_LOAD_P(LocalView_p2r9g_b01_00_00063de8_tmp, frame.slot_58), 0));
            if (node_ptr != 0)
              goto label_2;
          }
          else
          {
            if (((s32) ((__UINTPTR_TYPE__) object_ptr)) < 0)
            {
              object_ptr = (void *) FUN_0008f684(work_ptr, frame.slot_74);
              item_ptr = (void *) GT_LOAD_P(void, node_ptr->voidptr_0);
            }
            else
            {
              label_2:
              FUN_0008f68c(work_ptr, frame.slot_74, object_ptr);

              item_ptr = (void *) GT_LOAD_P(void, node_ptr->voidptr_0);
            }
            value_ptr = (void *) ((__INTPTR_TYPE__) GT_LOAD_FN(Vcall_00063de8_1, GT_LOAD_P(Vtable_00063de8_ptr2, node_ptr->ptr_0)->ptr_60)(node_ptr));
            ((u8 *) entry_ptr)[0x147] = (u8) ((__UINTPTR_TYPE__) value_ptr);
            value_ptr = (void *) ((__INTPTR_TYPE__) GT_LOAD_FN(Vcall_00063de8_1, GT_LOAD_P(Vtable_00063de8_ptr2, node_ptr->ptr_0)->ptr_48)(node_ptr));
            ((u8 *) entry_ptr)[0x142] = (u8) ((__UINTPTR_TYPE__) value_ptr);
            entry_ptr->u32_38 = entry_ptr->u32_38 & 0xfffffe00;
            entry_ptr->u32_3c = 0;
            entry_ptr->f32_40 = GenBitsF32((u32) 0);
            entry_ptr->u32_44 = 0;
            entry_ptr->u32_48 = 0;
            item_ptr = (void *) ((__INTPTR_TYPE__) GT_LOAD_FN(Vcall_00063de8_5, GT_LOAD_P(Vtable_00063de8_obj1, ((LocalView_p2r9g_b01_00_00063de8_obj1 *) GT_LOAD_P(LocalView_p2r9g_b01_00_00063de8_tmp, frame.slot_58))->ptr_0)->ptr_1c)(GT_LOAD_P(LocalView_p2r9g_b01_00_00063de8_tmp, frame.slot_58), object_ptr));
            if (item_ptr == 0)
            {
              entry_ptr->u8_3 = 0;
            }
            else
            {
              link_ptr = (void *) FUN_0038b080(item_ptr);
              if (link_ptr != 0)
              {
                entry_ptr->u8_3 = 1;
                if ((*((s32 *) (((LocalView_p2r9g_b01_00_00063de8_tmp *) ((void *) GT_LOAD_P(LocalView_p2r9g_b01_00_00063de8_tmp, frame.slot_5c) + 0x5ac))))) == 0)
                {
                  object_ptr = (void *) GT_LOAD_P(void, link_ptr->voidptr_0);
                }
                else
                {
                  item_ptr = (void *) FUN_000d5e58(gt_ptr_from_u32(*((u32 *) (((void *) GT_LOAD_P(LocalView_p2r9g_b01_00_00063de8_tmp, frame.slot_5c)) + 0x5ac))));
                  if (item_ptr == 0)
                  {
                    object_ptr = (void *) GT_LOAD_P(void, link_ptr->voidptr_0);
                  }
                  else
                  {
                    data_ptr = (void *) FUN_000d8d28(*((u32 *) (((LocalView_p2r9g_b01_00_00063de8_tmp *) ((void *) GT_LOAD_P(LocalView_p2r9g_b01_00_00063de8_tmp, frame.slot_5c) + 0x5ac)))), object_ptr);
                    record_ptr = (void *) FUN_78d2_000d6588(*((u32 *) (((LocalView_p2r9g_b01_00_00063de8_tmp *) ((void *) GT_LOAD_P(LocalView_p2r9g_b01_00_00063de8_tmp, frame.slot_5c) + 0x5ac)))), object_ptr);
                    if (record_ptr == 0)
                    {
                      object_ptr = (void *) GT_LOAD_P(void, link_ptr->voidptr_0);
                    }
                    else
                    {
                      GT_STORE_P(frame.slot_7c , (u8 *) ((__INTPTR_TYPE__) GT_LOAD_FN(Vcall_00063de8_1, GT_LOAD_P(Vtable_00063de8_ptr3, record_ptr->ptr_0)->ptr_7c)(record_ptr)));
                      if ((GT_LOAD_P(u8, frame.slot_7c) != 0) && ((frame.slot_80 = FUN_001277e0(GT_LOAD_P(u8, frame.slot_7c)), 0 < frame.slot_80)))
                      {
                        object_ptr = (void *) FUN_0009fb8c(data_ptr, 0xffffffff);
                        if (((u32) ((__UINTPTR_TYPE__) object_ptr)) < ((u32) frame.slot_80))
                        {
                          object_ptr = (void *) GT_LOAD_P(void, link_ptr->voidptr_0);
                          goto label_3;
                        }
                        /* both callees return integers in v0; the words are kept as raw bits */
                        value_f = GenBitsF32(FUN_0009fbac(data_ptr, frame.slot_80, &frame.slot_c0, &frame.slot_bc));
                        scale_f = GenBitsF32((u32) ((__UINTPTR_TYPE__) FUN_0009fb8c(data_ptr, frame.slot_80)));
                        frame.slot_64 = (u32) (*((u8 *) (GT_LOAD_P(u8, frame.slot_7c) + 0x17)));
                        word = *((u8 *) (GT_LOAD_P(u8, frame.slot_7c) + 0x14));
                        data_word = *((u8 *) (GT_LOAD_P(u8, frame.slot_7c) + 0x15));
                        field_value = *((u8 *) (GT_LOAD_P(u8, frame.slot_7c) + 0x16));
                        scan_ptr = (void *) FUN_00127768(GT_LOAD_P(u8, frame.slot_7c));
                        GT_STORE_P(entry_ptr->voidptr_38 , (void *) ((__INTPTR_TYPE__) ((s32) (((((((entry_ptr->u32_38 & 0xfffffe00) | ((word & 1) << 4)) | ((data_word & 1) << 5)) | ((field_value & 1) << 6)) | ((frame.slot_64 & 1) << 7)) | (((u32) ((__UINTPTR_TYPE__) scan_ptr)) & 0xf)) | ((gt_fpu_bits(scale_f) & 1) << 8)))));
                        entry_ptr->f32_40 = value_f;
                        entry_ptr->s32_3c = frame.slot_80;
                        entry_ptr->u32_44 = frame.slot_c0;
                        entry_ptr->u32_48 = frame.slot_bc;
                      }
                      object_ptr = (void *) GT_LOAD_P(void, link_ptr->voidptr_0);
                    }
                  }
                }
                label_3:
                data_ptr = gt_ptr_from_u32(gt_fpu_bits(GT_LOAD_FN(Vcall_00063de8_1_f, GT_LOAD_P(Vtable_00063de8_ptr8, link_ptr->ptr_0)->ptr_7c)(link_ptr)));

                object_ptr = (void *) ((__INTPTR_TYPE__) GT_LOAD_FN(Vcall_00063de8_1, GT_LOAD_P(Vtable_00063de8_ptr8, link_ptr->ptr_0)->ptr_80)(link_ptr));
                item_ptr = (void *) ((__INTPTR_TYPE__) GT_LOAD_FN(Vcall_00063de8_1, GT_LOAD_P(Vtable_00063de8_ptr8, link_ptr->ptr_0)->ptr_84)(link_ptr));
                GT_STORE_P(entry_ptr->ptr_8 , (void *) data_ptr);
                entry_ptr->u16_e = (s16) gt_fpu_trunc_w((float) ((__INTPTR_TYPE__) item_ptr));
                entry_ptr->u16_c = (s16) gt_fpu_trunc_w((float) ((__INTPTR_TYPE__) object_ptr));
                object_ptr = (void *) ((__INTPTR_TYPE__) GT_LOAD_FN(Vcall_00063de8_1, GT_LOAD_P(Vtable_00063de8_ptr8, link_ptr->ptr_0)->ptr_94)(link_ptr));
                weight_f = (float) GT_LOAD_FN(Vcall_00063de8_10, GT_LOAD_P(Vtable_00063de8_ptr8, link_ptr->ptr_0)->ptr_90)(link_ptr);
                item_ptr = (void *) ((__INTPTR_TYPE__) GT_LOAD_FN(Vcall_00063de8_1, GT_LOAD_P(Vtable_00063de8_ptr8, link_ptr->ptr_0)->ptr_98)(link_ptr));
                if (object_ptr != 0)
                {
                  weight_f = GenDivF(weight_f, 1.609344f);
                }
                entry_ptr->s8_13a = (s8) ((__INTPTR_TYPE__) object_ptr);
                frame.slot_84 = 1;
                entry_ptr->f32_10 = GenMulF(weight_f, 3.6f);
                entry_ptr->u16_14 = (s16) gt_fpu_trunc_w((float) ((__INTPTR_TYPE__) item_ptr));
                data_ptr = gt_ptr_from_u32(gt_fpu_bits(GT_LOAD_FN(Vcall_00063de8_1_f, GT_LOAD_P(Vtable_00063de8_ptr8, link_ptr->ptr_0)->ptr_68)(link_ptr)));
                value_f = GT_LOAD_FN(Vcall_00063de8_1_f, GT_LOAD_P(Vtable_00063de8_ptr8, link_ptr->ptr_0)->ptr_6c)(link_ptr);
                ratio_f = GT_LOAD_FN(Vcall_00063de8_1_f, GT_LOAD_P(Vtable_00063de8_ptr8, link_ptr->ptr_0)->ptr_70)(link_ptr);
                entry_ptr->f32_20 = ratio_f;
                entry_ptr->f32_1c = value_f;
                GT_STORE_P(entry_ptr->ptr_18 , (void *) data_ptr);
                data_ptr = gt_ptr_from_u32(gt_fpu_bits(GT_LOAD_FN(Vcall_00063de8_1_f, GT_LOAD_P(Vtable_00063de8_ptr8, link_ptr->ptr_0)->ptr_58)(link_ptr)));
                value_f = GT_LOAD_FN(Vcall_00063de8_1_f, GT_LOAD_P(Vtable_00063de8_ptr8, link_ptr->ptr_0)->ptr_5c)(link_ptr);
                entry_ptr->f32_28 = value_f;
                GT_STORE_P(entry_ptr->ptr_24 , (void *) data_ptr);
                data_ptr = gt_ptr_from_u32(gt_fpu_bits(GT_LOAD_FN(Vcall_00063de8_1_f, GT_LOAD_P(Vtable_00063de8_ptr8, link_ptr->ptr_0)->ptr_e0)(link_ptr)));
                GT_STORE_P(entry_ptr->ptr_2c , (void *) data_ptr);
                data_ptr = gt_ptr_from_u32(gt_fpu_bits(GT_LOAD_FN(Vcall_00063de8_1_f, GT_LOAD_P(Vtable_00063de8_ptr8, link_ptr->ptr_0)->ptr_e4)(link_ptr)));
                GT_STORE_P(entry_ptr->ptr_30 , (void *) data_ptr);
                value_ptr = (void *) ((__INTPTR_TYPE__) GT_LOAD_FN(Vcall_00063de8_1, GT_LOAD_P(Vtable_00063de8_ptr8, link_ptr->ptr_0)->ptr_b4)(link_ptr));
                result = GT_LOAD_FN(Vcall_00063de8_11, GT_LOAD_P(Vtable_00063de8_ptr8, link_ptr->ptr_0)->ptr_bc)(link_ptr);
                call_result = GT_LOAD_FN(Vcall_00063de8_11, GT_LOAD_P(Vtable_00063de8_ptr8, link_ptr->ptr_0)->ptr_b8)(link_ptr);
                out_value = GT_LOAD_FN(Vcall_00063de8_11, GT_LOAD_P(Vtable_00063de8_ptr8, link_ptr->ptr_0)->ptr_cc)(link_ptr);
                entry_ptr->u8_137 = out_value;
                *((u8 *) entry_ptr + 0x134) = (u8) (__UINTPTR_TYPE__) value_ptr;
                entry_ptr->u8_135 = result;
                entry_ptr->u8_138 = call_result;
                value_ptr = (void *) ((__INTPTR_TYPE__) GT_LOAD_FN(Vcall_00063de8_1, GT_LOAD_P(Vtable_00063de8_ptr8, link_ptr->ptr_0)->ptr_c0)(link_ptr));
                result = GT_LOAD_FN(Vcall_00063de8_11, GT_LOAD_P(Vtable_00063de8_ptr8, link_ptr->ptr_0)->ptr_c8)(link_ptr);
                call_result = GT_LOAD_FN(Vcall_00063de8_11, GT_LOAD_P(Vtable_00063de8_ptr8, link_ptr->ptr_0)->ptr_d0)(link_ptr);
                out_value = GT_LOAD_FN(Vcall_00063de8_11, GT_LOAD_P(Vtable_00063de8_ptr8, link_ptr->ptr_0)->ptr_d4)(link_ptr);
                status_value = GT_LOAD_FN(Vcall_00063de8_11, GT_LOAD_P(Vtable_00063de8_ptr8, link_ptr->ptr_0)->ptr_d8)(link_ptr);
                op_result = GT_LOAD_FN(Vcall_00063de8_11, GT_LOAD_P(Vtable_00063de8_ptr8, link_ptr->ptr_0)->ptr_dc)(link_ptr);
                entry_ptr->u8_140 = op_result;
                *((u8 *) entry_ptr + 0x13b) = (u8) (__UINTPTR_TYPE__) value_ptr;
                entry_ptr->u8_13c = result;
                entry_ptr->u8_13d = call_result;
                entry_ptr->u8_13e = out_value;
                entry_ptr->u8_13f = status_value;
                value_ptr = (void *) ((__INTPTR_TYPE__) GT_LOAD_FN(Vcall_00063de8_1, GT_LOAD_P(Vtable_00063de8_ptr2, node_ptr->ptr_0)->ptr_4c)(node_ptr));
                *((u8 *) entry_ptr + 0x141) = (u8) (__UINTPTR_TYPE__) value_ptr;
                object_ptr = (void *) ((__INTPTR_TYPE__) GT_LOAD_FN(Vcall_00063de8_1, GT_LOAD_P(Vtable_00063de8_obj3, ((LocalView_p2r9g_b01_00_00063de8_obj3 *) GT_LOAD_P(LocalView_p2r9g_b01_00_00063de8_tmp, frame.slot_78))->ptr_0)->ptr_60)(GT_LOAD_P(LocalView_p2r9g_b01_00_00063de8_tmp, frame.slot_78)));
                if (object_ptr != ((void *) ((__INTPTR_TYPE__) 1)))
                {
                  if (((u32) ((__UINTPTR_TYPE__) object_ptr)) < 2)
                  {
                    frame.slot_84 = 0;
                    if (object_ptr != 0)
                      goto label_4;
                  }
                  else
                  {
                    frame.slot_84 = 2;
                    if (1 < ((u32) (((s32) ((__INTPTR_TYPE__) object_ptr)) - 3U)))
                    {
                      label_4:
                      frame.slot_84 = 3;

                    }
                  }
                }
                computed = GT_LOAD_FN(Vcall_00063de8_1, GT_LOAD_P(Vtable_00063de8_obj3, ((LocalView_p2r9g_b01_00_00063de8_obj3 *) GT_LOAD_P(LocalView_p2r9g_b01_00_00063de8_tmp, frame.slot_78))->ptr_0)->ptr_5c)(GT_LOAD_P(LocalView_p2r9g_b01_00_00063de8_tmp, frame.slot_78));
                entry_ptr->u16_0 = computed;
                entry_ptr->u8_3 = 1;
                entry_ptr->s8_2 = (s8) frame.slot_84;
                scale_f = GenBitsF32((u32) GT_LOAD_FN(Vcall_00063de8_1, GT_LOAD_P(Vtable_00063de8_obj3, ((LocalView_p2r9g_b01_00_00063de8_obj3 *) GT_LOAD_P(LocalView_p2r9g_b01_00_00063de8_tmp, frame.slot_78))->ptr_0)->ptr_5c)(GT_LOAD_P(LocalView_p2r9g_b01_00_00063de8_tmp, frame.slot_78)));
                if ((gt_fpu_bits(scale_f) & 0x100) == 0)
                {
                  entry_ptr->u8_145 = 1;
                  entry_ptr->u8_144 = 0;
                }
                else
                {
                  entry_ptr->u8_144 = 1;
                  entry_ptr->u8_145 = 0;
                }
                entry_ptr->u8_143 = 1;
                object_ptr = (void *) ((__INTPTR_TYPE__) GT_LOAD_FN(Vcall_00063de8_1, GT_LOAD_P(Vtable_00063de8_obj1, ((LocalView_p2r9g_b01_00_00063de8_obj1 *) GT_LOAD_P(LocalView_p2r9g_b01_00_00063de8_tmp, frame.slot_58))->ptr_0)->ptr_40)(GT_LOAD_P(LocalView_p2r9g_b01_00_00063de8_tmp, frame.slot_58)));
                if ((object_ptr != 0) && ((object_ptr = (void *) ((__INTPTR_TYPE__) GT_LOAD_FN(Vcall_00063de8_1, GT_LOAD_P(Vtable_00063de8_obj1, ((LocalView_p2r9g_b01_00_00063de8_obj1 *) GT_LOAD_P(LocalView_p2r9g_b01_00_00063de8_tmp, frame.slot_58))->ptr_0)->ptr_44)(GT_LOAD_P(LocalView_p2r9g_b01_00_00063de8_tmp, frame.slot_58))), object_ptr == 0)))
                {
                  entry_ptr->u8_143 = 0;
                }
                object_ptr = (void *) FUN_7699_000d22fc((*((s32 *) (((LocalView_p2r9g_b01_00_00063de8_tmp *) ((void *) GT_LOAD_P(LocalView_p2r9g_b01_00_00063de8_tmp, frame.slot_5c) + 0x5ac))))) + 4);
                if (object_ptr == ((void *) ((__INTPTR_TYPE__) 2)))
                {
                  entry_ptr->u8_146 = 1;
                  object_ptr = GT_LOAD_P(void, *((GT_PTR32(void) *) ((__INTPTR_TYPE__) ((*((s32 *) (((LocalView_p2r9g_b01_00_00063de8_tmp *) ((void *) GT_LOAD_P(LocalView_p2r9g_b01_00_00063de8_tmp, frame.slot_5c) + 0x5ac))))) + 0x628))));
                  if (object_ptr != 0)
                  {
                    data_ptr = (void *) FUN_000cba54(object_ptr);
                    GT_STORE_P(entry_ptr->ptr_8c , (void *) data_ptr);
                    data_ptr = (void *) FUN_000caf68(object_ptr);
                    GT_STORE_P(entry_ptr->ptr_94 , (void *) data_ptr);
                    data_ptr = (void *) FUN_000caf70(object_ptr);
                    GT_STORE_P(entry_ptr->ptr_98 , (void *) data_ptr);
                    data_ptr = (void *) FUN_000caf78(object_ptr);
                    GT_STORE_P(entry_ptr->ptr_9c , (void *) data_ptr);
                    value_ptr = (void *) FUN_000caf48(object_ptr);
                    *((u8 *) entry_ptr + 0x108) = (u8) (__UINTPTR_TYPE__) value_ptr;
                    data_ptr = (void *) FUN_000caf60(object_ptr);
                    GT_STORE_P(entry_ptr->ptr_90 , (void *) data_ptr);
                    data_ptr = (void *) FUN_000cba8c(object_ptr);
                    GT_STORE_P(entry_ptr->ptr_a0 , (void *) data_ptr);
                    item_ptr = (void *) FUN_000cba94(object_ptr);
                    if (item_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
                    {
                      item_ptr = (void *) FUN_000cb6d0(object_ptr);
                      GT_STORE_P(entry_ptr->ptr_a4 , (void *) (((u8 *) item_ptr) + 1));
                    }
                    else
                    {
                      data_ptr = (void *) FUN_000cb6d0(object_ptr);
                      GT_STORE_P(entry_ptr->ptr_a4 , (void *) data_ptr);
                    }
                    data_ptr = (void *) FUN_000cba94(object_ptr);
                    GT_STORE_P(entry_ptr->ptr_a8 , (void *) data_ptr);
                    data_ptr = (void *) FUN_000caf80(object_ptr);
                    GT_STORE_P(entry_ptr->ptr_ac , (void *) data_ptr);
                    data_ptr = (void *) FUN_000cb00c(object_ptr);
                    GT_STORE_P(entry_ptr->ptr_b4 , (void *) data_ptr);
                    item_ptr = (void *) FUN_000cba94(object_ptr);
                    if (1 < ((u32) ((__UINTPTR_TYPE__) item_ptr)))
                    {
                      item_ptr = (void *) FUN_000cb6d0(object_ptr);
                      data_ptr = (void *) FUN_000cba54(object_ptr);
                      GT_STORE_P(*((GT_PTR32(void) *) gt_ptr_from_u32(gt_u32_from_ptr((u8 *) entry_ptr) + (u32) (((s32) ((__INTPTR_TYPE__) item_ptr)) * 4) + 0xb4)), (void *) data_ptr);
                      item_ptr = (void *) FUN_000cb6d0(object_ptr);
                      data_ptr = (void *) FUN_000caf80(object_ptr);
                      GT_STORE_P(*((GT_PTR32(void) *) gt_ptr_from_u32(gt_u32_from_ptr((u8 *) entry_ptr) + (u32) (((s32) ((__INTPTR_TYPE__) item_ptr)) * 4) + 0xdc)), (void *) data_ptr);
                    }
                    data_ptr = (void *) gt_ptr_from_u32(gt_fpu_bits(FUN_000cafe8(object_ptr)));
                    GT_STORE_P(entry_ptr->ptr_b0 , (void *) data_ptr);
                    goto label_5;
                  }
                  object_ptr = (void *) GT_LOAD_P(void, node_ptr->voidptr_0);
                }
                else
                {
                  entry_ptr->u8_146 = 0;
                  entry_ptr->u32_a0 = 0;
                  label_5:
                  object_ptr = (void *) GT_LOAD_P(void, node_ptr->voidptr_0);

                }
                data_ptr = (void *) ((__INTPTR_TYPE__) GT_LOAD_FN(Vcall_00063de8_1, GT_LOAD_P(Vtable_00063de8_ptr8, *(GT_PTR32(Vtable_00063de8_ptr8) *) node_ptr)->ptr_1c)(node_ptr));
                GT_STORE_P(entry_ptr->ptr_110 , (void *) data_ptr);
                object_ptr = (void *) ((__INTPTR_TYPE__) GT_LOAD_FN(Vcall_00063de8_1, GT_LOAD_P(Vtable_00063de8_ptr2, node_ptr->ptr_0)->ptr_20)(node_ptr));
                item_ptr = (void *) ((__INTPTR_TYPE__) GT_LOAD_FN(Vcall_00063de8_1, GT_LOAD_P(Vtable_00063de8_ptr2, node_ptr->ptr_0)->ptr_3c)(node_ptr));
                if (item_ptr != 0)
                {
                  object_ptr = (LocalView_p2r9g_b01_00_00063de8_tmp *) ((__INTPTR_TYPE__) (-((s32) ((__INTPTR_TYPE__) object_ptr))));
                }
                GT_STORE_P(entry_ptr->ptr_114 , (void *) object_ptr);
                object_ptr = (void *) ((__INTPTR_TYPE__) GT_LOAD_FN(Vcall_00063de8_1, GT_LOAD_P(Vtable_00063de8_ptr2, node_ptr->ptr_0)->ptr_2c)(node_ptr));
                item_ptr = (void *) ((__INTPTR_TYPE__) GT_LOAD_FN(Vcall_00063de8_1, GT_LOAD_P(Vtable_00063de8_ptr2, node_ptr->ptr_0)->ptr_40)(node_ptr));
                if (item_ptr != 0)
                {
                  object_ptr = (LocalView_p2r9g_b01_00_00063de8_tmp *) ((__INTPTR_TYPE__) (-((s32) ((__INTPTR_TYPE__) object_ptr))));
                }
                GT_STORE_P(entry_ptr->ptr_118 , (void *) object_ptr);
                link_ptr = (void *) FUN_000900ec(GT_LOAD_P(LocalView_p2r9g_b01_00_00063de8_ptr8, frame.slot_60));
                if (link_ptr->s32_0 == 8)
                {
                  data_ptr = (void *) ((__INTPTR_TYPE__) GT_LOAD_FN(Vcall_00063de8_1, GT_LOAD_P(Vtable_00063de8_obj1, ((LocalView_p2r9g_b01_00_00063de8_obj1 *) GT_LOAD_P(LocalView_p2r9g_b01_00_00063de8_tmp, frame.slot_58))->ptr_0)->ptr_64)(GT_LOAD_P(LocalView_p2r9g_b01_00_00063de8_tmp, frame.slot_58)));
                  GT_STORE_P(entry_ptr->ptr_11c , (void *) data_ptr);
                }
                else
                {
                  data_ptr = (void *) ((__INTPTR_TYPE__) GT_LOAD_FN(Vcall_00063de8_1, GT_LOAD_P(Vtable_00063de8_ptr2, node_ptr->ptr_0)->ptr_30)(node_ptr));
                  GT_STORE_P(entry_ptr->ptr_11c , (void *) data_ptr);
                }
                object_ptr = (void *) ((__INTPTR_TYPE__) GT_LOAD_FN(Vcall_00063de8_1, GT_LOAD_P(Vtable_00063de8_obj1, ((LocalView_p2r9g_b01_00_00063de8_obj1 *) GT_LOAD_P(LocalView_p2r9g_b01_00_00063de8_tmp, frame.slot_58))->ptr_0)->ptr_58)(GT_LOAD_P(LocalView_p2r9g_b01_00_00063de8_tmp, frame.slot_58)));
                if (object_ptr == 0)
                {
                  data_ptr = (void *) ((__INTPTR_TYPE__) GT_LOAD_FN(Vcall_00063de8_1, GT_LOAD_P(Vtable_00063de8_obj1, ((LocalView_p2r9g_b01_00_00063de8_obj1 *) GT_LOAD_P(LocalView_p2r9g_b01_00_00063de8_tmp, frame.slot_58))->ptr_0)->ptr_60)(GT_LOAD_P(LocalView_p2r9g_b01_00_00063de8_tmp, frame.slot_58)));
                  GT_STORE_P(entry_ptr->ptr_120 , (void *) data_ptr);
                }
                else
                {
                  data_ptr = (void *) ((__INTPTR_TYPE__) GT_LOAD_FN(Vcall_00063de8_1, GT_LOAD_P(Vtable_00063de8_obj1, ((LocalView_p2r9g_b01_00_00063de8_obj1 *) GT_LOAD_P(LocalView_p2r9g_b01_00_00063de8_tmp, frame.slot_58))->ptr_0)->ptr_5c)(GT_LOAD_P(LocalView_p2r9g_b01_00_00063de8_tmp, frame.slot_58)));
                  GT_STORE_P(entry_ptr->ptr_120 , (void *) data_ptr);
                }
                link_ptr = (void *) FUN_91c7_0009010c(GT_LOAD_P(LocalView_p2r9g_b01_00_00063de8_ptr8, frame.slot_60));
                object_ptr = (void *) GT_LOAD_P(void, link_ptr->voidptr_0);
                if (((object_ptr == ((void *) ((__INTPTR_TYPE__) 1))) || (object_ptr == ((void *) ((__INTPTR_TYPE__) 2)))) || (object_ptr == ((void *) ((__INTPTR_TYPE__) 4))))
                {
                  item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b01_00_00063de8_tmp2, link_ptr->ptr_c);
                  position_ptr = (void *) GT_LOAD_P(void, link_ptr->voidptr_4);
                  slot_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b01_00_00063de8_tmp5, link_ptr->ptr_8);
                  entry_ptr->s8_124 = (s8) ((__INTPTR_TYPE__) object_ptr);
                  GT_STORE_P(entry_ptr->ptr_128 , (void *) position_ptr);
                  GT_STORE_P(entry_ptr->ptr_12c , (void *) slot_ptr);
                  GT_STORE_P(entry_ptr->ptr_130 , (void *) item_ptr);
                  object_ptr = (void *) GT_LOAD_P(void, node_ptr->voidptr_0);
                }
                else
                {
                  object_ptr = (void *) GT_LOAD_P(void, node_ptr->voidptr_0);
                }
                object_ptr = (void *) ((__INTPTR_TYPE__) GT_LOAD_FN(Vcall_00063de8_1, GT_LOAD_P(Vtable_00063de8_ptr8, *(GT_PTR32(Vtable_00063de8_ptr8) *) node_ptr)->ptr_18)(node_ptr));
                GT_STORE_P(entry_ptr->ptr_10c , (void *) (((u8 *) object_ptr) + 1));
              }
            }
          }
          frame.slot_74 = frame.slot_74 + 1;
        }

        goto label_6;
      }
      goto label_1;
    }
    object_ptr = 0;
  }
  while (1)
  {
    item_ptr = (void *) FUN_0008f674(work_ptr);
    if (((s32) (__INTPTR_TYPE__) ((void *) item_ptr)) <= ((s32) (__INTPTR_TYPE__) ((void *) object_ptr)))
      break;
    item_ptr = (void *) FUN_f7b7_0008f7a8(work_ptr, object_ptr);
    item_ptr->u8_3 = 0;
    item_ptr->u8_143 = 0;
    object_ptr = (void *) (((u8 *) object_ptr) + 1);
  }

  label_6:
  FUN_0008f87c(work_ptr, gt_u32_from_ptr(object_ptr), 0, 0);

  return;
}
