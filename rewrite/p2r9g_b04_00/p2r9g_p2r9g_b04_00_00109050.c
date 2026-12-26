/* GT PSP EBOOT 0x00109050 - leaf helper */
#include "p2r9g_b04_00.h"
void p2r9g_p2r9g_b04_00_00109050(Arg0Object_bb6459 *object)
{
  Frame_00109050 frame;
  void *aux_ptr;
  void *cursor;
  LocalView_p2r9g_b04_00_00109050_ptr *object_ptr;
  LocalView_p2r9g_b04_00_00109050_ptr2 *item_ptr;
  u32 result;
  u32 call_result;
  u32 out_value;
  u32 status_value;
  void *temp_ptr;
  void *call_ptr;
  s32 state;
  call_ptr = (void *) FUN_0035e344(8);
  FUN_002eeecc(call_ptr, 0, 0);
  GT_STORE_P(object->ptr_0 , (void *) call_ptr);
  if ((gen_u8_005729e8 == '\0') && ((state = FUN_0036041c(gen_arrs8_005729e8), state != 0)))
  {
    GT_STORE_P(gen_ptr_005729f0 , (void *) gen_tbl_004c16d8);
    FUN_00360494(gen_arru8_005729e8);
  }
  GT_STORE_P(object->ptr_4 , (void *) gen_arru8_005729f0);
  object->u32_8 = 0;
  object->u32_c = 0;
  call_ptr = (void *) FUN_0035e344(0xc);
  FUN_002edfc0(call_ptr);
  GT_STORE_P(object->ptr_10 , (void *) call_ptr);
  if ((gen_u8_005729e0 == '\0') && ((state = FUN_0036041c(gen_arrs8_005729e0), state != 0)))
  {
    GT_STORE_P(gen_ptr_005729f4 , (void *) gen_tbl_004c1708);
    FUN_00360494(gen_arru8_005729e0);
  }
  GT_STORE_P(object->ptr_14 , (void *) gen_arru8_005729f4);
  object->u32_18 = 0;
  object->u32_1c = 0;
  call_ptr = (void *) FUN_0035e344(0xc);
  FUN_002edfc0(call_ptr);
  GT_STORE_P(object->ptr_20 , (void *) call_ptr);
  if ((gen_u8_005729e0 == '\0') && ((state = FUN_0036041c(gen_arrs8_005729e0), state != 0)))
  {
    GT_STORE_P(gen_ptr_005729f4 , (void *) gen_tbl_004c1708);
    FUN_00360494(gen_arru8_005729e0);
  }
  GT_STORE_P(object->ptr_24 , (void *) gen_arru8_005729f4);
  call_ptr = (void *) FUN_0035e344(0xc);
  FUN_002edfc0(call_ptr);
  GT_STORE_P(object->ptr_28 , (void *) call_ptr);
  if (gen_u8_005729e0 == '\0')
  {
    state = FUN_0036041c(gen_arrs8_005729e0);
    if (state != 0)
    {
      GT_STORE_P(gen_ptr_005729f4 , (void *) gen_tbl_004c1708);
      FUN_00360494(gen_arru8_005729e0);
      goto label_1;
    }
    aux_ptr = (void *) GT_LOAD_P(void, object->voidptr_10);
  }
  else
  {
    label_1:
    aux_ptr = (void *) GT_LOAD_P(void, object->voidptr_10);

  }
  GT_STORE_P(object->ptr_2c , (void *) gen_arru8_005729f4);
  object->u32_e8 = 2;
  object->u32_30 = 0;
  object->u32_34 = 0;
  object->u32_5c = 0;
  object->u32_e0 = 0;
  object->u8_e4 = 0;
  object->f32_ec = GenBitsF32((u32) 0x3f800000);
  object->u32_fc = 0;
  object->u32_100 = 0;
  FUN_002ed1a0(aux_ptr, gen_str_0049d744);
  aux_ptr = (void *) GT_LOAD_P(void, object->voidptr_10);
  object_ptr = (void *) FUN_0035e344(0x24);
  object_ptr->u32_c = 0;
  object_ptr->u32_8 = 0;
  GT_STORE_P(object_ptr->ptr_0 , (void *) gen_tbl_004d3080);
  object_ptr->u32_1c = 0x3f800000;
  object_ptr->u8_20 = 1;
  object_ptr->u32_4 = 0;
  object_ptr->u8_14 = 0;
  object_ptr->u8_15 = 0;
  object_ptr->u32_18 = 0;
  FUN_003d7484(frame.slot_40, object_ptr);
  FUN_003d72c0(frame.slot_38, frame.slot_40);
  FUN_002ed88c(aux_ptr, frame.slot_38, 0x20, 0, 1, 1);
  if (GT_LOAD_P(LocalView_p2r9g_b04_00_00109050_obj1, frame.slot_34) == 0)
  {
    label_2:
    item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b04_00_00109050_ptr2, frame.slot_3c);

  }
  else
  {
    cursor = (void *) GT_LOAD_P(void, ((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9g_b04_00_00109050_obj1, frame.slot_34))[1]);
    GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9g_b04_00_00109050_obj1, frame.slot_34))[1], (void *) (cursor + (-1)));
    if (cursor == ((void *) ((__INTPTR_TYPE__) 1)))
    {
      GT_LOAD_FN(Vcall_00109050_1, GT_LOAD_P(Vtable_00109050_obj1, GT_LOAD_P(LocalView_p2r9g_b04_00_00109050_obj1, frame.slot_34)->ptr_0)->ptr_8)(GT_LOAD_P(LocalView_p2r9g_b04_00_00109050_obj1, frame.slot_34));
      cursor = (void *) GT_LOAD_P(void, ((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9g_b04_00_00109050_obj1, frame.slot_34))[2]);
      GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9g_b04_00_00109050_obj1, frame.slot_34))[2], (void *) (cursor + (-1)));
      if (cursor == ((void *) ((__INTPTR_TYPE__) 1)))
      {
        GT_LOAD_FN(Vcall_00109050_1, GT_LOAD_P(Vtable_00109050_obj1, GT_LOAD_P(LocalView_p2r9g_b04_00_00109050_obj1, frame.slot_34)->ptr_0)->ptr_c)(GT_LOAD_P(LocalView_p2r9g_b04_00_00109050_obj1, frame.slot_34));
        goto label_2;
      }
      item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b04_00_00109050_ptr2, frame.slot_3c);
    }
    else
    {
      item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b04_00_00109050_ptr2, frame.slot_3c);
    }
  }
  if ((item_ptr != 0) && ((cursor = (void *) GT_LOAD_P(void, item_ptr->voidptr_4), GT_STORE_P(item_ptr->ptr_4 , (void *) (cursor + (-1))), cursor == ((void *) ((__INTPTR_TYPE__) 1)))))
  {
    GT_LOAD_FN(Vcall_00109050_1, GT_LOAD_P(Vtable_00109050_ptr2, item_ptr->ptr_0)->ptr_8)(item_ptr);
    cursor = (void *) GT_LOAD_P(void, item_ptr->voidptr_8);
    GT_STORE_P(item_ptr->ptr_8 , (void *) (cursor + (-1)));
    if (cursor == ((void *) ((__INTPTR_TYPE__) 1)))
    {
      GT_LOAD_FN(Vcall_00109050_1, GT_LOAD_P(Vtable_00109050_ptr2, item_ptr->ptr_0)->ptr_c)(item_ptr);
    }
  }
  result = object->u32_10;
  call_ptr = (void *) FUN_0035e344(0x18);
  FUN_003d72f4(call_ptr, 0, 0);
  FUN_003d73c0(frame.slot_50, call_ptr);
  FUN_003d72c0(frame.slot_48, frame.slot_50);
  FUN_bc9b_002ed88c(result, frame.slot_48, 8, 0, 1, 1);
  if (GT_LOAD_P(LocalView_p2r9g_b04_00_00109050_obj2, frame.slot_44) == 0)
  {
    label_3:
    item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b04_00_00109050_ptr2, frame.slot_4c);

  }
  else
  {
    cursor = (void *) GT_LOAD_P(void, ((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9g_b04_00_00109050_obj2, frame.slot_44))[1]);
    GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9g_b04_00_00109050_obj2, frame.slot_44))[1], (void *) (cursor + (-1)));
    if (cursor == ((void *) ((__INTPTR_TYPE__) 1)))
    {
      GT_LOAD_FN(Vcall_00109050_1, GT_LOAD_P(Vtable_00109050_obj2, GT_LOAD_P(LocalView_p2r9g_b04_00_00109050_obj2, frame.slot_44)->ptr_0)->ptr_8)(GT_LOAD_P(LocalView_p2r9g_b04_00_00109050_obj2, frame.slot_44));
      cursor = (void *) GT_LOAD_P(void, ((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9g_b04_00_00109050_obj2, frame.slot_44))[2]);
      GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9g_b04_00_00109050_obj2, frame.slot_44))[2], (void *) (cursor + (-1)));
      if (cursor == ((void *) ((__INTPTR_TYPE__) 1)))
      {
        GT_LOAD_FN(Vcall_00109050_1, GT_LOAD_P(Vtable_00109050_obj2, GT_LOAD_P(LocalView_p2r9g_b04_00_00109050_obj2, frame.slot_44)->ptr_0)->ptr_c)(GT_LOAD_P(LocalView_p2r9g_b04_00_00109050_obj2, frame.slot_44));
        goto label_3;
      }
      item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b04_00_00109050_ptr2, frame.slot_4c);
    }
    else
    {
      item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b04_00_00109050_ptr2, frame.slot_4c);
    }
  }
  if (item_ptr == 0)
  {
    label_4:
    aux_ptr = (void *) GT_LOAD_P(void, object->voidptr_10);

  }
  else
  {
    cursor = (void *) GT_LOAD_P(void, item_ptr->voidptr_4);
    GT_STORE_P(item_ptr->ptr_4 , (void *) (cursor + (-1)));
    if (cursor == ((void *) ((__INTPTR_TYPE__) 1)))
    {
      GT_LOAD_FN(Vcall_00109050_1, GT_LOAD_P(Vtable_00109050_ptr2, item_ptr->ptr_0)->ptr_8)(item_ptr);
      cursor = (void *) GT_LOAD_P(void, item_ptr->voidptr_8);
      GT_STORE_P(item_ptr->ptr_8 , (void *) (cursor + (-1)));
      if (cursor == ((void *) ((__INTPTR_TYPE__) 1)))
      {
        GT_LOAD_FN(Vcall_00109050_1, GT_LOAD_P(Vtable_00109050_ptr2, item_ptr->ptr_0)->ptr_c)(item_ptr);
        goto label_4;
      }
      aux_ptr = (void *) GT_LOAD_P(void, object->voidptr_10);
    }
    else
    {
      aux_ptr = (void *) GT_LOAD_P(void, object->voidptr_10);
    }
  }
  FUN_002ed2b0(aux_ptr, 0);
  FUN_650c_002ed1a0(object->u32_20, gen_str_0049d74c);
  aux_ptr = (void *) GT_LOAD_P(void, object->voidptr_20);
  object_ptr = (void *) FUN_0035e344(0x24);
  object_ptr->u32_c = 0;
  object_ptr->u32_8 = 0;
  GT_STORE_P(object_ptr->ptr_0 , (void *) gen_tbl_004d3080);
  object_ptr->u32_1c = 0x3f800000;
  object_ptr->u8_20 = 1;
  object_ptr->u32_4 = 0;
  object_ptr->u8_14 = 0;
  object_ptr->u8_15 = 0;
  object_ptr->u32_18 = 0;
  FUN_003d7484(frame.slot_60, object_ptr);
  FUN_003d72c0(frame.slot_58, frame.slot_60);
  FUN_002ed88c(aux_ptr, frame.slot_58, 0x20, 0, 1, 1);
  if (GT_LOAD_P(LocalView_p2r9g_b04_00_00109050_obj3, frame.slot_54) == 0)
  {
    label_5:
    item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b04_00_00109050_ptr2, frame.slot_5c);

  }
  else
  {
    cursor = (void *) GT_LOAD_P(void, ((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9g_b04_00_00109050_obj3, frame.slot_54))[1]);
    GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9g_b04_00_00109050_obj3, frame.slot_54))[1], (void *) (cursor + (-1)));
    if (cursor == ((void *) ((__INTPTR_TYPE__) 1)))
    {
      GT_LOAD_FN(Vcall_00109050_1, GT_LOAD_P(Vtable_00109050_obj3, GT_LOAD_P(LocalView_p2r9g_b04_00_00109050_obj3, frame.slot_54)->ptr_0)->ptr_8)(GT_LOAD_P(LocalView_p2r9g_b04_00_00109050_obj3, frame.slot_54));
      cursor = (void *) GT_LOAD_P(void, ((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9g_b04_00_00109050_obj3, frame.slot_54))[2]);
      GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9g_b04_00_00109050_obj3, frame.slot_54))[2], (void *) ((void *) (cursor + (-1))));
      if (cursor == ((void *) ((__INTPTR_TYPE__) 1)))
      {
        GT_LOAD_FN(Vcall_00109050_1, GT_LOAD_P(Vtable_00109050_obj3, ((LocalView_p2r9g_b04_00_00109050_obj3 *) GT_LOAD_P(LocalView_p2r9g_b04_00_00109050_obj3, frame.slot_54))->ptr_0)->ptr_c)(GT_LOAD_P(LocalView_p2r9g_b04_00_00109050_obj3, frame.slot_54));
        goto label_5;
      }
      item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b04_00_00109050_ptr2, frame.slot_5c);
    }
    else
    {
      item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b04_00_00109050_ptr2, frame.slot_5c);
    }
  }
  if ((item_ptr != 0) && ((cursor = (void *) GT_LOAD_P(void, item_ptr->voidptr_4), GT_STORE_P(item_ptr->ptr_4 , (void *) (cursor + (-1))), cursor == ((void *) ((__INTPTR_TYPE__) 1)))))
  {
    GT_LOAD_FN(Vcall_00109050_1, GT_LOAD_P(Vtable_00109050_ptr2, item_ptr->ptr_0)->ptr_8)(item_ptr);
    cursor = (void *) GT_LOAD_P(void, item_ptr->voidptr_8);
    GT_STORE_P(item_ptr->ptr_8 , (void *) (cursor + (-1)));
    if (cursor == ((void *) ((__INTPTR_TYPE__) 1)))
    {
      GT_LOAD_FN(Vcall_00109050_1, GT_LOAD_P(Vtable_00109050_ptr2, item_ptr->ptr_0)->ptr_c)(item_ptr);
    }
  }
  aux_ptr = (void *) GT_LOAD_P(void, object->voidptr_20);
  object_ptr = (void *) FUN_0035e344(0x28);
  object_ptr->u32_c = 0;
  object_ptr->u32_8 = 0;
  object_ptr->u32_1c = 0x3f800000;
  object_ptr->u32_20 = 0x41c80000;
  GT_STORE_P(object_ptr->ptr_0 , (void *) gen_tbl_004d3068);
  object_ptr->u32_4 = 0;
  object_ptr->u8_14 = 0;
  object_ptr->u8_15 = 0;
  object_ptr->u32_18 = 0;
  object_ptr->u8_24 = 0;
  GT_STORE_P(frame.slot_70 , (void *) object_ptr);
  GT_STORE_P(frame.slot_6c , (void *) FUN_0035e344(0x10));
  GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9g_b04_00_00109050_ptr2, frame.slot_6c))[1], (void *) ((void *) ((LocalView_p2r9g_b04_00_00109050_ptr2 *) ((__INTPTR_TYPE__) 1))));
  GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9g_b04_00_00109050_ptr2, frame.slot_6c))[2], (void *) ((void *) ((LocalView_p2r9g_b04_00_00109050_ptr2 *) ((__INTPTR_TYPE__) 1))));
  GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9g_b04_00_00109050_ptr2, frame.slot_6c))[3], (void *) ((void *) ((LocalView_p2r9g_b04_00_00109050_ptr2 *) ((__INTPTR_TYPE__) ((s32) ((__INTPTR_TYPE__) object_ptr))))));
  GT_STORE_P(GT_LOAD_P(LocalView_p2r9g_b04_00_00109050_ptr2, frame.slot_6c)->ptr_0 , (Vtable_00109050_ptr2 *) gen_tbl_004c1750);
  FUN_0038a380(&frame.slot_6c, object_ptr, object_ptr);
  FUN_003d72c0(frame.slot_68, &frame.slot_70);
  FUN_002ed88c(aux_ptr, frame.slot_68, 0x20000, 1, 1, 1);
  if ((GT_LOAD_P(LocalView_p2r9g_b04_00_00109050_obj4, frame.slot_64) != 0) && ((cursor = (void *) ((__INTPTR_TYPE__) ((u32 *) GT_LOAD_P(LocalView_p2r9g_b04_00_00109050_obj4, frame.slot_64))[1]), GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9g_b04_00_00109050_obj4, frame.slot_64))[1], (void *) ((void *) ((void *) (cursor + (-1))))), cursor == ((void *) ((__INTPTR_TYPE__) 1)))))
  {
    GT_LOAD_FN(Vcall_00109050_1, GT_LOAD_P(Vtable_00109050_obj4, ((LocalView_p2r9g_b04_00_00109050_obj4 *) GT_LOAD_P(LocalView_p2r9g_b04_00_00109050_obj4, frame.slot_64))->ptr_0)->ptr_8)(GT_LOAD_P(LocalView_p2r9g_b04_00_00109050_obj4, frame.slot_64));
    cursor = (void *) ((__INTPTR_TYPE__) ((u32 *) GT_LOAD_P(LocalView_p2r9g_b04_00_00109050_obj4, frame.slot_64))[2]);
    GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9g_b04_00_00109050_obj4, frame.slot_64))[2], (void *) ((void *) ((void *) (cursor + (-1)))));
    if (cursor == ((void *) ((__INTPTR_TYPE__) 1)))
    {
      GT_LOAD_FN(Vcall_00109050_1, GT_LOAD_P(Vtable_00109050_obj4, ((LocalView_p2r9g_b04_00_00109050_obj4 *) GT_LOAD_P(LocalView_p2r9g_b04_00_00109050_obj4, frame.slot_64))->ptr_0)->ptr_c)(GT_LOAD_P(LocalView_p2r9g_b04_00_00109050_obj4, frame.slot_64));
    }
  }
  item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b04_00_00109050_ptr2, frame.slot_6c);
  if ((GT_LOAD_P(LocalView_p2r9g_b04_00_00109050_ptr2, frame.slot_6c) != 0) && ((cursor = (void *) ((__INTPTR_TYPE__) ((u32 *) GT_LOAD_P(LocalView_p2r9g_b04_00_00109050_ptr2, frame.slot_6c))[1]), GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9g_b04_00_00109050_ptr2, frame.slot_6c))[1], (void *) ((void *) ((void *) (cursor + (-1))))), cursor == ((void *) ((__INTPTR_TYPE__) 1)))))
  {
    GT_LOAD_FN(Vcall_00109050_1, GT_LOAD_P(Vtable_00109050_obj5, ((LocalView_p2r9g_b04_00_00109050_obj5 *) GT_LOAD_P(LocalView_p2r9g_b04_00_00109050_ptr2, frame.slot_6c))->ptr_0)->ptr_8)(GT_LOAD_P(LocalView_p2r9g_b04_00_00109050_ptr2, frame.slot_6c));
    cursor = (void *) GT_LOAD_P(void, item_ptr->voidptr_8);
    GT_STORE_P(item_ptr->ptr_8 , (void *) (cursor + (-1)));
    if (cursor == ((void *) ((__INTPTR_TYPE__) 1)))
    {
      GT_LOAD_FN(Vcall_00109050_1, GT_LOAD_P(Vtable_00109050_ptr2, item_ptr->ptr_0)->ptr_c)(item_ptr);
    }
  }
  aux_ptr = (void *) GT_LOAD_P(void, object->voidptr_20);
  object_ptr = (void *) FUN_0035e344(0x28);
  object_ptr->u32_c = 0;
  object_ptr->u32_8 = 0;
  object_ptr->u32_18 = 0xbb160000;
  object_ptr->u32_1c = 0x3f7fff00;
  object_ptr->u32_20 = 0x41c80000;
  GT_STORE_P(object_ptr->ptr_0 , (void *) gen_tbl_004d3068);
  object_ptr->u8_24 = 1;
  object_ptr->u32_4 = 0;
  object_ptr->u8_14 = 0;
  object_ptr->u8_15 = 0;
  GT_STORE_P(frame.slot_80 , (void *) object_ptr);
  GT_STORE_P(frame.slot_7c , (void *) FUN_0035e344(0x10));
  GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9g_b04_00_00109050_ptr2, frame.slot_7c))[1], (void *) ((void *) ((LocalView_p2r9g_b04_00_00109050_ptr2 *) ((__INTPTR_TYPE__) 1))));
  GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9g_b04_00_00109050_ptr2, frame.slot_7c))[2], (void *) ((void *) ((LocalView_p2r9g_b04_00_00109050_ptr2 *) ((__INTPTR_TYPE__) 1))));
  GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9g_b04_00_00109050_ptr2, frame.slot_7c))[3], (void *) ((void *) ((LocalView_p2r9g_b04_00_00109050_ptr2 *) ((__INTPTR_TYPE__) ((s32) ((__INTPTR_TYPE__) object_ptr))))));
  GT_STORE_P(GT_LOAD_P(LocalView_p2r9g_b04_00_00109050_ptr2, frame.slot_7c)->ptr_0 , (Vtable_00109050_ptr2 *) gen_tbl_004c1750);
  FUN_0038a380(&frame.slot_7c, object_ptr, object_ptr);
  FUN_003d72c0(frame.slot_78, &frame.slot_80);
  FUN_002ed88c(aux_ptr, frame.slot_78, 0x40000, 2, 0, 0);
  if ((GT_LOAD_P(LocalView_p2r9g_b04_00_00109050_obj6, frame.slot_74) != 0) && ((cursor = (void *) ((__INTPTR_TYPE__) ((u32 *) GT_LOAD_P(LocalView_p2r9g_b04_00_00109050_obj6, frame.slot_74))[1]), GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9g_b04_00_00109050_obj6, frame.slot_74))[1], (void *) ((void *) ((void *) (cursor + (-1))))), cursor == ((void *) ((__INTPTR_TYPE__) 1)))))
  {
    GT_LOAD_FN(Vcall_00109050_1, GT_LOAD_P(Vtable_00109050_obj6, ((LocalView_p2r9g_b04_00_00109050_obj6 *) GT_LOAD_P(LocalView_p2r9g_b04_00_00109050_obj6, frame.slot_74))->ptr_0)->ptr_8)(GT_LOAD_P(LocalView_p2r9g_b04_00_00109050_obj6, frame.slot_74));
    cursor = (void *) ((__INTPTR_TYPE__) ((u32 *) GT_LOAD_P(LocalView_p2r9g_b04_00_00109050_obj6, frame.slot_74))[2]);
    GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9g_b04_00_00109050_obj6, frame.slot_74))[2], (void *) ((void *) ((void *) (cursor + (-1)))));
    if (cursor == ((void *) ((__INTPTR_TYPE__) 1)))
    {
      GT_LOAD_FN(Vcall_00109050_1, GT_LOAD_P(Vtable_00109050_obj6, ((LocalView_p2r9g_b04_00_00109050_obj6 *) GT_LOAD_P(LocalView_p2r9g_b04_00_00109050_obj6, frame.slot_74))->ptr_0)->ptr_c)(GT_LOAD_P(LocalView_p2r9g_b04_00_00109050_obj6, frame.slot_74));
    }
  }
  item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b04_00_00109050_ptr2, frame.slot_7c);
  if ((GT_LOAD_P(LocalView_p2r9g_b04_00_00109050_ptr2, frame.slot_7c) != 0) && ((cursor = (void *) ((__INTPTR_TYPE__) ((u32 *) GT_LOAD_P(LocalView_p2r9g_b04_00_00109050_ptr2, frame.slot_7c))[1]), GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9g_b04_00_00109050_ptr2, frame.slot_7c))[1], (void *) ((void *) ((void *) (cursor + (-1))))), cursor == ((void *) ((__INTPTR_TYPE__) 1)))))
  {
    GT_LOAD_FN(Vcall_00109050_1, GT_LOAD_P(Vtable_00109050_obj7, ((LocalView_p2r9g_b04_00_00109050_obj7 *) GT_LOAD_P(LocalView_p2r9g_b04_00_00109050_ptr2, frame.slot_7c))->ptr_0)->ptr_8)(GT_LOAD_P(LocalView_p2r9g_b04_00_00109050_ptr2, frame.slot_7c));
    cursor = (void *) GT_LOAD_P(void, item_ptr->voidptr_8);
    GT_STORE_P(item_ptr->ptr_8 , (void *) (cursor + (-1)));
    if (cursor == ((void *) ((__INTPTR_TYPE__) 1)))
    {
      GT_LOAD_FN(Vcall_00109050_1, GT_LOAD_P(Vtable_00109050_ptr2, item_ptr->ptr_0)->ptr_c)(item_ptr);
    }
  }
  call_result = object->u32_20;
  call_ptr = (void *) FUN_0035e344(0x18);
  FUN_003d72f4(call_ptr, 0, 0);
  FUN_003d73c0(frame.slot_90, call_ptr);
  FUN_003d72c0(frame.slot_88, frame.slot_90);
  FUN_002edb78(call_result, frame.slot_88, 0x800, 1, 1);
  if (GT_LOAD_P(LocalView_p2r9g_b04_00_00109050_obj8, frame.slot_84) == 0)
  {
    label_6:
    item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b04_00_00109050_ptr2, frame.slot_8c);

  }
  else
  {
    cursor = (void *) ((__INTPTR_TYPE__) ((u32 *) GT_LOAD_P(LocalView_p2r9g_b04_00_00109050_obj8, frame.slot_84))[1]);
    GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9g_b04_00_00109050_obj8, frame.slot_84))[1], (void *) ((void *) ((void *) (cursor + (-1)))));
    if (cursor == ((void *) ((__INTPTR_TYPE__) 1)))
    {
      GT_LOAD_FN(Vcall_00109050_1, GT_LOAD_P(Vtable_00109050_obj8, ((LocalView_p2r9g_b04_00_00109050_obj8 *) GT_LOAD_P(LocalView_p2r9g_b04_00_00109050_obj8, frame.slot_84))->ptr_0)->ptr_8)(GT_LOAD_P(LocalView_p2r9g_b04_00_00109050_obj8, frame.slot_84));
      cursor = (void *) ((__INTPTR_TYPE__) ((u32 *) GT_LOAD_P(LocalView_p2r9g_b04_00_00109050_obj8, frame.slot_84))[2]);
      GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9g_b04_00_00109050_obj8, frame.slot_84))[2], (void *) ((void *) ((void *) (cursor + (-1)))));
      if (cursor == ((void *) ((__INTPTR_TYPE__) 1)))
      {
        GT_LOAD_FN(Vcall_00109050_1, GT_LOAD_P(Vtable_00109050_obj8, ((LocalView_p2r9g_b04_00_00109050_obj8 *) GT_LOAD_P(LocalView_p2r9g_b04_00_00109050_obj8, frame.slot_84))->ptr_0)->ptr_c)(GT_LOAD_P(LocalView_p2r9g_b04_00_00109050_obj8, frame.slot_84));
        goto label_6;
      }
      item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b04_00_00109050_ptr2, frame.slot_8c);
    }
    else
    {
      item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b04_00_00109050_ptr2, frame.slot_8c);
    }
  }
  if ((item_ptr != 0) && ((cursor = (void *) GT_LOAD_P(void, item_ptr->voidptr_4), GT_STORE_P(item_ptr->ptr_4 , (void *) (cursor + (-1))), cursor == ((void *) ((__INTPTR_TYPE__) 1)))))
  {
    GT_LOAD_FN(Vcall_00109050_1, GT_LOAD_P(Vtable_00109050_ptr2, item_ptr->ptr_0)->ptr_8)(item_ptr);
    cursor = (void *) GT_LOAD_P(void, item_ptr->voidptr_8);
    GT_STORE_P(item_ptr->ptr_8 , (void *) (cursor + (-1)));
    if (cursor == ((void *) ((__INTPTR_TYPE__) 1)))
    {
      GT_LOAD_FN(Vcall_00109050_1, GT_LOAD_P(Vtable_00109050_ptr2, item_ptr->ptr_0)->ptr_c)(item_ptr);
    }
  }
  out_value = object->u32_20;
  call_ptr = (void *) FUN_0035e344(0x18);
  FUN_003d72f4(call_ptr, 0, 0);
  FUN_003d73c0(frame.slot_a0, call_ptr);
  FUN_003d72c0(frame.slot_98, frame.slot_a0);
  FUN_bc9b_002ed88c(out_value, frame.slot_98, 8, 1, 1, 1);
  if (GT_LOAD_P(LocalView_p2r9g_b04_00_00109050_obj9, frame.slot_94) == 0)
  {
    label_7:
    item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b04_00_00109050_ptr2, frame.slot_9c);

  }
  else
  {
    cursor = (void *) ((__INTPTR_TYPE__) ((u32 *) GT_LOAD_P(LocalView_p2r9g_b04_00_00109050_obj9, frame.slot_94))[1]);
    GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9g_b04_00_00109050_obj9, frame.slot_94))[1], (void *) ((void *) ((void *) (cursor + (-1)))));
    if (cursor == ((void *) ((__INTPTR_TYPE__) 1)))
    {
      GT_LOAD_FN(Vcall_00109050_1, GT_LOAD_P(Vtable_00109050_obj9, ((LocalView_p2r9g_b04_00_00109050_obj9 *) GT_LOAD_P(LocalView_p2r9g_b04_00_00109050_obj9, frame.slot_94))->ptr_0)->ptr_8)(GT_LOAD_P(LocalView_p2r9g_b04_00_00109050_obj9, frame.slot_94));
      cursor = (void *) ((__INTPTR_TYPE__) ((u32 *) GT_LOAD_P(LocalView_p2r9g_b04_00_00109050_obj9, frame.slot_94))[2]);
      GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9g_b04_00_00109050_obj9, frame.slot_94))[2], (void *) ((void *) ((void *) (cursor + (-1)))));
      if (cursor == ((void *) ((__INTPTR_TYPE__) 1)))
      {
        GT_LOAD_FN(Vcall_00109050_1, GT_LOAD_P(Vtable_00109050_obj9, ((LocalView_p2r9g_b04_00_00109050_obj9 *) GT_LOAD_P(LocalView_p2r9g_b04_00_00109050_obj9, frame.slot_94))->ptr_0)->ptr_c)(GT_LOAD_P(LocalView_p2r9g_b04_00_00109050_obj9, frame.slot_94));
        goto label_7;
      }
      item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b04_00_00109050_ptr2, frame.slot_9c);
    }
    else
    {
      item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b04_00_00109050_ptr2, frame.slot_9c);
    }
  }
  if ((item_ptr != 0) && ((cursor = (void *) GT_LOAD_P(void, item_ptr->voidptr_4), GT_STORE_P(item_ptr->ptr_4 , (void *) (cursor + (-1))), cursor == ((void *) ((__INTPTR_TYPE__) 1)))))
  {
    GT_LOAD_FN(Vcall_00109050_1, GT_LOAD_P(Vtable_00109050_ptr2, item_ptr->ptr_0)->ptr_8)(item_ptr);
    cursor = (void *) GT_LOAD_P(void, item_ptr->voidptr_8);
    GT_STORE_P(item_ptr->ptr_8 , (void *) (cursor + (-1)));
    if (cursor == ((void *) ((__INTPTR_TYPE__) 1)))
    {
      GT_LOAD_FN(Vcall_00109050_1, GT_LOAD_P(Vtable_00109050_ptr2, item_ptr->ptr_0)->ptr_c)(item_ptr);
    }
  }
  aux_ptr = (void *) GT_LOAD_P(void, object->voidptr_20);
  object_ptr = (void *) FUN_0035e344(0x20);
  object_ptr->u32_c = 0;
  object_ptr->u32_8 = 0;
  object_ptr->u32_4 = 0;
  object_ptr->u32_18 = 0xbb160000;
  object_ptr->u32_1c = 0x3f7fff00;
  GT_STORE_P(object_ptr->ptr_0 , (void *) gen_tbl_004d3098);
  object_ptr->u8_14 = 0;
  object_ptr->u8_15 = 0;
  GT_STORE_P(frame.slot_b0 , (void *) object_ptr);
  GT_STORE_P(frame.slot_ac , (void *) FUN_0035e344(0x10));
  GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9g_b04_00_00109050_ptr2, frame.slot_ac))[1], (void *) ((void *) ((LocalView_p2r9g_b04_00_00109050_ptr2 *) ((__INTPTR_TYPE__) 1))));
  GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9g_b04_00_00109050_ptr2, frame.slot_ac))[2], (void *) ((void *) ((LocalView_p2r9g_b04_00_00109050_ptr2 *) ((__INTPTR_TYPE__) 1))));
  GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9g_b04_00_00109050_ptr2, frame.slot_ac))[3], (void *) ((void *) ((LocalView_p2r9g_b04_00_00109050_ptr2 *) ((__INTPTR_TYPE__) ((s32) ((__INTPTR_TYPE__) object_ptr))))));
  GT_STORE_P(GT_LOAD_P(LocalView_p2r9g_b04_00_00109050_ptr2, frame.slot_ac)->ptr_0 , (Vtable_00109050_ptr2 *) gen_tbl_004c1768);
  FUN_0038a380(&frame.slot_ac, object_ptr, object_ptr);
  FUN_003d72c0(frame.slot_a8, &frame.slot_b0);
  FUN_002ed88c(aux_ptr, frame.slot_a8, 1, 2, 0, 0);
  if ((GT_LOAD_P(LocalView_p2r9g_b04_00_00109050_obj10, frame.slot_a4) != 0) && ((cursor = (void *) ((__INTPTR_TYPE__) ((u32 *) GT_LOAD_P(LocalView_p2r9g_b04_00_00109050_obj10, frame.slot_a4))[1]), GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9g_b04_00_00109050_obj10, frame.slot_a4))[1], (void *) ((void *) ((void *) (cursor + (-1))))), cursor == ((void *) ((__INTPTR_TYPE__) 1)))))
  {
    GT_LOAD_FN(Vcall_00109050_1, GT_LOAD_P(Vtable_00109050_obj10, ((LocalView_p2r9g_b04_00_00109050_obj10 *) GT_LOAD_P(LocalView_p2r9g_b04_00_00109050_obj10, frame.slot_a4))->ptr_0)->ptr_8)(GT_LOAD_P(LocalView_p2r9g_b04_00_00109050_obj10, frame.slot_a4));
    cursor = (void *) ((__INTPTR_TYPE__) ((u32 *) GT_LOAD_P(LocalView_p2r9g_b04_00_00109050_obj10, frame.slot_a4))[2]);
    GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9g_b04_00_00109050_obj10, frame.slot_a4))[2], (void *) ((void *) ((void *) (cursor + (-1)))));
    if (cursor == ((void *) ((__INTPTR_TYPE__) 1)))
    {
      GT_LOAD_FN(Vcall_00109050_1, GT_LOAD_P(Vtable_00109050_obj10, ((LocalView_p2r9g_b04_00_00109050_obj10 *) GT_LOAD_P(LocalView_p2r9g_b04_00_00109050_obj10, frame.slot_a4))->ptr_0)->ptr_c)(GT_LOAD_P(LocalView_p2r9g_b04_00_00109050_obj10, frame.slot_a4));
    }
  }
  item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b04_00_00109050_ptr2, frame.slot_ac);
  if ((GT_LOAD_P(LocalView_p2r9g_b04_00_00109050_ptr2, frame.slot_ac) != 0) && ((cursor = (void *) ((__INTPTR_TYPE__) ((u32 *) GT_LOAD_P(LocalView_p2r9g_b04_00_00109050_ptr2, frame.slot_ac))[1]), GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9g_b04_00_00109050_ptr2, frame.slot_ac))[1], (void *) ((void *) ((void *) (cursor + (-1))))), cursor == ((void *) ((__INTPTR_TYPE__) 1)))))
  {
    GT_LOAD_FN(Vcall_00109050_1, GT_LOAD_P(Vtable_00109050_obj11, ((LocalView_p2r9g_b04_00_00109050_obj11 *) GT_LOAD_P(LocalView_p2r9g_b04_00_00109050_ptr2, frame.slot_ac))->ptr_0)->ptr_8)(GT_LOAD_P(LocalView_p2r9g_b04_00_00109050_ptr2, frame.slot_ac));
    cursor = (void *) GT_LOAD_P(void, item_ptr->voidptr_8);
    GT_STORE_P(item_ptr->ptr_8 , (void *) (cursor + (-1)));
    if (cursor == ((void *) ((__INTPTR_TYPE__) 1)))
    {
      GT_LOAD_FN(Vcall_00109050_1, GT_LOAD_P(Vtable_00109050_ptr2, item_ptr->ptr_0)->ptr_c)(item_ptr);
    }
  }
  status_value = object->u32_20;
  call_ptr = (void *) FUN_0035e344(0x18);
  FUN_003d72f4(call_ptr, 1, 1);
  FUN_003d73c0(frame.slot_c0, call_ptr);
  FUN_003d72c0(frame.slot_b8, frame.slot_c0);
  FUN_002edb78(status_value, frame.slot_b8, 0x10, 0, 0);
  if (GT_LOAD_P(LocalView_p2r9g_b04_00_00109050_obj12, frame.slot_b4) == 0)
  {
    label_8:
    item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b04_00_00109050_ptr2, frame.slot_bc);

  }
  else
  {
    cursor = (void *) ((__INTPTR_TYPE__) ((u32 *) GT_LOAD_P(LocalView_p2r9g_b04_00_00109050_obj12, frame.slot_b4))[1]);
    GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9g_b04_00_00109050_obj12, frame.slot_b4))[1], (void *) ((void *) ((void *) (cursor + (-1)))));
    if (cursor == ((void *) ((__INTPTR_TYPE__) 1)))
    {
      GT_LOAD_FN(Vcall_00109050_1, GT_LOAD_P(Vtable_00109050_obj12, ((LocalView_p2r9g_b04_00_00109050_obj12 *) GT_LOAD_P(LocalView_p2r9g_b04_00_00109050_obj12, frame.slot_b4))->ptr_0)->ptr_8)(GT_LOAD_P(LocalView_p2r9g_b04_00_00109050_obj12, frame.slot_b4));
      cursor = (void *) ((__INTPTR_TYPE__) ((u32 *) GT_LOAD_P(LocalView_p2r9g_b04_00_00109050_obj12, frame.slot_b4))[2]);
      GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9g_b04_00_00109050_obj12, frame.slot_b4))[2], (void *) ((void *) ((void *) (cursor + (-1)))));
      if (cursor == ((void *) ((__INTPTR_TYPE__) 1)))
      {
        GT_LOAD_FN(Vcall_00109050_1, GT_LOAD_P(Vtable_00109050_obj12, ((LocalView_p2r9g_b04_00_00109050_obj12 *) GT_LOAD_P(LocalView_p2r9g_b04_00_00109050_obj12, frame.slot_b4))->ptr_0)->ptr_c)(GT_LOAD_P(LocalView_p2r9g_b04_00_00109050_obj12, frame.slot_b4));
        goto label_8;
      }
      item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b04_00_00109050_ptr2, frame.slot_bc);
    }
    else
    {
      item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b04_00_00109050_ptr2, frame.slot_bc);
    }
  }
  if ((item_ptr != 0) && ((cursor = (void *) GT_LOAD_P(void, item_ptr->voidptr_4), GT_STORE_P(item_ptr->ptr_4 , (void *) (cursor + (-1))), cursor == ((void *) ((__INTPTR_TYPE__) 1)))))
  {
    GT_LOAD_FN(Vcall_00109050_1, GT_LOAD_P(Vtable_00109050_ptr2, item_ptr->ptr_0)->ptr_8)(item_ptr);
    cursor = (void *) GT_LOAD_P(void, item_ptr->voidptr_8);
    GT_STORE_P(item_ptr->ptr_8 , (void *) (cursor + (-1)));
    if (cursor == ((void *) ((__INTPTR_TYPE__) 1)))
    {
      GT_LOAD_FN(Vcall_00109050_1, GT_LOAD_P(Vtable_00109050_ptr2, item_ptr->ptr_0)->ptr_c)(item_ptr);
    }
  }
  aux_ptr = (void *) GT_LOAD_P(void, object->voidptr_20);
  object_ptr = (void *) FUN_0035e344(0x14);
  GT_STORE_P(object_ptr->ptr_0 , (void *) gen_tbl_004d30b0);
  object_ptr->u32_c = 0;
  object_ptr->u32_4 = 0;
  object_ptr->u32_8 = 0;
  FUN_003d733c(frame.slot_d0, object_ptr);
  FUN_003d72c0(frame.slot_c8, frame.slot_d0);
  FUN_002ed88c(aux_ptr, frame.slot_c8, 0x10000, 0, 1, 1);
  if (GT_LOAD_P(LocalView_p2r9g_b04_00_00109050_obj13, frame.slot_c4) == 0)
  {
    label_9:
    item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b04_00_00109050_ptr2, frame.slot_cc);

  }
  else
  {
    cursor = (void *) ((__INTPTR_TYPE__) ((u32 *) GT_LOAD_P(LocalView_p2r9g_b04_00_00109050_obj13, frame.slot_c4))[1]);
    GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9g_b04_00_00109050_obj13, frame.slot_c4))[1], (void *) ((void *) ((void *) (cursor + (-1)))));
    if (cursor == ((void *) ((__INTPTR_TYPE__) 1)))
    {
      GT_LOAD_FN(Vcall_00109050_1, GT_LOAD_P(Vtable_00109050_obj13, ((LocalView_p2r9g_b04_00_00109050_obj13 *) GT_LOAD_P(LocalView_p2r9g_b04_00_00109050_obj13, frame.slot_c4))->ptr_0)->ptr_8)(GT_LOAD_P(LocalView_p2r9g_b04_00_00109050_obj13, frame.slot_c4));
      cursor = (void *) ((__INTPTR_TYPE__) ((u32 *) GT_LOAD_P(LocalView_p2r9g_b04_00_00109050_obj13, frame.slot_c4))[2]);
      GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9g_b04_00_00109050_obj13, frame.slot_c4))[2], (void *) ((void *) ((void *) (cursor + (-1)))));
      if (cursor == ((void *) ((__INTPTR_TYPE__) 1)))
      {
        GT_LOAD_FN(Vcall_00109050_1, GT_LOAD_P(Vtable_00109050_obj13, ((LocalView_p2r9g_b04_00_00109050_obj13 *) GT_LOAD_P(LocalView_p2r9g_b04_00_00109050_obj13, frame.slot_c4))->ptr_0)->ptr_c)(GT_LOAD_P(LocalView_p2r9g_b04_00_00109050_obj13, frame.slot_c4));
        goto label_9;
      }
      item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b04_00_00109050_ptr2, frame.slot_cc);
    }
    else
    {
      item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b04_00_00109050_ptr2, frame.slot_cc);
    }
  }
  if ((item_ptr != 0) && ((cursor = (void *) GT_LOAD_P(void, item_ptr->voidptr_4), GT_STORE_P(item_ptr->ptr_4 , (void *) (cursor + (-1))), cursor == ((void *) ((__INTPTR_TYPE__) 1)))))
  {
    GT_LOAD_FN(Vcall_00109050_1, GT_LOAD_P(Vtable_00109050_ptr2, item_ptr->ptr_0)->ptr_8)(item_ptr);
    cursor = (void *) GT_LOAD_P(void, item_ptr->voidptr_8);
    GT_STORE_P(item_ptr->ptr_8 , (void *) (cursor + (-1)));
    if (cursor == ((void *) ((__INTPTR_TYPE__) 1)))
    {
      GT_LOAD_FN(Vcall_00109050_1, GT_LOAD_P(Vtable_00109050_ptr2, item_ptr->ptr_0)->ptr_c)(item_ptr);
    }
  }
  aux_ptr = (void *) GT_LOAD_P(void, object->voidptr_20);
  object_ptr = (void *) FUN_0035e344(0x14);
  GT_STORE_P(object_ptr->ptr_0 , (void *) gen_tbl_004d30b0);
  object_ptr->u32_c = 0;
  object_ptr->u32_4 = 0;
  object_ptr->u32_8 = 0;
  FUN_003d733c(frame.slot_e0, object_ptr);
  FUN_003d72c0(frame.slot_d8, frame.slot_e0);
  FUN_338e_002edb78(aux_ptr, frame.slot_d8, 0x400, 0, 0);
  if (GT_LOAD_P(LocalView_p2r9g_b04_00_00109050_obj14, frame.slot_d4) == 0)
  {
    label_10:
    item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b04_00_00109050_ptr2, frame.slot_dc);

  }
  else
  {
    cursor = (void *) ((__INTPTR_TYPE__) ((u32 *) GT_LOAD_P(LocalView_p2r9g_b04_00_00109050_obj14, frame.slot_d4))[1]);
    GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9g_b04_00_00109050_obj14, frame.slot_d4))[1], (void *) ((void *) ((void *) (cursor + (-1)))));
    if (cursor == ((void *) ((__INTPTR_TYPE__) 1)))
    {
      GT_LOAD_FN(Vcall_00109050_1, GT_LOAD_P(Vtable_00109050_obj14, ((LocalView_p2r9g_b04_00_00109050_obj14 *) GT_LOAD_P(LocalView_p2r9g_b04_00_00109050_obj14, frame.slot_d4))->ptr_0)->ptr_8)(GT_LOAD_P(LocalView_p2r9g_b04_00_00109050_obj14, frame.slot_d4));
      cursor = (void *) ((__INTPTR_TYPE__) ((u32 *) GT_LOAD_P(LocalView_p2r9g_b04_00_00109050_obj14, frame.slot_d4))[2]);
      GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9g_b04_00_00109050_obj14, frame.slot_d4))[2], (void *) ((void *) ((void *) (cursor + (-1)))));
      if (cursor == ((void *) ((__INTPTR_TYPE__) 1)))
      {
        GT_LOAD_FN(Vcall_00109050_1, GT_LOAD_P(Vtable_00109050_obj14, ((LocalView_p2r9g_b04_00_00109050_obj14 *) GT_LOAD_P(LocalView_p2r9g_b04_00_00109050_obj14, frame.slot_d4))->ptr_0)->ptr_c)(GT_LOAD_P(LocalView_p2r9g_b04_00_00109050_obj14, frame.slot_d4));
        goto label_10;
      }
      item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b04_00_00109050_ptr2, frame.slot_dc);
    }
    else
    {
      item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b04_00_00109050_ptr2, frame.slot_dc);
    }
  }
  if (item_ptr == 0)
  {
    label_11:
    aux_ptr = (void *) GT_LOAD_P(void, object->voidptr_20);

  }
  else
  {
    cursor = (void *) GT_LOAD_P(void, item_ptr->voidptr_4);
    GT_STORE_P(item_ptr->ptr_4 , (void *) (cursor + (-1)));
    if (cursor == ((void *) ((__INTPTR_TYPE__) 1)))
    {
      GT_LOAD_FN(Vcall_00109050_1, GT_LOAD_P(Vtable_00109050_ptr2, item_ptr->ptr_0)->ptr_8)(item_ptr);
      cursor = (void *) GT_LOAD_P(void, item_ptr->voidptr_8);
      GT_STORE_P(item_ptr->ptr_8 , (void *) (cursor + (-1)));
      if (cursor == ((void *) ((__INTPTR_TYPE__) 1)))
      {
        GT_LOAD_FN(Vcall_00109050_1, GT_LOAD_P(Vtable_00109050_ptr2, item_ptr->ptr_0)->ptr_c)(item_ptr);
        goto label_11;
      }
      aux_ptr = (void *) GT_LOAD_P(void, object->voidptr_20);
    }
    else
    {
      aux_ptr = (void *) GT_LOAD_P(void, object->voidptr_20);
    }
  }
  FUN_002ed2d0(aux_ptr, 0, 1, 1);
  aux_ptr = (void *) GT_LOAD_P(void, object->voidptr_20);
  object_ptr = (void *) FUN_0035e344(0x14);
  GT_STORE_P(object_ptr->ptr_0 , (void *) gen_tbl_004d30b0);
  object_ptr->u32_c = 0;
  object_ptr->u32_4 = 0;
  object_ptr->u32_8 = 0;
  FUN_003d733c(frame.slot_f0, object_ptr);
  FUN_003d72c0(frame.slot_e8, frame.slot_f0);
  FUN_338e_002edb78(aux_ptr, frame.slot_e8, 0x2000, 0, 0);
  if (GT_LOAD_P(LocalView_p2r9g_b04_00_00109050_obj15, frame.slot_e4) == 0)
  {
    label_12:
    item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b04_00_00109050_ptr2, frame.slot_ec);

  }
  else
  {
    cursor = (void *) ((__INTPTR_TYPE__) ((u32 *) GT_LOAD_P(LocalView_p2r9g_b04_00_00109050_obj15, frame.slot_e4))[1]);
    GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9g_b04_00_00109050_obj15, frame.slot_e4))[1], (void *) ((void *) ((void *) (cursor + (-1)))));
    if (cursor == ((void *) ((__INTPTR_TYPE__) 1)))
    {
      GT_LOAD_FN(Vcall_00109050_1, GT_LOAD_P(Vtable_00109050_obj15, ((LocalView_p2r9g_b04_00_00109050_obj15 *) GT_LOAD_P(LocalView_p2r9g_b04_00_00109050_obj15, frame.slot_e4))->ptr_0)->ptr_8)(GT_LOAD_P(LocalView_p2r9g_b04_00_00109050_obj15, frame.slot_e4));
      cursor = (void *) ((__INTPTR_TYPE__) ((u32 *) GT_LOAD_P(LocalView_p2r9g_b04_00_00109050_obj15, frame.slot_e4))[2]);
      GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9g_b04_00_00109050_obj15, frame.slot_e4))[2], (void *) ((void *) ((void *) (cursor + (-1)))));
      if (cursor == ((void *) ((__INTPTR_TYPE__) 1)))
      {
        GT_LOAD_FN(Vcall_00109050_1, GT_LOAD_P(Vtable_00109050_obj15, ((LocalView_p2r9g_b04_00_00109050_obj15 *) GT_LOAD_P(LocalView_p2r9g_b04_00_00109050_obj15, frame.slot_e4))->ptr_0)->ptr_c)(GT_LOAD_P(LocalView_p2r9g_b04_00_00109050_obj15, frame.slot_e4));
        goto label_12;
      }
      item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b04_00_00109050_ptr2, frame.slot_ec);
    }
    else
    {
      item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b04_00_00109050_ptr2, frame.slot_ec);
    }
  }
  if (item_ptr == 0)
  {
    label_13:
    aux_ptr = (void *) GT_LOAD_P(void, object->voidptr_28);

  }
  else
  {
    cursor = (void *) GT_LOAD_P(void, item_ptr->voidptr_4);
    GT_STORE_P(item_ptr->ptr_4 , (void *) (cursor + (-1)));
    if (cursor == ((void *) ((__INTPTR_TYPE__) 1)))
    {
      GT_LOAD_FN(Vcall_00109050_1, GT_LOAD_P(Vtable_00109050_ptr2, item_ptr->ptr_0)->ptr_8)(item_ptr);
      cursor = (void *) GT_LOAD_P(void, item_ptr->voidptr_8);
      GT_STORE_P(item_ptr->ptr_8 , (void *) (cursor + (-1)));
      if (cursor == ((void *) ((__INTPTR_TYPE__) 1)))
      {
        GT_LOAD_FN(Vcall_00109050_1, GT_LOAD_P(Vtable_00109050_ptr2, item_ptr->ptr_0)->ptr_c)(item_ptr);
        goto label_13;
      }
      aux_ptr = (void *) GT_LOAD_P(void, object->voidptr_28);
    }
    else
    {
      aux_ptr = (void *) GT_LOAD_P(void, object->voidptr_28);
    }
  }
  FUN_002ed1a0(aux_ptr, gen_str_0049d754);
  aux_ptr = (void *) GT_LOAD_P(void, object->voidptr_28);
  object_ptr = (void *) FUN_0035e344(0x14);
  GT_STORE_P(object_ptr->ptr_0 , (void *) gen_tbl_004d30b0);
  object_ptr->u32_c = 0;
  object_ptr->u32_4 = 0;
  object_ptr->u32_8 = 0;
  FUN_003d733c(frame.slot_100, object_ptr);
  FUN_003d72c0(frame.slot_f8, frame.slot_100);
  FUN_338e_002edb78(aux_ptr, frame.slot_f8, 0x2000, 0, 0);
  if (GT_LOAD_P(LocalView_p2r9g_b04_00_00109050_obj16, frame.slot_f4) == 0)
  {
    label_14:
    item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b04_00_00109050_ptr2, frame.slot_fc);

  }
  else
  {
    cursor = (void *) ((__INTPTR_TYPE__) ((u32 *) GT_LOAD_P(LocalView_p2r9g_b04_00_00109050_obj16, frame.slot_f4))[1]);
    GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9g_b04_00_00109050_obj16, frame.slot_f4))[1], (void *) ((void *) ((void *) (cursor + (-1)))));
    if (cursor == ((void *) ((__INTPTR_TYPE__) 1)))
    {
      GT_LOAD_FN(Vcall_00109050_1, GT_LOAD_P(Vtable_00109050_obj16, ((LocalView_p2r9g_b04_00_00109050_obj16 *) GT_LOAD_P(LocalView_p2r9g_b04_00_00109050_obj16, frame.slot_f4))->ptr_0)->ptr_8)(GT_LOAD_P(LocalView_p2r9g_b04_00_00109050_obj16, frame.slot_f4));
      cursor = (void *) ((__INTPTR_TYPE__) ((u32 *) GT_LOAD_P(LocalView_p2r9g_b04_00_00109050_obj16, frame.slot_f4))[2]);
      GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9g_b04_00_00109050_obj16, frame.slot_f4))[2], (void *) ((void *) ((void *) (cursor + (-1)))));
      if (cursor == ((void *) ((__INTPTR_TYPE__) 1)))
      {
        GT_LOAD_FN(Vcall_00109050_1, GT_LOAD_P(Vtable_00109050_obj16, ((LocalView_p2r9g_b04_00_00109050_obj16 *) GT_LOAD_P(LocalView_p2r9g_b04_00_00109050_obj16, frame.slot_f4))->ptr_0)->ptr_c)(GT_LOAD_P(LocalView_p2r9g_b04_00_00109050_obj16, frame.slot_f4));
        goto label_14;
      }
      item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b04_00_00109050_ptr2, frame.slot_fc);
    }
    else
    {
      item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b04_00_00109050_ptr2, frame.slot_fc);
    }
  }
  if (item_ptr != 0)
  {
    cursor = (void *) GT_LOAD_P(void, item_ptr->voidptr_4);
    GT_STORE_P(item_ptr->ptr_4 , (void *) (cursor + (-1)));
    if (cursor != ((void *) ((__INTPTR_TYPE__) 1)))
    {
      aux_ptr = (void *) GT_LOAD_P(void, object->voidptr_28);
      goto label_15;
    }
    GT_LOAD_FN(Vcall_00109050_1, GT_LOAD_P(Vtable_00109050_ptr2, item_ptr->ptr_0)->ptr_8)(item_ptr);
    cursor = (void *) GT_LOAD_P(void, item_ptr->voidptr_8);
    GT_STORE_P(item_ptr->ptr_8 , (void *) (cursor + (-1)));
    if (cursor != ((void *) ((__INTPTR_TYPE__) 1)))
    {
      aux_ptr = (void *) GT_LOAD_P(void, object->voidptr_28);
      goto label_15;
    }
    GT_LOAD_FN(Vcall_00109050_1, GT_LOAD_P(Vtable_00109050_ptr2, item_ptr->ptr_0)->ptr_c)(item_ptr);
  }
  aux_ptr = (void *) GT_LOAD_P(void, object->voidptr_28);
  label_15:
  FUN_f21e_002ed2b0(aux_ptr, 0);

  FUN_001075a0(object);
  return;
}
