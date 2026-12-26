/* GT PSP EBOOT 0x0011df70 - leaf helper */
#include "p2r9g_b04_00.h"
void p2r9g_p2r9g_b04_00_0011df70(Arg0Object_8c4d96 *value, u32 value2, u32 value3, void *value4)
{
  Frame_0011df70 frame;
  u8 word;
  u8 state;
  LocalView_p2r9g_b04_00_0011df70_ptr *object_ptr;
  LocalView_p2r9g_b04_00_0011df70_ptr2 *item_ptr;
  LocalView_p2r9g_b04_00_0011df70_tmp *node_ptr;
  s32 offset;
  u8 status;
  u32 data_word;
  u32 field_value;
  u32 raw_word;
  LocalView_p2r9g_b04_00_0011df70_ptr2 *record_ptr;
  LocalView_p2r9g_b04_00_0011df70_ptr2 *owner_ptr;
  LocalView_p2r9g_b04_00_0011df70_ptr2 *target_ptr;
  LocalView_p2r9g_b04_00_0011df70_ptr6 *slot_ptr;
  s32 delta;
  (void) value3;
  value->u32_240 = value2;
  value->u8_24c = 0;
  value->u8_24d = 0;
  object_ptr = (void *) FUN_0011c064(value, value2, value4);
  GT_STORE_P(value->ptr_244 , (void *) object_ptr);
  if (object_ptr == 0)
  {
    GT_STORE_P(value->ptr_248 , (LocalView_p2r9g_b04_00_0011df70_tmp *) ((__INTPTR_TYPE__) 0xffffffff));
    goto label_1;
  }
  item_ptr = (void *) ((__INTPTR_TYPE__) GT_LOAD_FN(Vcall_0011df70_3, GT_LOAD_P(Vtable_0011df70_ptr, object_ptr->ptr_0)->ptr_38)(object_ptr));
  value->f32_50 = GenBitsF32((u32) item_ptr->u32_0);
  value->f32_54 = GenBitsF32((u32) item_ptr->u32_4);
  value->f32_58 = GenBitsF32((u32) item_ptr->u32_8);
  value->f32_5c = GenBitsF32((u32) item_ptr->u32_c);
  item_ptr = (void *) ((__INTPTR_TYPE__) GT_LOAD_FN(Vcall_0011df70_1, GT_LOAD_P(Vtable_0011df70_obj1, ((LocalView_p2r9g_b04_00_0011df70_obj1 *) GT_LOAD_P(LocalView_p2r9g_b04_00_0011df70_ptr, value->ptr_244))->ptr_0)->ptr_3c)(((LocalView_p2r9g_b04_00_0011df70_obj1 *) GT_LOAD_P(LocalView_p2r9g_b04_00_0011df70_ptr, value->ptr_244))));
  value->f32_60 = GenBitsF32((u32) item_ptr->u32_0);
  value->f32_64 = GenBitsF32((u32) item_ptr->u32_4);
  value->f32_68 = GenBitsF32((u32) item_ptr->u32_8);
  value->f32_6c = GenBitsF32((u32) item_ptr->u32_c);
  value->f32_80 = value->f32_1f8;
  node_ptr = (void *) FUN_000d3f54(value2, value4);
  if (node_ptr == 0)
  {
    node_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b04_00_0011df70_tmp, value->ptr_248);
  }
  else
  {
    FUN_0011ddac(value, value->u32_1fc);
    node_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b04_00_0011df70_tmp, value->ptr_248);
  }
  if (value4 == node_ptr)
  {
    data_word = value->u32_1fc;
  }
  else
  {
    FUN_001222ec(GT_LOAD_P(LocalView_p2r9g_b04_00_0011df70_ptr6, value->ptr_250));
    FUN_4202_001222ec(GT_LOAD_P(s32, value->ptr_25c));
    FUN_4202_001222ec(GT_LOAD_P(s32, value->ptr_260));
    FUN_4202_001222ec(GT_LOAD_P(s32, value->ptr_254));
    GT_STORE_P(value->ptr_248 , (void *) value4);
    data_word = value->u32_1fc;
  }
  switch (data_word)
  {
    case 0:
      value->u32_284 = 0;
      break;

    case 1:
      value->u32_284 = 3;
      break;

    case 2:

    case 3:

    case 4:

    case 9:

    case 10:

    case 0xb:

    case 0xc:

    case 0xd:

    case 0xe:

    case 0xf:

    case 0x10:

    case 0x11:

    case 0x12:

    case 0x13:

    case 0x14:

    case 0x15:

    case 0x16:

    case 0x17:

    case 0x18:

    case 0x19:

    case 0x1b:

    default:
      value->u32_284 = 7;
      break;

    case 5:
      value->u32_284 = 5;
      break;

    case 6:
      value->u32_284 = 4;
      break;

    case 7:

    case 8:
      value->u32_284 = 6;
      break;

    case 0x1a:
      value->u32_284 = 1;
      break;

    case 0x1c:

    case 0x1d:
      value->u32_284 = 2;
      break;

    case 0x1e:

    case 0x1f:
      value->u32_284 = 9;
      break;

    case 0x20:
      value->u32_284 = 0xc;
      break;

    case 0x21:
      value->u32_284 = 8;
      break;

    case 0x22:
      value->u32_284 = 0xb;

  }

  item_ptr = ((void *) value) + 0x10;
  FUN_1eba_0034a648(item_ptr);
  node_ptr = (LocalView_p2r9g_b04_00_0011df70_tmp *) ((__INTPTR_TYPE__) 0xc);
  do
  {
    offset = 3;
    do
    {
      word = offset != 0;
      offset = offset + (-1);
    }
    while (word);
    node_ptr = ((void *) node_ptr) + (-1);
  }
  while (node_ptr != ((void *) ((__INTPTR_TYPE__) (-1))));
  offset = value->s32_284;
  delta = 0;
  owner_ptr = (void *) frame.slot_17c0;
  slot_ptr = (void *) (&value->ptr_250);
  node_ptr = (void *) value;
  do
  {
    record_ptr = item_ptr;
    target_ptr = owner_ptr;
    do
    {
      data_word = record_ptr->u32_4;
      field_value = record_ptr->u32_8;
      raw_word = record_ptr->u32_c;
      target_ptr->u32_0 = record_ptr->u32_0;
      record_ptr = ((void *) record_ptr) + 0x10;
      target_ptr->u32_4 = data_word;
      target_ptr->u32_8 = field_value;
      target_ptr->u32_c = raw_word;
      target_ptr = ((void *) target_ptr) + 0x10;
    }
    while (record_ptr != (((void *) value) + 0x1e0));
    if (offset == delta)
    {
      FUN_0012232c(GT_LOAD_P(void, slot_ptr->voidptr_0), owner_ptr);
      offset = value->s32_284;
    }
    else
      if (delta != 0xc)
    {
      GT_LOAD_FN(Vcall_0011df70_2, GT_LOAD_P(Vtable_0011df70_obj2, ((LocalView_p2r9g_b04_00_0011df70_obj2 *) GT_LOAD_P(void, node_ptr->voidptr_250))->ptr_0)->ptr_8)(GT_LOAD_P(void, node_ptr->voidptr_250), owner_ptr);
      offset = value->s32_284;
    }
    delta = delta + 1;
    slot_ptr = (LocalView_p2r9g_b04_00_0011df70_ptr6 *) (((u8 *) slot_ptr) + 4);
    owner_ptr = (LocalView_p2r9g_b04_00_0011df70_ptr2 *) (((u8 *) owner_ptr) + 464);
    node_ptr = (LocalView_p2r9g_b04_00_0011df70_tmp *) (((u8 *) node_ptr) + 4);
  }
  while (delta != 0xd);
  owner_ptr = (LocalView_p2r9g_b04_00_0011df70_ptr2 *) (((u8 *) frame.slot_17c0) + ((offset * 0x74) * 4));
  slot_ptr = (void *) item_ptr;
  do
  {
    data_word = owner_ptr->u32_4;
    field_value = owner_ptr->u32_8;
    raw_word = owner_ptr->u32_c;
    slot_ptr->u32_0 = owner_ptr->u32_0;
    owner_ptr = (LocalView_p2r9g_b04_00_0011df70_ptr2 *) (((u8 *) owner_ptr) + 16);
    slot_ptr->u32_4 = data_word;
    slot_ptr->u32_8 = field_value;
    slot_ptr->u32_c = raw_word;
    slot_ptr = (LocalView_p2r9g_b04_00_0011df70_ptr6 *) (((u8 *) slot_ptr) + 16);
  }
  while (((void *) owner_ptr) != ((u32 *) (((u8 *) frame.slot_15f0) + ((offset * 0x74) * 4))));
  node_ptr = (void *) GT_LOAD_P(void, value->voidptr_284);
  if ((node_ptr == ((void *) ((__INTPTR_TYPE__) 1))) && (value->u8_24c == '\0'))
  {
    value->f32_80 = GenBitsF32((u32) 0x4251b9a7);
  }
  if (node_ptr == ((void *) ((__INTPTR_TYPE__) 4)))
  {
    value->f32_80 = GenBitsF32((u32) 0x420c0000);
  }
  state = value->u8_24e;
  status = '\0';
  value->u8_24e = 0;
  if (((u32) ((__UINTPTR_TYPE__) ((LocalView_p2r9g_b04_00_0011df70_tmp *) (((u8 *) node_ptr) - 3U)))) < 3)
  {
    object_ptr = (void *) FUN_001220ec(value);
    node_ptr = (void *) ((__INTPTR_TYPE__) GT_LOAD_FN(Vcall_0011df70_4, GT_LOAD_P(Vtable_0011df70_ptr, object_ptr->ptr_0)->ptr_8)(object_ptr, 8));
    if (node_ptr == 0)
    {
      object_ptr = (void *) FUN_001220ec(value);
      node_ptr = (void *) ((__INTPTR_TYPE__) GT_LOAD_FN(Vcall_0011df70_4, GT_LOAD_P(Vtable_0011df70_ptr, object_ptr->ptr_0)->ptr_8)(object_ptr, 0x10));
      if (node_ptr == 0)
      {
        status = value->u8_24e;
        goto label_2;
      }
    }
    slot_ptr = (void *) frame.slot_5a0;
    do
    {
      data_word = slot_ptr->u32_4;
      field_value = slot_ptr->u32_8;
      raw_word = slot_ptr->u32_c;
      item_ptr->u32_0 = slot_ptr->u32_0;
      slot_ptr = (LocalView_p2r9g_b04_00_0011df70_ptr6 *) (((u8 *) slot_ptr) + 16);
      item_ptr->u32_4 = data_word;
      item_ptr->u32_8 = field_value;
      item_ptr->u32_c = raw_word;
      item_ptr = (LocalView_p2r9g_b04_00_0011df70_ptr2 *) (((u8 *) item_ptr) + 16);
    }
    while (((void *) slot_ptr) != ((u32 *) (((u8 *) frame.slot_5a0) + 464)));
    status = '\x01';
    value->u8_24e = 1;
  }
  label_2:
  if (status != state)
  {
    value->u8_c0 = 1;
  }

  label_1:
  frame.slot_17c4 = 0x3f800000;

  frame.slot_17d0 = 0;
  frame.slot_17cc = 0;
  frame.slot_17c8 = 0;
  FUN_00346774((Arg0Object_8c4d96 *) (((u8 *) value) + 0x1e4), ((Arg0Object_8c4d96 *) ((void *) value + 0x10)), &frame.slot_17d0);
  FUN_0011bf58(value);
  return;
}
/* gt-local-literal: compiler-generated switch jump table */
