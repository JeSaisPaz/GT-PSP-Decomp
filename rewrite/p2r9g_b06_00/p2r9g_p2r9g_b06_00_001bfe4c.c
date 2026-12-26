/* GT PSP EBOOT 0x001bfe4c - leaf helper */
#include "p2r9g_b06_00.h"
void p2r9g_p2r9g_b06_00_001bfe4c(Arg0Object_05714a *value, u32 value2)
{
  Frame_001bfe4c frame;
  s32 offset;
  u8 *cursor;
  u32 delta;
  u32 result;
  u32 word;
  u32 data_word;
  LocalView_p2r9g_b06_00_001bfe4c_ptr *object_ptr;
  s32 distance;
  u32 stride;
  u32 *aux_ptr;
  u32 *temp_ptr;
  LocalView_p2r9g_b06_00_001bfe4c_ptr *item_ptr;
  u64 call_result;
  FUN_00384f44(&frame.slot_68, ((void *) value) + 4);
  FUN_00381eb8(&frame.slot_6c, gen_str_004a22fc, &frame.slot_6d);
  cursor = (void *) GT_LOAD_P(u8, frame.slot_68);
  stride = *((u32 *) (GT_LOAD_P(u8, frame.slot_68) + (-0xc)));
  frame.slot_64 = stride;
  delta = *((u32 *) (GT_LOAD_P(u8, frame.slot_6c) + (-0xc)));
  frame.slot_60 = delta;
  temp_ptr = &frame.slot_60;
  if (stride <= delta)
  {
    temp_ptr = &frame.slot_64;
  }
  offset = FUN_a961_00332170(GT_LOAD_P(u8, frame.slot_68), GT_LOAD_P(u8, frame.slot_6c), *temp_ptr);
  distance = stride - delta;
  if (offset != 0)
  {
    distance = offset;
  }
  if ((GT_LOAD_P(u8, frame.slot_6c) + (-0xc)) != gen_arru8_00570fd0)
  {
    if (gt_gen_xadd_0035c804(GT_LOAD_P(u8, frame.slot_6c) + (-4), 0xffffffff) < 1)
    {
      FUN_0038142c(GT_LOAD_P(u8, frame.slot_6c) + (-0xc), &frame.slot_6e);
      cursor = (void *) GT_LOAD_P(u8, frame.slot_68);
    }
    else
    {
      cursor = (void *) GT_LOAD_P(u8, frame.slot_68);
    }
  }
  if (((cursor + (-0xc)) != gen_arru8_00570fd0) && ((offset = FUN_0035c804(cursor + (-4), 0xffffffff), offset < 1)))
  {
    FUN_0038142c(cursor + (-0xc), &frame.slot_6f);
  }
  if (distance == 0)
  {
    GT_STORE_P(frame.slot_5c , (void *) gen_arru8_00570fdc);
    FUN_00183a74(value2, &frame.slot_5c);
    object_ptr = (void *) gen_arru32_00488bdc;
    item_ptr = (void *) frame.slot_58;
    do
    {
      result = object_ptr->u32_4;
      word = object_ptr->u32_8;
      data_word = object_ptr->u32_c;
      item_ptr->u32_0 = object_ptr->u32_0;
      object_ptr = ((void *) object_ptr) + 0x10;
      aux_ptr = ((void *) item_ptr) + 0x10;
      item_ptr->u32_4 = result;
      item_ptr->u32_8 = word;
      item_ptr->u32_c = data_word;
      item_ptr = (void *) aux_ptr;
    }
    while (((void *) object_ptr) != gen_arru32_00488bfc);
    *aux_ptr = gen_data_00488bfc;
    item_ptr = (void *) frame.slot_58;
    do
    {
      cursor = (void *) FUN_dcd8_00183a74(value2, &frame.slot_5c);
      if (cursor == ((void *) ((__INTPTR_TYPE__) (-1))))
        break;
      if (cursor == ((void *) ((__INTPTR_TYPE__) 0x7d)))
        goto label_1;
      call_result = FUN_00373bf4(GT_LOAD_P(LocalView_p2r9g_b06_00_001bfe4c_ptr, frame.slot_5c));
      result = gt_fpu_bits(FUN_0036dec8((s32) call_result, (s32) (((u64) call_result) >> 0x20)));
      item_ptr->u32_0 = result;
      item_ptr = (void *) (&item_ptr->u32_4);
    }
    while (((void *) item_ptr) != (&frame.slot_34));
    FUN_0018282c(value2, 1);
    label_1:
    distance = 0;

    cursor = 0;
    do
    {
      item_ptr = (LocalView_p2r9g_b06_00_001bfe4c_ptr *) (((u8 *) frame.slot_58) + (distance * 4));
      offset = 0;
      do
      {
        result = item_ptr->u32_0;
        item_ptr = (void *) (&item_ptr->u32_4);
        object_ptr = (void *) ((((u32) ((__UINTPTR_TYPE__) GT_LOAD_P(LocalView_p2r9g_b06_00_001bfe4c_ptr, value->ptr_c))) + cursor) + offset);
        offset = offset + 0xc;
        object_ptr->u32_0 = result;
      }
      while (offset != 0x24);
      distance = distance + 3;
      cursor = cursor + 4;
    }
    while (distance != 9);
    item_ptr = (void *) (((u8 *) GT_LOAD_P(LocalView_p2r9g_b06_00_001bfe4c_ptr, frame.slot_5c)) + (-0xc));
    if ((((void *) item_ptr) != gen_arru32_00570fd0) && ((cursor = (void *) FUN_f2d4_0035c804(((u8 *) GT_LOAD_P(LocalView_p2r9g_b06_00_001bfe4c_ptr, frame.slot_5c)) + (-4), 0xffffffff), ((s32) ((__INTPTR_TYPE__) cursor)) < 1)))
    {
      FUN_0038142c(item_ptr, &frame.slot_70);
    }
  }
  return;
}
