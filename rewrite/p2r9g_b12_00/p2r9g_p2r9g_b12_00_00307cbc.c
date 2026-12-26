/* GT PSP EBOOT 0x00307cbc - leaf helper */
#include "p2r9g_b12_00.h"
u32 p2r9g_p2r9g_b12_00_00307cbc(Arg0Object_d2c23b *value, u32 value2, u32 value3, u32 value4, u32 value5)
{
  Frame_00307cbc frame;
  u8 word;
  u32 *aux_ptr;
  GT_PTR32(u8) *temp_ptr;
  s32 offset;
  u32 result;
  s32 delta;
  s32 state;
  u32 distance;
  u8 *call_ptr;
  LocalView_p2r9g_b12_00_00307cbc_ptr4 *object_ptr;
  u8 *data_ptr;
  u8 *work_ptr;
  u32 stride;
  u32 data_word;
  LocalView_p2r9g_b12_00_00307cbc_ptr7 *item_ptr;
  LocalView_p2r9g_b12_00_00307cbc_ptr8 *node_ptr;
  LocalView_p2r9g_b12_00_00307cbc_ptr9 *record_ptr;
  LocalView_p2r9g_b12_00_00307cbc_ptr10 *owner_ptr;
  u32 field_value;
  s32 amount;
  u32 *state_ptr;
  LocalView_p2r9g_b12_00_00307cbc_ptr12 *target_ptr;
  s32 adjustment;
  frame.slot_40 = value3;
  frame.slot_3c = value4;
  FUN_00308c04(frame.slot_340);
  offset = FUN_00307b3c(value, value2, frame.slot_340);
  field_value = 0;
  if (offset == 0)
    goto label_1;
  distance = GT_LOAD_P(LocalView_p2r9g_b12_00_NestedView_00307cbc_1, value->ptr_4)->u32_c;
  data_word = GT_LOAD_P(LocalView_p2r9g_b12_00_NestedView_00307cbc_1, value->ptr_4)->u32_18;
  frame.slot_44 = (((distance << 0x18) | (((distance >> 8) & 0xff) << 0x10)) | (((distance >> 0x10) & 0xff) << 8)) | (distance >> 0x18);
  frame.slot_48 = (((data_word << 0x18) | (((data_word >> 8) & 0xff) << 0x10)) | (((data_word >> 0x10) & 0xff) << 8)) | (data_word >> 0x18);
  result = FUN_02d4_003274d8(0x10, value5);
  field_value = 1;
  if (0 < ((s32) frame.slot_44))
  {
    frame.slot_4c = 1;
    frame.slot_50 = 0;
    do
    {
      FUN_0030b1f4(frame.slot_3c);
      FUN_00308c04(frame.slot_228);
      GT_STORE_P(frame.slot_510 , (void *) frame.slot_4c0);
      frame.slot_50c = 0x80;
      frame.slot_508 = 0;
      ((u32 *) frame.slot_4c0)[0] = ((u32) ((u32 *) frame.slot_4c0)[0]) & 0xffffff00;
      FUN_00318bfc(&frame.slot_510, frame.slot_3c);
      FUN_0031f8c0(&frame.slot_510);
      FUN_0030ac60(frame.slot_110, GT_LOAD_P(u32, frame.slot_510));
      node_ptr = (void *) frame.slot_110;
      temp_ptr = (GT_PTR32(u8) *) frame.slot_500;
      do
      {
        owner_ptr = (void *) temp_ptr;
        item_ptr = (void *) node_ptr;
        data_ptr = (void *) GT_LOAD_P(void, item_ptr->voidptr_8);
        call_ptr = (void *) GT_LOAD_P(void, item_ptr->voidptr_4);
        work_ptr = (void *) GT_LOAD_P(void, item_ptr->voidptr_c);
        GT_STORE_P(owner_ptr->ptr_0 , (void *) GT_LOAD_P(void, item_ptr->voidptr_0));
        node_ptr = ((void *) item_ptr) + 0x10;
        GT_STORE_P(owner_ptr->ptr_8 , (void *) data_ptr);
        GT_STORE_P(owner_ptr->ptr_4 , (void *) call_ptr);
        GT_STORE_P(owner_ptr->ptr_c , (void *) work_ptr);
        temp_ptr = (void *) (&owner_ptr->voidptr_10);
      }
      while (((void *) node_ptr) != ((u32 *) (((u8 *) frame.slot_110) + 48)));
      call_ptr = (void *) GT_LOAD_P(void, node_ptr->voidptr_0);
      data_ptr = (void *) GT_LOAD_P(void, item_ptr->voidptr_14);
      GT_STORE_P(owner_ptr->ptr_18 , (void *) GT_LOAD_P(void, item_ptr->voidptr_18));
      GT_STORE_P(owner_ptr->ptr_10 , (void *) call_ptr);
      GT_STORE_P(owner_ptr->ptr_14 , (void *) data_ptr);
      if (((GT_LOAD_P(u8, frame.slot_500[0]) != 0) && ((offset = FUN_0030b06c(GT_LOAD_P(u32, frame.slot_510), 1), offset != 0))) || ((FUN_2ded_0030899c(frame.slot_228, frame.slot_3c, 1, 1), frame.slot_224 != 0)))
        goto label_2;
      offset = FUN_00307294(value, frame.slot_48);
      if (offset == 0)
        goto label_3;
      distance = (offset + 0xfU) & 0xfffffff0;
      frame.slot_48 = frame.slot_48 + distance;
      if (((s32) distance) < 1)
      {
        word = 1;
      }
      else
      {
        adjustment = 0;
        data_word = distance;
        do
        {
          stride = value5;
          if (((s32) data_word) < ((s32) value5))
          {
            stride = data_word;
          }
          amount = (adjustment + stride) - offset;
          if (((s32) (adjustment + stride)) <= offset)
          {
            amount = 0;
          }
          frame.slot_518 = result;
          frame.slot_514 = stride;
          delta = FUN_00308650(frame.slot_340, &frame.slot_518);
          adjustment = adjustment + delta;
          if (delta < ((s32) stride))
          {
            label_4:
            word = 0;

            goto label_5;
          }
          frame.slot_520 = result;
          frame.slot_51c = delta - amount;
          state = FUN_00308508(frame.slot_228, &frame.slot_520);
          if (state < (delta - amount))
            goto label_4;
          data_word = distance - adjustment;
        }
        while (adjustment < ((s32) distance));
        word = 1;
      }
      label_5:
      FUN_00308778(frame.slot_228);

      offset = (frame.slot_50 * 0x10) + 0x20;
      distance = *((u32 *) (((u8 *) GT_LOAD_P(LocalView_p2r9g_b12_00_NestedView_00307cbc_1, value->ptr_4)) + offset));
      object_ptr = (LocalView_p2r9g_b12_00_00307cbc_ptr4 *) ((__INTPTR_TYPE__) ((((distance << 0x18) | (((distance >> 8) & 0xff) << 0x10)) | (((distance >> 0x10) & 0xff) << 8)) | (distance >> 0x18)));
      if ((object_ptr->s8_0 != '.') || (object_ptr->s8_1 != '.'))
      {
        frame.slot_50c = 0x80;
        frame.slot_508 = 0;
        frame.slot_440[0] = 0;
        GT_STORE_P(frame.slot_510 , (void *) frame.slot_440);
        FUN_fixa77b0d_0031f928(&frame.slot_510, frame.slot_40);
        distance = *((u32 *) (((u8 *) GT_LOAD_P(LocalView_p2r9g_b12_00_NestedView_00307cbc_1, value->ptr_4)) + offset));
        FUN_0031fa70(&frame.slot_510, (((distance << 0x18) | (((distance >> 8) & 0xff) << 0x10)) | (((distance >> 0x10) & 0xff) << 8)) | (distance >> 0x18));
        if (word)
        {
          GT_STORE_P(frame.slot_500[0] , (void *) frame.slot_3c0);
          GT_STORE_P(frame.slot_500[1] , (u8 *) ((__INTPTR_TYPE__) 0x80));
          GT_STORE_P(frame.slot_500[2] , 0);
          frame.slot_3c0[0] = 0;
          FUN_6c6e_00318bfc(frame.slot_500, frame.slot_440);
          FUN_0031f8c0(frame.slot_500);
          FUN_0030ac60(frame.slot_d0, GT_LOAD_P(u8, frame.slot_500[0]));
          aux_ptr = (void *) frame.slot_4c0;
          state_ptr = (void *) frame.slot_d0;
          do
          {
            target_ptr = (void *) state_ptr;
            record_ptr = (void *) aux_ptr;
            distance = target_ptr->u32_4;
            data_word = target_ptr->u32_8;
            stride = target_ptr->u32_c;
            record_ptr->u32_0 = target_ptr->u32_0;
            state_ptr = ((void *) target_ptr) + 0x10;
            record_ptr->u32_4 = distance;
            record_ptr->u32_8 = data_word;
            record_ptr->u32_c = stride;
            aux_ptr = &record_ptr->u32_10;
          }
          while (state_ptr != ((u32 *) (((u8 *) frame.slot_d0) + 48)));
          distance = *state_ptr;
          data_word = target_ptr->u32_14;
          record_ptr->u32_18 = target_ptr->u32_18;
          record_ptr->u32_10 = distance;
          record_ptr->u32_14 = data_word;
          if ((((u32 *) frame.slot_4c0)[0] == 0) || ((offset = FUN_0030b06c(GT_LOAD_P(u8, frame.slot_500[0]), 1), offset == 0)))
          {
            FUN_0030ac60(frame.slot_90, GT_LOAD_P(u32, frame.slot_510));
            aux_ptr = (void *) frame.slot_4c0;
            state_ptr = (void *) frame.slot_90;
            do
            {
              target_ptr = (void *) state_ptr;
              record_ptr = (void *) aux_ptr;
              distance = target_ptr->u32_4;
              data_word = target_ptr->u32_8;
              stride = target_ptr->u32_c;
              record_ptr->u32_0 = target_ptr->u32_0;
              state_ptr = ((void *) target_ptr) + 0x10;
              record_ptr->u32_4 = distance;
              record_ptr->u32_8 = data_word;
              record_ptr->u32_c = stride;
              aux_ptr = &record_ptr->u32_10;
            }
            while (state_ptr != ((u32 *) (((u8 *) frame.slot_90) + 48)));
            distance = *state_ptr;
            data_word = target_ptr->u32_14;
            record_ptr->u32_18 = target_ptr->u32_18;
            record_ptr->u32_10 = distance;
            record_ptr->u32_14 = data_word;
            if (((((u32 *) frame.slot_4c0)[0] == 0) && ((offset = FUN_73c9_0030b1f4(GT_LOAD_P(u32, frame.slot_510)), offset != 0))) && (offset != 9))
            {
              frame.slot_4c = 0;
            }
            else
            {
              offset = FUN_0030afac(frame.slot_3c, GT_LOAD_P(u32, frame.slot_510));
              if (offset != 0)
              {
                frame.slot_4c = 0;
              }
            }
          }
          else
          {
            frame.slot_4c = 0;
          }
        }
        else
        {
          frame.slot_4c = 0;
        }
      }
      FUN_1eba_00308808(frame.slot_228);
      frame.slot_50 = frame.slot_50 + 1;
    }
    while (frame.slot_44 != frame.slot_50);
    field_value = frame.slot_4c;
  }
  goto label_6;
  label_3:
  FUN_00308778(frame.slot_228);

  offset = 0;
  if (GT_LOAD_P(LocalView_p2r9g_b12_00_NestedView_00307cbc_1, value->ptr_4) != 0)
  {
    distance = GT_LOAD_P(LocalView_p2r9g_b12_00_NestedView_00307cbc_1, value->ptr_4)->u32_c;
    do
    {
      word = offset < ((s32) ((((distance << 0x18) | (((distance >> 8) & 0xff) << 0x10)) | (((distance >> 0x10) & 0xff) << 8)) | (distance >> 0x18)));
      offset = offset + 1;
    }
    while (word);
  }
  label_2:
  FUN_00308808(frame.slot_228);

  field_value = 0;
  label_6:
  FUN_00331254(result);

  FUN_00308778(frame.slot_340);
  label_1:
  FUN_00308808(frame.slot_340);

  return field_value;
}
