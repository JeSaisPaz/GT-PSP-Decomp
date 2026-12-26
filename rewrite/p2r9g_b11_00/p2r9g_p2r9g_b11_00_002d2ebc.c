/* GT PSP EBOOT 0x002d2ebc - leaf helper */
#include "p2r9g_b11_00.h"
Arg0Object_d8ca35 *p2r9g_p2r9g_b11_00_002d2ebc(Arg0Object_d8ca35 *value)
{
  Frame_002d2ebc frame;
  s8 state;
  u8 offset;
  u8 delta;
  u32 distance;
  LocalView_p2r9g_b11_00_002d2ebc_tmp2 *object_ptr;
  void *cursor;
  GT_PTR32(u32) *aux_ptr; /* one of the two 4-byte frame slots */
  void *temp_ptr;
  u32 *call_ptr;
  u32 *data_ptr;
  void *work_ptr;
  float value_f;
  float scale_f;
  u8 *state_ptr;
  Arg0Object_d8ca35 *value_ptr;
  u8 *value_bytes = (u8 *) value;
  state_ptr = ((void *) value) + 0x24;
  GT_STORE_P(frame.slot_4c , (void *) (((void *) value) + 0x80));
  work_ptr = ((void *) value) + 0x70;
  FUN_00326b4c(((void *) value) + 0x40, state_ptr);
  FUN_003268e0(GT_LOAD_P(LocalView_p2r9g_b11_00_NestedView_002d2ebc_1, frame.slot_4c));
  FUN_003268e0(work_ptr);
  call_ptr = (void *) GT_LOAD_P(void, value->voidptr_34);
  GT_STORE_P(frame.slot_5c , (void *) call_ptr);
  distance = FUN_f4d7_00326868(state_ptr, 0);
  GT_STORE_P(frame.slot_50 , (void *) (&value->voidptr_34));
  if ((-1) < ((s32) distance))
  {
    scale_f = 0.71f;
    do
    {
      object_ptr = (void *) FUN_f2d4_00439cc4(((void *) value) + 8, distance);
      if (object_ptr->s8_1e == '\0')
      {
        state = object_ptr->s8_1f;
      }
      else
      {
        data_ptr = ((distance >> 5) * 4) + GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r9g_b11_00_NestedView_002d2ebc_1, frame.slot_4c)->voidptr_4);
        *data_ptr = (1 << ((~distance) & 0x1f)) | (*data_ptr);
        state = object_ptr->s8_1f;
      }
      if (state != '\0')
      {
        frame.slot_58 = object_ptr->f32_8;
        if (object_ptr->s8_21 == '\0')
        {
          if (((u8) object_ptr->s8_1d) == '\0')
          {
            frame.slot_58 = GenMulF(frame.slot_58, scale_f);
          }
        }
        else
        {
          if (object_ptr->s8_1e == '\0')
          {
            if (frame.slot_58 == 0.0f)
            {
              cursor = (void *) GT_LOAD_P(void, value->voidptr_54);
            }
            else
            {
              if (object_ptr->s8_20 == '\0')
                goto label_1;
              cursor = (void *) GT_LOAD_P(void, value->voidptr_54);
            }
            data_ptr = ((distance >> 5) * 4) + cursor;
            *data_ptr = (1 << ((~distance) & 0x1f)) | (*data_ptr);
          }
          else
          {
            data_ptr = (void *) (((u8 *) GT_LOAD_P(void, value->voidptr_54)) + ((distance >> 5) * 4));
            *data_ptr = (*data_ptr) & (~(1 << ((~distance) & 0x1f)));
          }
          label_1:
          cursor = (void *) FUN_00326908((Arg0Object_d8ca35 *) (value_bytes + 0x50), distance);

          if (cursor == 0)
          {
            value_f = 3.4028235e+38f;
            if (((u8) object_ptr->s8_1d) == '\0')
            {
              value_f = GenAddF(frame.slot_58, frame.slot_58);
            }
            data_ptr = (void *) (((u8 *) GT_LOAD_P(void, value->voidptr_74)) + ((distance >> 5) * 4));
            *data_ptr = (1 << ((~distance) & 0x1f)) | (*data_ptr);
            frame.slot_58 = value_f;
          }
          else
          {
            frame.slot_58 = 0.0f;
          }
        }
        if (0.0f < frame.slot_58)
        {
          GT_LOAD_P(LocalView_p2r9g_b11_00_NestedView_002d2ebc_2, frame.slot_5c)->u32_0 = distance;
          GT_LOAD_P(LocalView_p2r9g_b11_00_NestedView_002d2ebc_2, frame.slot_5c)[1].u32_0 = (gt_fpu_bits(frame.slot_58)) | (((s32) distance) >> 0x1f);
          GT_STORE_P(frame.slot_5c , (LocalView_p2r9g_b11_00_NestedView_002d2ebc_2 *) (((u8 *) GT_LOAD_P(LocalView_p2r9g_b11_00_NestedView_002d2ebc_2, frame.slot_5c)) + 8));
        }
      }
      distance = FUN_f4d7_00326868(state_ptr, distance + 1);
    }
    while ((-1) < ((s32) distance));
  }
  aux_ptr = (GT_PTR32(u32) *) (void *) (&frame.slot_5c);
  if (((void *) (((u8 *) call_ptr) + ((((u32) *(const u16 *) (const void *) (value_bytes + 6)) * 2) * 4))) <= ((void *) GT_LOAD_P(LocalView_p2r9g_b11_00_NestedView_002d2ebc_2, frame.slot_5c)))
  {
    aux_ptr = &frame.slot_60;
  }
  GT_STORE_P(frame.slot_60 , (u32 *) (((u8 *) call_ptr) + ((((u32) *(const u16 *) (const void *) (value_bytes + 6)) * 2) * 4)));
  value_ptr = (Arg0Object_d8ca35 *) (value_bytes + 0x60);
  data_ptr = GT_LOAD_P(u32, *aux_ptr);
  /* partial sort (first, middle, last): last is the write cursor */
  thunk_FUN_0043a4e8(call_ptr, data_ptr, GT_LOAD_P(void, frame.slot_5c));
  FUN_003268e0(value_ptr);
  delta = value->u8_6;
  for (GT_STORE_P(frame.slot_5c , (void *) GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r9g_b11_00_NestedView_002d2ebc_2, frame.slot_50)->voidptr_0)); ((void *) GT_LOAD_P(LocalView_p2r9g_b11_00_NestedView_002d2ebc_2, frame.slot_5c)) < ((void *) data_ptr); GT_STORE_P(frame.slot_5c , (LocalView_p2r9g_b11_00_NestedView_002d2ebc_2 *) (((u8 *) GT_LOAD_P(LocalView_p2r9g_b11_00_NestedView_002d2ebc_2, frame.slot_5c)) + 8)))
  {
    distance = GT_LOAD_P(LocalView_p2r9g_b11_00_NestedView_002d2ebc_2, frame.slot_5c)->u32_0;
    object_ptr = (void *) FUN_f2d4_00439cc4((Arg0Object_d8ca35 *) (value_bytes + 8), distance);
    offset = object_ptr->u8_22;
    if (delta < offset)
      break;
    call_ptr = (void *) (((u8 *) GT_LOAD_P(void, value->voidptr_64)) + ((distance >> 5) * 4));
    *call_ptr = (1 << ((~distance) & 0x1f)) | (*call_ptr);
    delta = delta - offset;
  }

  FUN_00326cdc(work_ptr, value_ptr);
  FUN_00326be4((Arg0Object_d8ca35 *) (value_bytes + 0x50), work_ptr);
  return value_ptr;
}
