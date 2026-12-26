/* GT PSP EBOOT 0x0005d2c0 - leaf helper */
#include "g3_missing.h"
void gen_g3_missing_0005d2c0(Arg0Object_7437ed *value, s32 value2, Arg2Object_d03d33 *value3)
{
  LocalView_g3_missing_0005d2c0_ptr *object_ptr;
  s32 state;
  u32 result;
  s32 offset;
  s32 delta;
  LocalView_g3_missing_0005d2c0_tmp5 *item_ptr;
  LocalView_g3_missing_0005d2c0_tmp6 *node_ptr;
  node_ptr = (LocalView_g3_missing_0005d2c0_tmp6 *) (((u8 *) (((void *) value) + (value2 * 0x50))) + 0x4120);
  if (value3->s32_c == 0)
  {
    FUN_00062490(((void *) value) + 0x401c, (s32) node_ptr->s16_1e);
    node_ptr->u8_17 = 0;
    item_ptr = (void *) FUN_000d60bc(value->u32_5ac);
    if (item_ptr == 0)
    {
      object_ptr = (void *) GT_LOAD_P(LocalView_g3_missing_0005d2c0_ptr, value->ptr_3f50);
      goto label_1;
    }
    item_ptr = (LocalView_g3_missing_0005d2c0_tmp5 *) (((u8 *) (((void *) value) + ((value2 * 0xa8) + (value->s32_3e78 * 0x1c38)))) + 0x608);
    item_ptr->u8_12ca = 0;
    item_ptr->u8_d89 = 0;
    item_ptr->u8_1029 = 0;
    item_ptr->u8_102a = 0;
    item_ptr->u8_12c9 = 0;
  }
  else
  {
    result = value->u32_5b4;
    item_ptr = 0;
    while (1)
    {
      object_ptr = (void *) FUN_000f49fc(result, value2, item_ptr);
      if (object_ptr != 0)
      {
        FUN_000f5480(value->u32_5b4, 0, value2, item_ptr);
        GT_LOAD_FN(Vcall_0005d2c0_1, GT_LOAD_P(Vtable_0005d2c0_ptr, object_ptr->ptr_0)->ptr_c)(object_ptr);
        GT_LOAD_FN(Vcall_0005d2c0_1, GT_LOAD_P(Vtable_0005d2c0_ptr, object_ptr->ptr_0)->ptr_4)(object_ptr);
      }
      if ((((void *) item_ptr) + 1) == ((void *) ((__INTPTR_TYPE__) 2)))
        break;
      result = value->u32_5b4;
      item_ptr = (LocalView_g3_missing_0005d2c0_tmp5 *) (((u8 *) item_ptr) + 1);
    }

    FUN_0009e3ec(value->u32_5b0, value2);
    if (node_ptr->s8_18 == '\0')
    {
      item_ptr = GT_LOAD_P(void, GT_LOAD_P(LocalView_g3_missing_0005d2c0_ptr, value->ptr_3f50)->voidptr_0) + (node_ptr->s16_1e * 0x188);
      item_ptr->u8_15 = 1;
      FUN_00059478(item_ptr, 0);
      FUN_00059a18(item_ptr);
      item_ptr->u32_2c = 0xffffffff;
    }
    item_ptr = (void *) FUN_000d60bc(value->u32_5ac);
    if (item_ptr == 0)
    {
      object_ptr = (void *) GT_LOAD_P(LocalView_g3_missing_0005d2c0_ptr, value->ptr_3f50);
      goto label_1;
    }
    *(((((u8 *) value) + (value2 * 0xa8)) + (value->s32_3e78 * 0x1c38)) + 0x1391) = 0;
  }
  object_ptr = (void *) GT_LOAD_P(LocalView_g3_missing_0005d2c0_ptr, value->ptr_3f50);
  label_1:
  if (0 < object_ptr->s32_4)
  {
    delta = 0;
    offset = 0;
    item_ptr = (void *) GT_LOAD_P(void, object_ptr->voidptr_0);
    while (1)
    {
      delta = delta + 1;
      item_ptr = (LocalView_g3_missing_0005d2c0_tmp5 *) (((u8 *) item_ptr) + offset);
      state = item_ptr->s32_2c;
      offset = offset + 0x188;
      if (state == (-1))
      {
        state = item_ptr->s32_1c;
      }
      if (state == value2)
      {
        item_ptr->u32_30 = 0xffffffff;
        item_ptr->u32_2c = 0xffffffff;
        object_ptr = (void *) GT_LOAD_P(LocalView_g3_missing_0005d2c0_ptr, value->ptr_3f50);
        item_ptr = (void *) GT_LOAD_P(void, object_ptr->voidptr_4);
      }
      else
      {
        item_ptr = (void *) GT_LOAD_P(void, object_ptr->voidptr_4);
      }
      if (((s32) (((u32) ((__UINTPTR_TYPE__) item_ptr)))) <= ((s32) (((u32) delta))))
        break;
      item_ptr = (void *) GT_LOAD_P(void, object_ptr->voidptr_0);
    }

  }

  offset = 0;
  item_ptr = (void *) node_ptr;
  do
  {
    offset = offset + 1;
    item_ptr->u8_4 = 0xff;
    item_ptr = (LocalView_g3_missing_0005d2c0_tmp5 *) (((u8 *) item_ptr) + 1);
  }
  while (offset != 2);
  node_ptr->u32_24 = 0;
  node_ptr->u8_19 = 0;
  node_ptr->u8_1a = 0;
  return;
}
