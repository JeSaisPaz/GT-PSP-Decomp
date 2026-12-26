/* GT PSP EBOOT 0x00368518 - leaf helper */
#include "p2r9s_b13_01.h"
u32 fn_str_hbinaryreader_00368518(u32 *object, u32 *object2, s32 value3, s32 value4, s32 value5, void *value6)
{
  Frame_00368518 frame GT_FRAME_INIT; /* EBOOT leaves this stack frame unwritten; 0 matches the allowed deterministic choice. */
  u32 *aux_ptr;
  u8 word;
  LocalView_p2r9s_b13_01_00368518_ptr6 *object_ptr;
  u32 result;
  void *temp_ptr;
  u32 call_result;
  u32 out_value;
  LocalView_p2r9s_b13_01_00368518_ptr3 *item_ptr;
  u32 *cursor;
  s32 offset;
  LocalView_p2r9s_b13_01_00368518_ptr3 *node_ptr;
  void *call_ptr;
  s32 delta;
  s32 distance;
  LocalView_p2r9s_b13_01_00368518_ptr6 *record_ptr;
  LocalView_p2r9s_b13_01_00368518_ptr7 *owner_ptr;
  u32 status_value;
  u64 op_result;
  u64 computed;
  u64 response;
  u8 *gen_arrs32_00492610_bytes = (u8 *) gen_arrs32_00492610;
  frame.slot_60 = (value3 + (-3)) >> 0x1f;
  frame.slot_60 = ((((value3 + (-3)) / 6) + frame.slot_60) >> 2) - frame.slot_60;
  frame.slot_5c = value4 + (-1);
  frame.slot_4c = value5;
  GT_STORE_P(frame.slot_54 , (void *) object);
  GT_STORE_P(frame.slot_50 , (void *) object2);
  GT_STORE_P(frame.slot_48 , (void *) value6);
  frame.slot_64 = *((s32 *) (gen_arrs32_00492610_bytes + (value5 * 4)));
  if (frame.slot_60 < 0)
  {
    delta = 0;
    frame.slot_60 = 0;
  }
  else
  {
    delta = frame.slot_60 * (-0x18);
  }
  distance = (*((s32 *) (gen_arrs32_00492610_bytes + (value5 * 4)))) + frame.slot_5c;
  frame.slot_6c = value3 + delta;
  offset = frame.slot_60 - frame.slot_5c;
  frame.slot_80 = (value3 + delta) + (-0x18);
  if ((-1) < distance)
  {
    delta = 0;
    item_ptr = value6 + (offset * 4);
    owner_ptr = (void *) frame.slot_260;
    do
    {
      delta = delta + 1;
      op_result = 0;
      if ((-1) < offset)
      {
        op_result = FUN_0036dce0(item_ptr->u32_0);
      }
      offset = offset + 1;
      item_ptr = (void *) (&item_ptr->u32_4);
      owner_ptr->u64_0 = op_result;
      owner_ptr = ((void *) owner_ptr) + 8;
    }
    while (delta <= distance);
  }
  delta = 0;
  owner_ptr = (void *) frame.slot_128;
  if ((-1) < frame.slot_64)
  {
    do
    {
      owner_ptr = ((void *) owner_ptr) + 8;
      op_result = 0;
      if ((-1) < frame.slot_5c)
      {
        record_ptr = (LocalView_p2r9s_b13_01_00368518_ptr6 *) (void *) (frame.slot_260 + delta + frame.slot_5c);
        offset = 0;
        item_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b13_01_00368518_ptr3, frame.slot_54);
        op_result = 0;
        do
        {
          result = item_ptr->u32_0;
          cursor = &item_ptr->u32_4;
          offset = offset + 1;
          item_ptr = ((void *) item_ptr) + 8;
          computed = FUN_0036d394(result, *cursor, record_ptr->u32_0, record_ptr->u32_4);
          op_result = FUN_0036d328((s32) op_result, (s32) (((u64) op_result) >> 0x20), (s32) computed, (s32) (((u64) computed) >> 0x20));
          record_ptr = ((void *) record_ptr) + (-8);
        }
        while (offset <= frame.slot_5c);
      }
      delta = delta + 1;
      word = delta <= frame.slot_64;
      owner_ptr->u64_0 = op_result;
    }
    while (word);
  }
  frame.slot_58 = frame.slot_64;
  do
  {
    op_result = frame.slot_128[frame.slot_58 + 1];
    if (0 < frame.slot_58)
    {
      owner_ptr = (LocalView_p2r9s_b13_01_00368518_ptr7 *) (void *) (frame.slot_128 + frame.slot_58);
      delta = 0;
      object_ptr = (LocalView_p2r9s_b13_01_00368518_ptr6 *) (((u8 *) frame.slot_2b8) + 8);
      do
      {
        call_result = (u32) (((u64) op_result) >> 0x20);
        computed = FUN_0036d394((s32) op_result, call_result, gen_data_004b2868, gen_data_004b286c);
        result = FUN_0036ddc8((s32) computed, (s32) (((u64) computed) >> 0x20));
        computed = FUN_0036dce0(result);
        status_value = (u32) (((u64) computed) >> 0x20);
        response = FUN_0036d394((s32) computed, status_value, gen_data_004b2870, gen_data_004b2874);
        op_result = FUN_0036d328((s32) op_result, call_result, (s32) response, (s32) (((u64) response) >> 0x20));
        result = FUN_0036ddc8((s32) op_result, (s32) (((u64) op_result) >> 0x20));
        call_result = owner_ptr->u32_0;
        out_value = owner_ptr->u32_4;
        object_ptr->u32_0 = result;
        op_result = FUN_0036d328((s32) computed, status_value, call_result, out_value);
        delta = delta + 1;
        object_ptr = (LocalView_p2r9s_b13_01_00368518_ptr6 *) (((u8 *) object_ptr) + 4);
        owner_ptr = (LocalView_p2r9s_b13_01_00368518_ptr7 *) (((u8 *) owner_ptr) + (-8));
      }
      while (delta != frame.slot_58);
    }
    op_result = FUN_0036a74c((s32) op_result, (s32) (((u64) op_result) >> 0x20), frame.slot_80);
    result = (u32) (((u64) op_result) >> 0x20);
    computed = FUN_0036d394((s32) op_result, result, gen_data_004b2878, gen_data_004b287c);
    computed = FUN_0036a290((s32) computed, (s32) (((u64) computed) >> 0x20));
    computed = FUN_0036d394((s32) computed, (s32) (((u64) computed) >> 0x20), gen_data_004b2880, gen_data_004b2884);
    op_result = FUN_0036d328((s32) op_result, result, (s32) computed, (s32) (((u64) computed) >> 0x20));
    result = (u32) (((u64) op_result) >> 0x20);
    frame.slot_68 = FUN_0036ddc8((s32) op_result, result);
    computed = FUN_0036dce0(frame.slot_68);
    op_result = FUN_0036d2b0((s32) op_result, result, (s32) computed, (s32) (((u64) computed) >> 0x20));
    result = (u32) (((u64) op_result) >> 0x20);
    if (frame.slot_80 < 1)
    {
      if (frame.slot_80 == 0)
      {
        frame.slot_70 = ((s32) frame.slot_2b8[frame.slot_58 + 1]) >> 0x17;
        goto label_1;
      }
      frame.slot_70 = 0;
      delta = FUN_0036db30((s32) op_result, result, gen_data_004b2888, gen_data_004b288c);
      if ((-1) < delta)
      {
        frame.slot_70 = 2;
        goto label_2;
      }
      label_3:
      offset = FUN_0036d980((s32) op_result, (s32) (((u64) op_result) >> 0x20), 0, 0);

      delta = frame.slot_58;
    }
    else
    {
      temp_ptr = (void *) ((__INTPTR_TYPE__) frame.slot_2b8[frame.slot_58 + 1]);
      delta = ((s32) ((__INTPTR_TYPE__) temp_ptr)) >> ((0x18U - frame.slot_80) & 0x1f);
      temp_ptr = ((u8 *) temp_ptr) - (delta << ((0x18U - frame.slot_80) & 0x1f));
      frame.slot_68 = frame.slot_68 + delta;
      frame.slot_70 = ((s32) ((__INTPTR_TYPE__) temp_ptr)) >> ((0x17U - frame.slot_80) & 0x1f);
      frame.slot_2b8[frame.slot_58 + 1] = (u32) ((__UINTPTR_TYPE__) temp_ptr);
      label_1:
      if (frame.slot_70 < 1)
        goto label_3;

      label_2:
      call_result = gen_data_004b2894;

      status_value = gen_data_004b2890;
      word = 0;
      frame.slot_68 = frame.slot_68 + 1;
      if (0 < frame.slot_58)
      {
        delta = 0;
        object_ptr = (LocalView_p2r9s_b13_01_00368518_ptr6 *) (((u8 *) frame.slot_2b8) + 8);
        do
        {
          while (1)
          {
            offset = frame.slot_58;
            distance = object_ptr->u32_0;
            if (word)
              break;
            if (distance != 0)
            {
              word = 1;
              object_ptr->u32_0 = 0x1000000 - distance;
            }
            delta = delta + 1;
            object_ptr = (LocalView_p2r9s_b13_01_00368518_ptr6 *) (((u8 *) object_ptr) + 4);
            if (delta == frame.slot_58)
              goto label_4;
          }

          delta = delta + 1;
          object_ptr->u32_0 = 0xffffff - distance;
          object_ptr = (LocalView_p2r9s_b13_01_00368518_ptr6 *) (((u8 *) object_ptr) + 4);
        }
        while (delta != offset);
      }
      label_4:
      if (0 < frame.slot_80)
      {
        if (frame.slot_80 == 1)
        {
          frame.slot_2b8[frame.slot_58 + 1] = frame.slot_2b8[frame.slot_58 + 1] & 0x7fffff;
        }
        else
          if (frame.slot_80 == 2)
        {
          frame.slot_2b8[frame.slot_58 + 1] = frame.slot_2b8[frame.slot_58 + 1] & 0x3fffff;
        }
      }

      if (frame.slot_70 != 2)
        goto label_3;
      op_result = FUN_0036d2b0(gen_data_004b2890, gen_data_004b2894, (s32) op_result, result);
      if (!word)
        goto label_3;
      computed = FUN_0036a74c(status_value, call_result, frame.slot_80);
      op_result = FUN_0036d2b0((s32) op_result, (s32) (((u64) op_result) >> 0x20), (s32) computed, (s32) (((u64) computed) >> 0x20));
      offset = FUN_0036d980((s32) op_result, (s32) (((u64) op_result) >> 0x20), 0, 0);
      delta = frame.slot_58;
    }
    if (offset != 0)
    {
      frame.slot_58 = delta;
      op_result = FUN_976e_0036a74c((s32) op_result, (s32) (((u64) op_result) >> 0x20), -frame.slot_80);
      status_value = (u32) (((u64) op_result) >> 0x20);
      result = (u32) op_result;
      offset = FUN_0036db30(result, status_value, gen_data_004b2898, gen_data_004b289c);
      delta = frame.slot_58;
      if (offset < 0)
      {
        temp_ptr = (void *) FUN_edc6_0036ddc8(result, status_value);
        offset = frame.slot_80;
        frame.slot_2b8[delta + 2] = (u32) ((__UINTPTR_TYPE__) temp_ptr);
        frame.slot_6c = offset;
      }
      else
      {
        op_result = FUN_0036d394(result, status_value, gen_data_004b2868, gen_data_004b286c);
        call_result = FUN_0036ddc8((s32) op_result, (s32) (((u64) op_result) >> 0x20));
        op_result = FUN_0036dce0(call_result);
        delta = frame.slot_58;
        call_result = (u32) (((u64) op_result) >> 0x20);
        computed = FUN_0036d394((s32) op_result, call_result, gen_data_004b2870, gen_data_004b2874);
        computed = FUN_0036d328(result, status_value, (s32) computed, (s32) (((u64) computed) >> 0x20));
        frame.slot_58 = frame.slot_58 + 1;
        temp_ptr = (void *) FUN_edc6_0036ddc8((s32) computed, (s32) (((u64) computed) >> 0x20));
        offset = frame.slot_58;
        frame.slot_2b8[delta + 2] = (u32) ((__UINTPTR_TYPE__) temp_ptr);
        temp_ptr = (void *) FUN_edc6_0036ddc8((s32) op_result, call_result);
        frame.slot_2b8[offset + 2] = (u32) ((__UINTPTR_TYPE__) temp_ptr);
      }
      goto label_5;
    }
    frame.slot_58 = delta + (-1);
    if (frame.slot_64 <= frame.slot_58)
    {
      object_ptr = (void *) ((frame.slot_2b8 + delta) + 1);
      temp_ptr = 0;
      offset = frame.slot_58;
      do
      {
        offset = offset + (-1);
        temp_ptr = (void *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) temp_ptr)) | object_ptr->u32_0));
        object_ptr = (LocalView_p2r9s_b13_01_00368518_ptr6 *) (((u8 *) object_ptr) - 4);
      }
      while (frame.slot_64 <= offset);
      if (temp_ptr != 0)
      {
        frame.slot_6c = frame.slot_6c + (-0x30);
        if (frame.slot_2b8[delta + 1] == 0)
        {
          object_ptr = (void *) (frame.slot_2b8 + delta);
          do
          {
            temp_ptr = (void *) GT_LOAD_P(void, object_ptr->voidptr_0);
            frame.slot_58 = frame.slot_58 + (-1);
            object_ptr = (LocalView_p2r9s_b13_01_00368518_ptr6 *) (((u8 *) object_ptr) - 4);
            frame.slot_6c = frame.slot_6c + (-0x18);
          }
          while (temp_ptr == 0);
        }
        label_5:
        op_result = FUN_0036a74c(gen_data_004b2890, gen_data_004b2894, frame.slot_6c);

        if ((-1) < frame.slot_58)
        {
          object_ptr = (void *) ((frame.slot_2b8 + frame.slot_58) + 2);
          owner_ptr = (void *) ((frame.slot_128 + frame.slot_58) + 1);
          offset = 0;
          delta = frame.slot_58 + 1;
          do
          {
            result = (u32) (((u64) op_result) >> 0x20);
            temp_ptr = (void *) GT_LOAD_P(void, object_ptr->voidptr_0);
            offset = offset + 1;
            object_ptr = (LocalView_p2r9s_b13_01_00368518_ptr6 *) (((u8 *) object_ptr) - 4);
            computed = FUN_e304_0036dce0(temp_ptr);
            computed = FUN_0036d394((s32) op_result, result, (s32) computed, (s32) (((u64) computed) >> 0x20));
            owner_ptr->u64_0 = computed;
            op_result = FUN_0036d394((s32) op_result, result, gen_data_004b2868, gen_data_004b286c);
            owner_ptr = owner_ptr + (-1);
          }
          while (offset != delta);
          delta = 0;
          label_6:
          do
          {
            op_result = 0;
            if (((-1) < frame.slot_64) && ((op_result = 0, (-1) < delta)))
            {
              owner_ptr = (void *) ((frame.slot_128 + (frame.slot_58 - delta)) + 1);
              item_ptr = (void *) gen_arru32_004925d0;
              distance = 0;
              result = gen_data_004925d0;
              op_result = 0;
              while (1)
              {
                cursor = (void *) (((u8 *) item_ptr) + 4);
                distance = distance + 1;
                item_ptr = (LocalView_p2r9s_b13_01_00368518_ptr3 *) (((u8 *) item_ptr) + 8);
                computed = FUN_0036d394(result, *cursor, owner_ptr->u32_0, owner_ptr->u32_4);
                op_result = FUN_0036d328((s32) op_result, (s32) (((u64) op_result) >> 0x20), (s32) computed, (s32) (((u64) computed) >> 0x20));
                owner_ptr = owner_ptr + 1;
                if (frame.slot_64 < distance)
                  break;
                if (delta < distance)
                {
                  distance = delta + 1;
                  GT_STORE_P(frame.slot_1c0[delta * 2] , (LocalView_p2r9s_b13_01_00368518_ptr6 *) ((__INTPTR_TYPE__) ((u32) op_result)));
                  GT_STORE_P(frame.slot_1c0[(delta * 2) + 1] , (LocalView_p2r9s_b13_01_00368518_ptr6 *) ((__INTPTR_TYPE__) ((u32) (((u64) op_result) >> 0x20))));
                  delta = distance;
                  if (distance != offset)
                    goto label_6;
                  goto label_7;
                }
                result = item_ptr->u32_0;
              }

            }
            distance = delta + 1;
            GT_STORE_P(frame.slot_1c0[delta * 2] , (LocalView_p2r9s_b13_01_00368518_ptr6 *) ((__INTPTR_TYPE__) ((u32) op_result)));
            GT_STORE_P(frame.slot_1c0[(delta * 2) + 1] , (LocalView_p2r9s_b13_01_00368518_ptr6 *) ((__INTPTR_TYPE__) ((u32) (((u64) op_result) >> 0x20))));
            delta = distance;
          }
          while (distance != offset);

        }
        label_7:
        if (frame.slot_4c < 3)
        {
          if (frame.slot_4c < 1)
          {
            if (frame.slot_4c == 0)
            {
              op_result = 0;
              if ((-1) < frame.slot_58)
              {
                object_ptr = (void *) (frame.slot_1c0 + (frame.slot_58 * 2));
                offset = frame.slot_58 + 1;
                delta = 0;
                op_result = 0;
                do
                {
                  op_result = FUN_0036d328((s32) op_result, (s32) (((u64) op_result) >> 0x20), object_ptr->u32_0, object_ptr->u32_4);
                  delta = delta + 1;
                  object_ptr = (LocalView_p2r9s_b13_01_00368518_ptr6 *) (((u8 *) object_ptr) - 8);
                }
                while (offset != delta);
              }
              temp_ptr = (void *) ((__INTPTR_TYPE__) ((u32) (((u64) op_result) >> 0x20)));
              if (frame.slot_70 != 0)
              {
                temp_ptr = (void *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) temp_ptr)) ^ 0x80000000));
              }
              GT_LOAD_P(LocalView_p2r9s_b13_01_NestedView_00368518_1, frame.slot_50)->u32_0 = (u32) op_result;
              ((u32 *) GT_LOAD_P(LocalView_p2r9s_b13_01_NestedView_00368518_1, frame.slot_50))[1] = (u32) ((__INTPTR_TYPE__) temp_ptr);
            }
          }
          else
          {
            op_result = 0;
            if ((-1) < frame.slot_58)
            {
              object_ptr = (void *) (frame.slot_1c0 + (frame.slot_58 * 2));
              delta = 0;
              offset = frame.slot_58 + 1;
              op_result = 0;
              do
              {
                op_result = FUN_0036d328((s32) op_result, (s32) (((u64) op_result) >> 0x20), object_ptr->u32_0, object_ptr->u32_4);
                delta = delta + 1;
                object_ptr = (LocalView_p2r9s_b13_01_00368518_ptr6 *) (((u8 *) object_ptr) - 8);
              }
              while (offset != delta);
            }
            call_ptr = (void *) ((__INTPTR_TYPE__) ((u32) (((u64) op_result) >> 0x20)));
            temp_ptr = call_ptr;
            if (frame.slot_70 != 0)
            {
              temp_ptr = (void *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) call_ptr)) ^ 0x80000000));
            }
            GT_LOAD_P(LocalView_p2r9s_b13_01_NestedView_00368518_1, frame.slot_50)->u32_0 = (u32) op_result;
            ((u32 *) GT_LOAD_P(LocalView_p2r9s_b13_01_NestedView_00368518_1, frame.slot_50))[1] = (u32) ((__INTPTR_TYPE__) temp_ptr);
            op_result = FUN_7fad_0036d2b0(GT_LOAD_P(LocalView_p2r9s_b13_01_00368518_ptr6, frame.slot_1c0[0]), GT_LOAD_P(LocalView_p2r9s_b13_01_00368518_ptr6, frame.slot_1c0[1]), (u32) op_result, call_ptr);
            if (0 < frame.slot_58)
            {
              delta = 1;
              object_ptr = (void *) frame.slot_1c0;
              do
              {
                object_ptr = (LocalView_p2r9s_b13_01_00368518_ptr6 *) (((u8 *) object_ptr) + 8);
                op_result = FUN_0036d328((s32) op_result, (s32) (((u64) op_result) >> 0x20), object_ptr->u32_0, object_ptr->u32_4);
                delta = delta + 1;
              }
              while (delta <= frame.slot_58);
            }
            temp_ptr = (void *) ((__INTPTR_TYPE__) ((u32) (((u64) op_result) >> 0x20)));
            if (frame.slot_70 != 0)
            {
              temp_ptr = (void *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) temp_ptr)) ^ 0x80000000));
            }
            ((u32 *) GT_LOAD_P(LocalView_p2r9s_b13_01_NestedView_00368518_1, frame.slot_50))[2] = (u32) op_result;
            ((u32 *) GT_LOAD_P(LocalView_p2r9s_b13_01_NestedView_00368518_1, frame.slot_50))[3] = (u32) ((__INTPTR_TYPE__) temp_ptr);
          }
        }
        else
          if (frame.slot_4c == 3)
        {
          if (0 < frame.slot_58)
          {
            frame.slot_40 = (frame.slot_58 + (-1)) * 8;
            object_ptr = (void *) (frame.slot_1c0 + ((frame.slot_58 + (-1)) * 2));
            delta = frame.slot_58 * 8;
            frame.slot_78 = 0;
            do
            {
              temp_ptr = (void *) GT_LOAD_P(void, object_ptr->voidptr_0);
              call_ptr = (void *) GT_LOAD_P(void, object_ptr->voidptr_4);
              owner_ptr = (LocalView_p2r9s_b13_01_00368518_ptr7 *) (((u8 *) object_ptr) + (delta - frame.slot_40));
              result = owner_ptr->u32_0;
              status_value = owner_ptr->u32_4;
              frame.slot_78 = frame.slot_78 + 1;
              op_result = FUN_d08d_0036d328(temp_ptr, call_ptr, result, status_value);
              computed = FUN_d08d_0036d2b0(temp_ptr, call_ptr, (s32) op_result, (s32) (((u64) op_result) >> 0x20));
              computed = FUN_0036d328(result, status_value, (s32) computed, (s32) (((u64) computed) >> 0x20));
              owner_ptr->u64_0 = computed;
              distance = frame.slot_58;
              offset = frame.slot_78;
              object_ptr->u64_0 = op_result;
              object_ptr = (LocalView_p2r9s_b13_01_00368518_ptr6 *) (((u8 *) object_ptr) - 8);
            }
            while (offset != distance);
          }
          op_result = 0;
          if (1 < frame.slot_58)
          {
            object_ptr = (void *) (frame.slot_1c0 + ((frame.slot_58 + (-1)) * 2));
            frame.slot_3c = frame.slot_58 + (-1);
            delta = 0;
            GT_STORE_P(frame.slot_74 , (void *) (frame.slot_1c0 + (frame.slot_58 * 2)));
            GT_STORE_P(frame.slot_44 , (LocalView_p2r9s_b13_01_00368518_ptr3 *) ((__INTPTR_TYPE__) (((u8 *) (frame.slot_1c0 + (frame.slot_58 * 2))) - ((u8 *) object_ptr))));
            do
            {
              temp_ptr = (void *) GT_LOAD_P(void, object_ptr->voidptr_0);
              call_ptr = (void *) GT_LOAD_P(void, object_ptr->voidptr_4);
              item_ptr = (LocalView_p2r9s_b13_01_00368518_ptr3 *) (void *) (((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((u8 *) GT_LOAD_P(LocalView_p2r9s_b13_01_00368518_ptr3, frame.slot_44)) + (u32) (__UINTPTR_TYPE__) object_ptr)));
              result = item_ptr->u32_0;
              status_value = item_ptr->u32_4;
              op_result = FUN_d08d_0036d328(temp_ptr, call_ptr, result, status_value);
              computed = FUN_d08d_0036d2b0(temp_ptr, call_ptr, (s32) op_result, (s32) (((u64) op_result) >> 0x20));
              computed = FUN_0036d328(result, status_value, (s32) computed, (s32) (((u64) computed) >> 0x20));
              item_ptr->u32_4 = (s32) (((u64) computed) >> 0x20);
              offset = frame.slot_3c;
              delta = delta + 1;
              item_ptr->u32_0 = (s32) computed;
              object_ptr->u64_0 = op_result;
              object_ptr = (LocalView_p2r9s_b13_01_00368518_ptr6 *) (((u8 *) object_ptr) - 8);
            }
            while (offset != delta);
            op_result = 0;
            delta = 0;
              object_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b13_01_00368518_ptr6, frame.slot_74);
              do
              {
                op_result = FUN_0036d328((s32) op_result, (s32) (((u64) op_result) >> 0x20), object_ptr->u32_0, object_ptr->u32_4);
                delta = delta + 1;
                object_ptr = (LocalView_p2r9s_b13_01_00368518_ptr6 *) (((u8 *) object_ptr) - 8);
              }
              while (frame.slot_3c != delta);
          }
          if (frame.slot_70 == 0)
          {
            ((u32 *) GT_LOAD_P(LocalView_p2r9s_b13_01_NestedView_00368518_1, frame.slot_50))[4] = (u32) op_result;
            ((u32 *) GT_LOAD_P(LocalView_p2r9s_b13_01_NestedView_00368518_1, frame.slot_50))[5] = (u32) (((u64) op_result) >> 0x20);
            GT_STORE_P(GT_LOAD_P(LocalView_p2r9s_b13_01_NestedView_00368518_1, frame.slot_50)->ptr_0 , (void *) GT_LOAD_P(LocalView_p2r9s_b13_01_00368518_ptr6, frame.slot_1c0[0]));
            ((u32 *) GT_LOAD_P(LocalView_p2r9s_b13_01_NestedView_00368518_1, frame.slot_50))[1] = (u32) ((__UINTPTR_TYPE__) GT_LOAD_P(LocalView_p2r9s_b13_01_00368518_ptr6, frame.slot_1c0[1]));
            ((u32 *) GT_LOAD_P(LocalView_p2r9s_b13_01_NestedView_00368518_1, frame.slot_50))[2] = (u32) ((__UINTPTR_TYPE__) GT_LOAD_P(LocalView_p2r9s_b13_01_00368518_ptr6, frame.slot_1c0[2]));
            ((u32 *) GT_LOAD_P(LocalView_p2r9s_b13_01_NestedView_00368518_1, frame.slot_50))[3] = (u32) ((__UINTPTR_TYPE__) GT_LOAD_P(LocalView_p2r9s_b13_01_00368518_ptr6, frame.slot_1c0[3]));
          }
          else
          {
            ((u32 *) GT_LOAD_P(LocalView_p2r9s_b13_01_NestedView_00368518_1, frame.slot_50))[4] = (u32) op_result;
            ((u32 *) GT_LOAD_P(LocalView_p2r9s_b13_01_NestedView_00368518_1, frame.slot_50))[5] = ((u32) (((u64) op_result) >> 0x20)) ^ 0x80000000U;
            GT_STORE_P(GT_LOAD_P(LocalView_p2r9s_b13_01_NestedView_00368518_1, frame.slot_50)->ptr_0 , (void *) GT_LOAD_P(LocalView_p2r9s_b13_01_00368518_ptr6, frame.slot_1c0[0]));
            ((u32 *) GT_LOAD_P(LocalView_p2r9s_b13_01_NestedView_00368518_1, frame.slot_50))[1] = ((u32) ((__UINTPTR_TYPE__) GT_LOAD_P(LocalView_p2r9s_b13_01_00368518_ptr6, frame.slot_1c0[1]))) ^ 0x80000000U;
            ((u32 *) GT_LOAD_P(LocalView_p2r9s_b13_01_NestedView_00368518_1, frame.slot_50))[2] = (u32) ((__UINTPTR_TYPE__) GT_LOAD_P(LocalView_p2r9s_b13_01_00368518_ptr6, frame.slot_1c0[2]));
            ((u32 *) GT_LOAD_P(LocalView_p2r9s_b13_01_NestedView_00368518_1, frame.slot_50))[3] = ((u32) ((__UINTPTR_TYPE__) GT_LOAD_P(LocalView_p2r9s_b13_01_00368518_ptr6, frame.slot_1c0[3]))) ^ 0x80000000U;
          }
        }

        return frame.slot_68 & 7;
      }
    }
    offset = 1;
    if (frame.slot_2b8[frame.slot_64 + 1] == 0)
    {
      object_ptr = (void *) (frame.slot_2b8 + frame.slot_64);
      do
      {
        temp_ptr = (void *) GT_LOAD_P(void, object_ptr->voidptr_0);
        offset = offset + 1;
        object_ptr = (LocalView_p2r9s_b13_01_00368518_ptr6 *) (((u8 *) object_ptr) - 4);
      }
      while (temp_ptr == 0);
    }
    distance = delta + 1;
    frame.slot_58 = delta + offset;
    if (distance <= (delta + offset))
    {
      frame.slot_7c = frame.slot_5c + distance;
      record_ptr = (void *) ((frame.slot_128 + delta) + 2);
      item_ptr = (LocalView_p2r9s_b13_01_00368518_ptr3 *) (void *) (((u8 *) GT_LOAD_P(LocalView_p2r9s_b13_01_00368518_ptr3, frame.slot_48)) + ((frame.slot_60 + distance) * 4));
      owner_ptr = (void *) (frame.slot_260 + frame.slot_7c);
      do
      {
        op_result = 0;
        computed = FUN_0036dce0(item_ptr->u32_0);
        owner_ptr->s32_0 = (s32) computed;
        word = (-1) < frame.slot_5c;
        owner_ptr->s32_4 = (s32) (((u64) computed) >> 0x20);
        if (word)
        {
          node_ptr = (void *) (frame.slot_260 + frame.slot_7c);
          delta = 0;
          cursor = (void *) GT_LOAD_P(LocalView_p2r9s_b13_01_00368518_ptr3, frame.slot_54);
          op_result = 0;
          do
          {
            result = *cursor;
            aux_ptr = cursor + 1;
            delta = delta + 1;
            cursor = cursor + 2;
            computed = FUN_0036d394(result, *aux_ptr, node_ptr->u32_0, node_ptr->u32_4);
            op_result = FUN_0036d328((s32) op_result, (s32) (((u64) op_result) >> 0x20), (s32) computed, (s32) (((u64) computed) >> 0x20));
            node_ptr = node_ptr + (-1);
          }
          while (delta <= frame.slot_5c);
        }
        distance = distance + 1;
        word = distance <= frame.slot_58;
        item_ptr = (LocalView_p2r9s_b13_01_00368518_ptr3 *) (((u8 *) item_ptr) + 4);
        owner_ptr = (LocalView_p2r9s_b13_01_00368518_ptr7 *) (((u8 *) owner_ptr) + 8);
        record_ptr->u64_0 = op_result;
        record_ptr = record_ptr + 1;
        frame.slot_7c = frame.slot_7c + 1;
      }
      while (word);
    }
  }
  while (1);
}
