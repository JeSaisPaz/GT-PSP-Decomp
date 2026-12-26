/* GT PSP EBOOT 0x000427d4 - leaf helper */
#include "p2r9g_b01_00.h"
void fn_str_mgamecondition_000427d4(s32 *object, u32 value2, s32 value3, u32 value4)
{
  Frame_000427d4 frame;
  void *aux_ptr;
  LocalView_p2r9g_b01_00_000427d4_ptr *object_ptr;
  LocalView_p2r9g_b01_00_000427d4_tmp2 *item_ptr;
  LocalView_p2r9g_b01_00_000427d4_tmp3 *node_ptr;
  s32 *temp_ptr;
  u32 *call_ptr;
  u32 *data_ptr;
  if (value3 == 0)
  {
    FUN_000418d0(&frame.slot_38, value2);
    if (frame.slot_38 == 0)
    {
      FUN_00257b7c(gen_str_00498a90);
    }
    aux_ptr = (void *) FUN_00041798(frame.slot_38);
    FUN_002579ec(&frame.slot_38);
    object_ptr = (void *) FUN_00090100(aux_ptr);
    FUN_00294c1c(frame.slot_30, 2);
    call_ptr = (void *) GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r9g_b01_00_000427d4_tmp3, frame.slot_30[0])->voidptr_14);
    FUN_00281b1c(&frame.slot_3c, (void *) ((__INTPTR_TYPE__) object_ptr->s32_0));
    if (call_ptr != (&frame.slot_3c))
    {
      FUN_00257ad8(call_ptr, frame.slot_3c);
    }
    FUN_1eba_002579ec(&frame.slot_3c);
    item_ptr = (void *) ((__INTPTR_TYPE__) object_ptr->s32_0);
    if (item_ptr == ((void *) ((__INTPTR_TYPE__) 2)))
    {
      FUN_00294c1c(&frame.slot_34, 3);
      call_ptr = (void *) GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r9g_b01_00_000427d4_tmp3, frame.slot_34)->voidptr_14);
      FUN_70d5_00281b1c(&frame.slot_4c, object_ptr->s32_4);
      if (call_ptr != (&frame.slot_4c))
      {
        FUN_00257ad8(call_ptr, frame.slot_4c);
      }
      FUN_1eba_002579ec(&frame.slot_4c);
      call_ptr = (void *) (((u8 *) GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r9g_b01_00_000427d4_tmp3, frame.slot_34)->voidptr_14)) + 4);
      FUN_70d5_00281b1c(&frame.slot_50, object_ptr->s32_8);
      if (call_ptr != (&frame.slot_50))
      {
        FUN_00257ad8(call_ptr, frame.slot_50);
      }
      FUN_1eba_002579ec(&frame.slot_50);
      data_ptr = &frame.slot_54;
      call_ptr = (void *) (((u8 *) GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r9g_b01_00_000427d4_tmp3, frame.slot_34)->voidptr_14)) + 8);
      FUN_70d5_00281b1c(data_ptr, object_ptr->s32_c);
      if (call_ptr != data_ptr)
      {
        FUN_00257ad8(call_ptr, frame.slot_54);
      }
    }
    else
      if (((u32) ((__UINTPTR_TYPE__) item_ptr)) < 3)
    {
      if (item_ptr != ((void *) ((__INTPTR_TYPE__) 1)))
        goto label_1;
      FUN_00294c1c(&frame.slot_34, 3);
      call_ptr = (void *) GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r9g_b01_00_000427d4_tmp3, frame.slot_34)->voidptr_14);
      FUN_70d5_00281b1c(&frame.slot_40, object_ptr->s32_4);
      if (call_ptr != (&frame.slot_40))
      {
        FUN_00257ad8(call_ptr, frame.slot_40);
      }
      FUN_1eba_002579ec(&frame.slot_40);
      call_ptr = (void *) (((u8 *) GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r9g_b01_00_000427d4_tmp3, frame.slot_34)->voidptr_14)) + 4);
      FUN_70d5_00281b1c(&frame.slot_44, object_ptr->s32_8);
      if (call_ptr != (&frame.slot_44))
      {
        FUN_00257ad8(call_ptr, frame.slot_44);
      }
      FUN_1eba_002579ec(&frame.slot_44);
      data_ptr = &frame.slot_48;
      call_ptr = (void *) (((u8 *) GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r9g_b01_00_000427d4_tmp3, frame.slot_34)->voidptr_14)) + 8);
      FUN_70d5_00281b1c(data_ptr, object_ptr->s32_c);
      if (call_ptr != data_ptr)
      {
        FUN_00257ad8(call_ptr, frame.slot_48);
      }
    }
    else
      if (item_ptr == ((void *) ((__INTPTR_TYPE__) 3)))
    {
      FUN_00294c1c(&frame.slot_34, 3);
      call_ptr = (void *) GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r9g_b01_00_000427d4_tmp3, frame.slot_34)->voidptr_14);
      FUN_70d5_00281b1c(&frame.slot_58, object_ptr->s32_4);
      if (call_ptr != (&frame.slot_58))
      {
        FUN_00257ad8(call_ptr, frame.slot_58);
      }
      FUN_1eba_002579ec(&frame.slot_58);
      call_ptr = (u32 *) ((GT_LOAD_P(u8, *((GT_PTR32(u8) *) (((u8 *) GT_LOAD_P(LocalView_p2r9g_b01_00_000427d4_tmp3, frame.slot_34)) + 20)))) + 4);
      FUN_70d5_00281b1c(&frame.slot_5c, object_ptr->s32_8);
      if (call_ptr != (&frame.slot_5c))
      {
        FUN_00257ad8(call_ptr, frame.slot_5c);
      }
      FUN_1eba_002579ec(&frame.slot_5c);
      data_ptr = &frame.slot_60;
      call_ptr = (u32 *) ((GT_LOAD_P(u8, *((GT_PTR32(u8) *) (((u8 *) GT_LOAD_P(LocalView_p2r9g_b01_00_000427d4_tmp3, frame.slot_34)) + 20)))) + 8);
      FUN_70d5_00281b1c(data_ptr, object_ptr->s32_c);
      if (call_ptr != data_ptr)
      {
        FUN_00257ad8(call_ptr, frame.slot_60);
      }
    }
    else
    {
      if (item_ptr != ((void *) ((__INTPTR_TYPE__) 4)))
        goto label_1;
      FUN_00294c1c(&frame.slot_34, 3);
      call_ptr = GT_LOAD_P(u32, *((GT_PTR32(u32) *) (((u8 *) GT_LOAD_P(LocalView_p2r9g_b01_00_000427d4_tmp3, frame.slot_34)) + 20)));
      FUN_70d5_00281b1c(&frame.slot_64, object_ptr->s32_4);
      if (call_ptr != (&frame.slot_64))
      {
        FUN_00257ad8(call_ptr, frame.slot_64);
      }
      FUN_1eba_002579ec(&frame.slot_64);
      call_ptr = (u32 *) ((GT_LOAD_P(u8, *((GT_PTR32(u8) *) (((u8 *) GT_LOAD_P(LocalView_p2r9g_b01_00_000427d4_tmp3, frame.slot_34)) + 20)))) + 4);
      FUN_70d5_00281b1c(&frame.slot_68, object_ptr->s32_8);
      if (call_ptr != (&frame.slot_68))
      {
        FUN_00257ad8(call_ptr, frame.slot_68);
      }
      FUN_1eba_002579ec(&frame.slot_68);
      data_ptr = &frame.slot_6c;
      call_ptr = (u32 *) ((GT_LOAD_P(u8, *((GT_PTR32(u8) *) (((u8 *) GT_LOAD_P(LocalView_p2r9g_b01_00_000427d4_tmp3, frame.slot_34)) + 20)))) + 8);
      FUN_70d5_00281b1c(data_ptr, object_ptr->s32_c);
      if (call_ptr != data_ptr)
      {
        FUN_00257ad8(call_ptr, frame.slot_6c);
      }
    }
    FUN_1eba_002579ec(data_ptr);
    object_ptr = (LocalView_p2r9g_b01_00_000427d4_ptr *) ((GT_LOAD_P(u8, *((GT_PTR32(u8) *) (((u8 *) GT_LOAD_P(LocalView_p2r9g_b01_00_000427d4_tmp3, frame.slot_30[0])) + 20)))) + 4);
    if (((void *) object_ptr) != (&frame.slot_34))
    {
      FUN_6c6e_00257ad8(object_ptr, GT_LOAD_P(LocalView_p2r9g_b01_00_000427d4_tmp3, frame.slot_34));
    }
    FUN_1eba_002579ec(&frame.slot_34);
    label_1:
    if (((void *) object) != frame.slot_30)
    {
      FUN_b3b3_00257ad8(object, GT_LOAD_P(LocalView_p2r9g_b01_00_000427d4_tmp3, frame.slot_30[0]));
    }

    FUN_1eba_002579ec(frame.slot_30);
    return;
  }
  FUN_00294674(&frame.slot_34, value4);
  FUN_000418d0(&frame.slot_70, value2);
  if (frame.slot_70 == 0)
  {
    FUN_00257b7c(gen_str_00498a90);
  }
  aux_ptr = (void *) FUN_00041798(frame.slot_70);
  FUN_002579ec(&frame.slot_70);
  object_ptr = (void *) FUN_0009010c(aux_ptr);
  temp_ptr = (s32 *) ((__INTPTR_TYPE__) (*(GT_LOAD_P(u32, *((GT_PTR32(u32) *) (((u8 *) GT_LOAD_P(LocalView_p2r9g_b01_00_000427d4_tmp3, frame.slot_34)) + 20))))));
  if (temp_ptr == 0)
  {
    FUN_00257b7c(gen_str_00498a54);
    item_ptr = 0;
  }
  else
  {
    (void) item_ptr;
  }
  item_ptr = (void *) ((__INTPTR_TYPE__) GT_LOAD_FN(Vcall_000427d4_1, GT_LOAD_P(Vtable_000427d4_ptr, *(GT_PTR32(Vtable_000427d4_ptr) *) temp_ptr)->ptr_3c)(temp_ptr));
  GT_STORE_P(object_ptr->ptr_0 , (Vtable_000427d4_ptr *) item_ptr);
  node_ptr = GT_LOAD_P(void, *((GT_PTR32(void) *) (((u8 *) GT_LOAD_P(LocalView_p2r9g_b01_00_000427d4_tmp3, frame.slot_34)) + 20)));
  if (node_ptr->s32_4 == 0)
    goto label_2;
  if (item_ptr == ((void *) ((__INTPTR_TYPE__) 2)))
  {
    label_3:
    FUN_1250_00294674(frame.slot_30, &node_ptr->s32_4);

    item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b01_00_000427d4_tmp3, frame.slot_30[0]);
  }
  else
  {
    if (((u32) ((__UINTPTR_TYPE__) item_ptr)) < 3)
    {
      if (item_ptr != ((void *) ((__INTPTR_TYPE__) 1)))
        goto label_2;
    }
    else
    {
      if (item_ptr == ((void *) ((__INTPTR_TYPE__) 3)))
        goto label_3;
      if (item_ptr != ((void *) ((__INTPTR_TYPE__) 4)))
        goto label_2;
      node_ptr = GT_LOAD_P(void, *((GT_PTR32(void) *) (((LocalView_p2r9g_b01_00_000427d4_tmp3 *) ((void *) GT_LOAD_P(LocalView_p2r9g_b01_00_000427d4_tmp3, frame.slot_34) + 0x14)))));
    }
    FUN_6c6e_00294674(frame.slot_30, &node_ptr->s32_4);
    item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b01_00_000427d4_tmp3, frame.slot_30[0]);
  }
  GT_STORE_P(frame.slot_30[0] , (void *) item_ptr);
  if (item_ptr == 0)
  {
    FUN_00257b7c(gen_str_00498b60);
  }
  if (((item_ptr->s32_18 - item_ptr->s32_14) >> 2) != 0)
  {
    temp_ptr = (s32 *) ((__INTPTR_TYPE__) (*(GT_LOAD_P(u32, *((GT_PTR32(u32) *) (((LocalView_p2r9g_b01_00_000427d4_tmp3 *) ((void *) GT_LOAD_P(LocalView_p2r9g_b01_00_000427d4_tmp3, frame.slot_30[0]) + 0x14))))))));
    if (temp_ptr == 0)
    {
      FUN_00257b7c(gen_str_00498a54);
      item_ptr = 0;
    }
    else
    {
      (void) item_ptr;
    }
    item_ptr = (void *) ((__INTPTR_TYPE__) GT_LOAD_FN(Vcall_000427d4_1, GT_LOAD_P(Vtable_000427d4_ptr, *(GT_PTR32(Vtable_000427d4_ptr) *) temp_ptr)->ptr_3c)(temp_ptr));
    GT_STORE_P(object_ptr->ptr_4 , (void *) ((void *) item_ptr));
  }
  item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b01_00_000427d4_tmp3, frame.slot_30[0]);
  if (GT_LOAD_P(LocalView_p2r9g_b01_00_000427d4_tmp3, frame.slot_30[0]) == 0)
  {
    FUN_00257b7c(gen_str_00498b60);
  }
  if (1 < ((u32) ((item_ptr->s32_18 - item_ptr->s32_14) >> 2)))
  {
    temp_ptr = GT_LOAD_P(s32, *((GT_PTR32(s32) *) ((GT_LOAD_P(u8, *((GT_PTR32(u8) *) (((LocalView_p2r9g_b01_00_000427d4_tmp3 *) ((void *) GT_LOAD_P(LocalView_p2r9g_b01_00_000427d4_tmp3, frame.slot_30[0]) + 0x14)))))) + 4)));
    if (temp_ptr == 0)
    {
      FUN_00257b7c(gen_str_00498a54);
      item_ptr = 0;
    }
    else
    {
      (void) item_ptr;
    }
    item_ptr = (void *) ((__INTPTR_TYPE__) GT_LOAD_FN(Vcall_000427d4_1, GT_LOAD_P(Vtable_000427d4_ptr, *(GT_PTR32(Vtable_000427d4_ptr) *) temp_ptr)->ptr_3c)(temp_ptr));
    GT_STORE_P(object_ptr->ptr_8 , (void *) ((void *) item_ptr));
  }
  item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b01_00_000427d4_tmp3, frame.slot_30[0]);
  if (GT_LOAD_P(LocalView_p2r9g_b01_00_000427d4_tmp3, frame.slot_30[0]) == 0)
  {
    FUN_00257b7c(gen_str_00498b60);
    node_ptr = 0;
  }
  else
  {
    node_ptr = GT_LOAD_P(void, *((GT_PTR32(void) *) (((LocalView_p2r9g_b01_00_000427d4_tmp3 *) ((void *) GT_LOAD_P(LocalView_p2r9g_b01_00_000427d4_tmp3, frame.slot_30[0]) + 0x14)))));
  }
  if (2 < ((u32) ((((u8 *) GT_LOAD_P(void, item_ptr->voidptr_18)) - ((u8 *) node_ptr)) >> 2)))
  {
    temp_ptr = GT_LOAD_P(s32, *((GT_PTR32(s32) *) ((GT_LOAD_P(u8, *((GT_PTR32(u8) *) (((LocalView_p2r9g_b01_00_000427d4_tmp3 *) ((void *) GT_LOAD_P(LocalView_p2r9g_b01_00_000427d4_tmp3, frame.slot_30[0]) + 0x14)))))) + 8)));
    if (temp_ptr == 0)
    {
      FUN_00257b7c(gen_str_00498a54);
      item_ptr = 0;
    }
    else
    {
      (void) item_ptr;
    }
    item_ptr = (void *) ((__INTPTR_TYPE__) GT_LOAD_FN(Vcall_000427d4_1, GT_LOAD_P(Vtable_000427d4_ptr, *(GT_PTR32(Vtable_000427d4_ptr) *) temp_ptr)->ptr_3c)(temp_ptr));
    GT_STORE_P(object_ptr->ptr_c , (void *) ((void *) item_ptr));
  }
  FUN_1eba_002579ec(frame.slot_30);
  label_2:
  FUN_73c9_002579ec(&frame.slot_34);

  return;
}
