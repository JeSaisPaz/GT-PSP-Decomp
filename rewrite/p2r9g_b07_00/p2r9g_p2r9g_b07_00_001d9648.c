/* GT PSP EBOOT 0x001d9648 - leaf helper */
#include "p2r9g_b07_00.h"
void p2r9g_p2r9g_b07_00_001d9648(Arg0Object_cb6371 *value, Arg1Object_ae79a3 *object2)
{
  LocalView_p2r9g_b07_00_001d9648_tmp *object_ptr;
  void *aux_ptr;
  void *temp_ptr;
  LocalView_p2r9g_b07_00_001d9648_tmp4 *item_ptr;
  u32 state;
  u32 status;
  s32 offset;
  u32 result;
  float value_f;
  float scale_f;
  float ratio_f;
  u8 *value_bytes = (u8 *) value;
  if (value->s32_1b8 == 1)
  {
    value->s32_1b8 = 0;
    FUN_003304e0(gen_arru8_004f1428);
    FUN_001a7194(object2, &value->s32_138, ((void *) value) + 0x13c);
    FUN_0033057c(gen_arru8_004f1428);
  }
  if (value->s32_1bc == 1)
  {
    value->s32_1bc = 0;
    FUN_003304e0(gen_arru8_004f1400);
    status = value->u32_140;
    if ((status & 0x400) != 0)
    {
      status = (status & 0xfffffb7f) | ((((((s32) (status << 0x18)) >> 0x1f) + 1U) & 1) << 7);
      value->u32_140 = status;
    }
    if ((status & 0x800) != 0)
    {
      status = (status & 0xfffff6ff) | ((((((s32) (status << 0x17)) >> 0x1f) + 1U) & 1) << 8);
      value->u32_140 = status;
    }
    if ((status & 0x1000) != 0)
    {
      value->u32_140 = (status & 0xffffedff) | ((((((s32) (status << 0x16)) >> 0x1f) + 1U) & 1) << 9);
    }
    FUN_0033057c(gen_arru8_004f1400);
    item_ptr = (void *) GT_LOAD_P(void, value->voidptr_140);
  }
  else
  {
    item_ptr = (void *) GT_LOAD_P(void, value->voidptr_140);
  }
  object_ptr = (LocalView_p2r9g_b07_00_001d9648_tmp *) (((u8 *) (((void *) value) + ((s32) ((((s32) (((u32) ((__UINTPTR_TYPE__) item_ptr)) << 0x18)) >> 0x1f) * (-0xc))))) + 0xe0);
  offset = object_ptr->s32_c;
  status = (object_ptr->s32_10 - offset) >> 3;
  result = value->u32_e8;
  if (status < 2)
  {
    return;
  }
  if ((value->s32_138 == 0) || ((item_ptr = (LocalView_p2r9g_b07_00_001d9648_tmp4 *) (((u8 *) (((void *) value) + ((s32) ((((s32) (((u32) ((__UINTPTR_TYPE__) item_ptr)) << 0x17)) >> 0x1f) * (-0xc))))) + 0x100), object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b07_00_001d9648_tmp, item_ptr->ptr_4), status != ((GT_LOAD_P(u8, item_ptr->ptr_8) - ((u8 *) object_ptr)) >> 3))))
  {
    object_ptr = 0;
  }
  value_f = (float) FUN_888e_001a4bf4(object2);
  state = value->u32_140;
  if ((state & 0x10) != 0)
  {
    FUN_001a4c0c(GenMulF(value_f, value_f), object2);
    GT_LOAD_FN(Vcall_001d9648_1, GT_LOAD_P(Vtable_001d9648_object2, object2->ptr_0)->ptr_108)(object2, ((void *) value) + 0x170);
    if (object_ptr != 0)
    {
      object2->u8_118 = 1;
      object2->s32_11c = value->s32_138;
    }
    ratio_f = value->f32_1b0;
    scale_f = value->f32_1b4;
    GT_LOAD_FN(Vcall_001d9648_2, GT_LOAD_P(Vtable_001d9648_object2, object2->ptr_0)->ptr_110)(object2, 0);
    aux_ptr = (void *) FUN_91c7_001a4b20(object2);
    FUN_001bfda8(ratio_f, scale_f, aux_ptr);
    GT_LOAD_FN(Vcall_001d9648_3, GT_LOAD_P(Vtable_001d9648_object2, object2->ptr_0)->ptr_10c)(object2, result, status, offset, object_ptr, 0);
    aux_ptr = (void *) FUN_91c7_001a4b20(object2);
    FUN_7950_001bfda8(GenNegF(ratio_f), GenNegF(scale_f), aux_ptr);
    GT_LOAD_FN(Vcall_001d9648_4, GT_LOAD_P(Vtable_001d9648_object2, object2->ptr_0)->ptr_114)(object2);
    if (object_ptr == 0)
    {
      state = value->u32_140;
    }
    else
    {
      FUN_001a4c24(object2);
      state = value->u32_140;
    }
  }
  item_ptr = (LocalView_p2r9g_b07_00_001d9648_tmp4 *) (((u8 *) (((void *) value) + ((((s32) (state << 0x16)) >> 0x1f) * (-0xc)))) + 0x110);
  temp_ptr = (void *) GT_LOAD_P(void, item_ptr->voidptr_10);
  item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b07_00_001d9648_tmp4, item_ptr->ptr_c);
  if (item_ptr == temp_ptr)
  {
    GT_LOAD_FN(Vcall_001d9648_1, GT_LOAD_P(Vtable_001d9648_object2, object2->ptr_0)->ptr_108)(object2, (Arg0Object_cb6371 *) (value_bytes + 0x150));
    temp_ptr = 0;
  }
  else
  {
    state = (((u8 *) temp_ptr) - ((u8 *) item_ptr)) >> 4;
    if (state == 1)
    {
      GT_LOAD_FN(Vcall_001d9648_1, GT_LOAD_P(Vtable_001d9648_object2, object2->ptr_0)->ptr_108)(object2, (void *) item_ptr);
      temp_ptr = 0;
    }
    else
    {
      temp_ptr = 0;
      if (status == state)
      {
        temp_ptr = item_ptr;
      }
    }
  }
  if (object_ptr != 0)
  {
    object2->u8_118 = 1;
    object2->s8_150 = (s8) ((value->u32_140 & 0x3f) >> 5);
    object2->s8_151 = (s8) ((value->u32_140 & 0x7f) >> 6);
    object2->s32_11c = value->s32_138;
  }
  GT_LOAD_FN(Vcall_001d9648_2, GT_LOAD_P(Vtable_001d9648_object2, object2->ptr_0)->ptr_110)(object2, value->u32_144);
  GT_LOAD_FN(Vcall_001d9648_3, GT_LOAD_P(Vtable_001d9648_object2, object2->ptr_0)->ptr_10c)(object2, result, status, offset, object_ptr, temp_ptr);
  item_ptr = (void *) GT_LOAD_P(Vtable_001d9648_object2, object2->ptr_0);
  if ((value->u32_140 & 8) != 0)
  {
    GT_LOAD_FN(Vcall_001d9648_1, GT_LOAD_P(Vtable_001d9648_object2, object2->ptr_0)->ptr_108)(object2, (Arg0Object_cb6371 *) (value_bytes + 400));
    GT_LOAD_FN(Vcall_001d9648_3, GT_LOAD_P(Vtable_001d9648_object2, object2->ptr_0)->ptr_10c)(object2, gen_data_00488c1c, status, offset, 0, 0);
    item_ptr = (void *) GT_LOAD_P(Vtable_001d9648_object2, object2->ptr_0);
  }
  GT_LOAD_FN(Vcall_001d9648_4, GT_LOAD_P(Vtable_001d9648_object2, object2->ptr_0)->ptr_114)(object2);
  if (object_ptr != 0)
  {
    FUN_c667_001a4c24(value_f, object2);
  }
  FUN_001a4c0c(value_f, object2);
  return;
}
