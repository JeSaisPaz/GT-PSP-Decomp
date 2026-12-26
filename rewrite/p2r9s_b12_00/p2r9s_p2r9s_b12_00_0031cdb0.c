/* GT PSP EBOOT 0x0031cdb0 - leaf helper */
#include "p2r9s_b12_00.h"
u32 *p2r9s_p2r9s_b12_00_0031cdb0(u32 *object, Arg1Object_964cdc *value2)
{
  Frame_0031cdb0 frame;
  u8 word;
  u16 value;
  u16 data_word;
  u16 field_value;
  s16 result;
  u32 *aux_ptr;
  u32 state;
  s32 status;
  u32 call_result;
  u32 out_value;
  LocalView_p2r9s_b12_00_0031cdb0_ptr2 *object_ptr;
  u32 status_value;
  u32 raw_word;
  LocalView_p2r9s_b12_00_0031cdb0_ptr3 *item_ptr;
  LocalView_p2r9s_b12_00_0031cdb0_ptr4 *node_ptr;
  s16 mode;
  LocalView_p2r9s_b12_00_0031cdb0_ptr5 *record_ptr;
  LocalView_p2r9s_b12_00_0031cdb0_ptr6 *owner_ptr;
  u32 offset;
  object_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b12_00_0031cdb0_ptr2, value2->ptr_4);
  if (object_ptr == 0)
  {
    object_ptr = (void *) FUN_0031cc48(value2->u32_c);
    GT_STORE_P(value2->ptr_4 , (void *) object_ptr);
  }
  GT_LOAD_FN(Vcall_0031cdb0_1, GT_LOAD_P(Vtable_0031cdb0_ptr2, object_ptr->ptr_0)->ptr_8)(&frame.slot_3f0, object_ptr);
  aux_ptr = &frame.slot_5d2;
  record_ptr = (void *) (&frame.slot_3f0);
  if ((((u32) ((__UINTPTR_TYPE__) (&frame.slot_5d2))) & 2) == 0)
  {
    do
    {
      node_ptr = (void *) record_ptr;
      item_ptr = (void *) aux_ptr;
      call_result = node_ptr->u32_4;
      out_value = node_ptr->u32_8;
      status_value = node_ptr->u32_c;
      item_ptr->u32_0 = node_ptr->u32_0;
      record_ptr = ((void *) node_ptr) + 0x10;
      item_ptr->u32_4 = call_result;
      item_ptr->u32_8 = out_value;
      item_ptr->u32_c = status_value;
      aux_ptr = &item_ptr->u32_10;
    }
    while (((void *) record_ptr) != ((u32 *) (((u8 *) frame.slot_3e8) + 216)));
    call_result = node_ptr->u32_14;
    out_value = node_ptr->u32_18;
    item_ptr->u32_10 = record_ptr->u32_0;
    item_ptr->u32_14 = call_result;
    item_ptr->u32_18 = out_value;
    item_ptr->u8_1c = node_ptr->u8_1c;
  }
  else
  {
    do
    {
      node_ptr = (void *) record_ptr;
      item_ptr = (void *) aux_ptr;
      value = node_ptr->u16_2;
      data_word = node_ptr->u16_4;
      field_value = node_ptr->u16_6;
      item_ptr->u16_0 = node_ptr->u16_0;
      record_ptr = (void *) (&node_ptr->u32_8);
      item_ptr->u16_2 = value;
      item_ptr->u16_4 = data_word;
      item_ptr->u16_6 = field_value;
      aux_ptr = (void *) (&item_ptr->u16_8);
    }
    while (((void *) record_ptr) != ((u32 *) (((u8 *) frame.slot_3e8) + 224)));
    value = node_ptr->u16_a;
    item_ptr->u16_8 = record_ptr->u16_0;
    item_ptr->u16_a = value;
    item_ptr->u8_c = node_ptr->u8_c;
  }
  FUN_0031ee94(frame.slot_300, &frame.slot_5d2, GT_LOAD_P(u32, value2->ptr_8));
  aux_ptr = &frame.slot_6c0;
  record_ptr = (void *) frame.slot_300;
  do
  {
    node_ptr = (void *) record_ptr;
    item_ptr = (void *) aux_ptr;
    call_result = node_ptr->u32_4;
    out_value = node_ptr->u32_8;
    status_value = node_ptr->u32_c;
    item_ptr->u32_0 = node_ptr->u32_0;
    record_ptr = ((void *) node_ptr) + 0x10;
    item_ptr->u32_4 = call_result;
    item_ptr->u32_8 = out_value;
    item_ptr->u32_c = status_value;
    aux_ptr = &item_ptr->u32_10;
  }
  while (((void *) record_ptr) != ((u32 *) (((u8 *) frame.slot_300) + 224)));
  call_result = node_ptr->u32_14;
  out_value = node_ptr->u32_18;
  item_ptr->u32_10 = record_ptr->u32_0;
  item_ptr->u32_14 = call_result;
  item_ptr->u32_18 = out_value;
  item_ptr->u8_1c = node_ptr->u8_1c;
  aux_ptr = object;
  record_ptr = (void *) (&frame.slot_6c0);
  if ((((u32) ((__UINTPTR_TYPE__) object)) & 3) == 0)
  {
    do
    {
      node_ptr = (void *) record_ptr;
      item_ptr = (void *) aux_ptr;
      call_result = node_ptr->u32_4;
      out_value = node_ptr->u32_8;
      status_value = node_ptr->u32_c;
      item_ptr->u32_0 = node_ptr->u32_0;
      record_ptr = (LocalView_p2r9s_b12_00_0031cdb0_ptr5 *) (((u8 *) node_ptr) + 16);
      item_ptr->u32_4 = call_result;
      item_ptr->u32_8 = out_value;
      item_ptr->u32_c = status_value;
      aux_ptr = (void *) (((u8 *) item_ptr) + 16);
    }
    while (((void *) record_ptr) != frame.slot_5e0);
    call_result = record_ptr->u32_0;
    out_value = node_ptr->u32_14;
    status_value = node_ptr->u32_18;
    item_ptr->u8_1c = node_ptr->u8_1c;
    item_ptr->u32_10 = call_result;
    item_ptr->u32_14 = out_value;
    item_ptr->u32_18 = status_value;
  }
  else
  {
    record_ptr = (void *) (&frame.slot_6c0);
    do
    {
      node_ptr = (void *) record_ptr;
      item_ptr = (void *) aux_ptr;
      value = node_ptr->u16_2;
      data_word = node_ptr->u16_4;
      field_value = node_ptr->u16_6;
      item_ptr->u16_0 = node_ptr->u16_0;
      record_ptr = (LocalView_p2r9s_b12_00_0031cdb0_ptr5 *) (((u8 *) node_ptr) + 8);
      item_ptr->u16_2 = value;
      item_ptr->u16_4 = data_word;
      item_ptr->u16_6 = field_value;
      aux_ptr = (void *) (((u8 *) item_ptr) + 8);
    }
    while (((void *) record_ptr) != (&frame.slot_5d8));
    word = node_ptr->u8_c;
    item_ptr->u32_8 = record_ptr->u32_0;
    item_ptr->u8_c = word;
  }
  offset = (u32) GenLoadLE(&frame.slot_5d2, 2, 2);
  call_result = FUN_0031dc64(object);
  state = offset - 1;
  if (6 < state)
  {
    if (0x37 < (offset - 0x10))
      goto label_1;
    state = GenSrem(offset - 0x10, 7);
  }
  if (state != 0)
  {
    FUN_0031ca78(frame.slot_210, &frame.slot_5d2);
    aux_ptr = (void *) frame.slot_4e4;
    record_ptr = (void *) frame.slot_210;
    do
    {
      node_ptr = (void *) record_ptr;
      item_ptr = (void *) aux_ptr;
      out_value = node_ptr->u32_4;
      status_value = node_ptr->u32_8;
      raw_word = node_ptr->u32_c;
      item_ptr->u32_0 = node_ptr->u32_0;
      record_ptr = (LocalView_p2r9s_b12_00_0031cdb0_ptr5 *) (((u8 *) node_ptr) + 16);
      item_ptr->u32_4 = out_value;
      item_ptr->u32_8 = status_value;
      item_ptr->u32_c = raw_word;
      aux_ptr = (void *) (((u8 *) item_ptr) + 16);
    }
    while (((void *) record_ptr) != ((u32 *) (((u8 *) frame.slot_210) + 224)));
    out_value = node_ptr->u32_14;
    status_value = node_ptr->u32_18;
    item_ptr->u32_10 = record_ptr->u32_0;
    item_ptr->u32_14 = out_value;
    item_ptr->u32_18 = status_value;
    item_ptr->u8_1c = node_ptr->u8_1c;
    out_value = FUN_0031dc64(frame.slot_4e4);
    if (gen_u16_004dca34 != 0xffff)
    {
      owner_ptr = (void *) gen_arrs16_004dca34;
      result = gen_u16_004dca36;
      mode = gen_u16_004dca34;
      while (1)
      {
        status_value = FUN_0031d410(out_value, result);
        FUN_0031d758(call_result, mode, status_value);
        mode = owner_ptr->s16_4;
        if (mode == (-1))
          break;
        result = owner_ptr->s16_6;
        owner_ptr = (LocalView_p2r9s_b12_00_0031cdb0_ptr6 *) (((u8 *) owner_ptr) + 4);
      }

    }
    status = FUN_0031d410(out_value, 0x17);
    if ((status != 0) && ((status = FUN_0031d410(out_value, 0x18), status != 0)))
    {
      FUN_0031d758(call_result, 10, 1);
    }
    status = FUN_0031d410(out_value, 8);
    if ((((status != 0) && ((status = FUN_0031d410(out_value, 0x1a), status != 0))) && ((status = FUN_0031d410(out_value, 0x1b), status != 0))) && ((status = FUN_0031d410(out_value, 0x1c), status != 0)))
    {
      FUN_0031d758(call_result, 0xc, 1);
    }
  }
  label_1:
  state = offset - 8;

  if (7 < state)
  {
    if (0x37 < (offset - 0x10))
    {
      return object;
    }
    state = (offset - 0x10) / 7;
  }
  if (state != 0)
  {
    FUN_00336480(frame.slot_120, &frame.slot_5d2);
    aux_ptr = (void *) frame.slot_4e4;
    record_ptr = (void *) frame.slot_120;
    do
    {
      node_ptr = (void *) record_ptr;
      item_ptr = (void *) aux_ptr;
      out_value = node_ptr->u32_4;
      status_value = node_ptr->u32_8;
      raw_word = node_ptr->u32_c;
      item_ptr->u32_0 = node_ptr->u32_0;
      record_ptr = (void *) (((void *) node_ptr) + 4);
      item_ptr->u32_4 = out_value;
      item_ptr->u32_8 = status_value;
      item_ptr->u32_c = raw_word;
      aux_ptr = (void *) (((void *) item_ptr) + 4);
    }
    while (((void *) record_ptr) != ((u32 *) (((u8 *) frame.slot_120) + 224)));
    out_value = node_ptr->u32_14;
    status_value = node_ptr->u32_18;
    item_ptr->u32_10 = record_ptr->u32_0;
    item_ptr->u32_14 = out_value;
    item_ptr->u32_18 = status_value;
    item_ptr->u8_1c = node_ptr->u8_1c;
    out_value = FUN_0031dc64(frame.slot_4e4);
    if (state == 1)
    {
      status = FUN_0031d410(out_value, 0x10);
      if (status != 0)
      {
        FUN_0031d758(call_result, 6, 1);
      }
      status = FUN_0031d410(out_value, 0x15);
      if (status != 0)
      {
        FUN_0031d758(call_result, 5, 1);
      }
    }
  }
  return object;
}
