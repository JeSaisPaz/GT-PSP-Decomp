/* GT PSP EBOOT 0x00098a80 - leaf helper */
#include "p2r9g_b02_00.h"
void p2r9g_p2r9g_b02_00_00098a80(VtableObject_p2r9g_b02_00_004bd730 *object, VtableObject_p2r9g_b02_00_004bd730 *object2, void *value3, void *value4, u32 value5_word, void *value6)
{
  u8 value5 = (u8) value5_word;
  Frame_00098a80 frame;
  void *aux_ptr;
  VtableObject_p2r9g_b02_00_004bd730 *object_ptr;
  VtableObject_p2r9g_b02_00_004bd730 *item_ptr;
  VtableObject_p2r9g_b02_00_004bd730 *node_ptr;
  u32 result;
  VtableObject_p2r9g_b02_00_004bd730 *record_ptr;
  u32 call_result;
  VtableObject_p2r9g_b02_00_004bd730 *owner_ptr;
  object_ptr = (void *) FUN_0035e344(0xba0);
  FUN_003a8f7c(object_ptr, value3, value4);
  GT_STORE_P(object->ptr_0 , (void *) ((void *) object_ptr));
  item_ptr = (void *) FUN_0035e344(0x10);
  item_ptr->u32_4 = 1;
  GT_STORE_P(item_ptr->ptr_0 , (void *) gen_tbl_004be3b8);
  item_ptr->u32_8 = 1;
  GT_STORE_P(item_ptr->ptr_c , (void *) object_ptr);
  GT_STORE_P(object->ptr_4 , (void *) item_ptr);
  if ((item_ptr == 0) && (object_ptr != 0))
  {
    record_ptr = (void *) GT_LOAD_P(VtableObject_p2r9g_b02_00_004bd730, object_ptr->ptr_68);
    if ((record_ptr != 0) && (((GT_LOAD_P(VtableObject_p2r9g_b02_00_004bd730, object_ptr->ptr_20) != 0) && ((node_ptr = (void *) GT_LOAD_P(void, GT_LOAD_P(VtableObject_p2r9g_b02_00_004bd730, object_ptr->ptr_20)->voidptr_8), node_ptr != 0))) && (record_ptr->s32_48 == node_ptr->s32_48)))
    {
      record_ptr->u32_48 = 0;
    }
    GT_STORE_P(object_ptr->ptr_b74 , (void *) gen_tbl_004bd730);
    FUN_002ee0e8(&object_ptr->voidptr_b74, object_ptr);
    GT_STORE_P(object_ptr->ptr_b68 , (void *) gen_tbl_004bd730);
    FUN_1eba_002ee0e8(&object_ptr->voidptr_b68);
    GT_STORE_P(object_ptr->ptr_b58 , (void *) gen_tbl_004bd730);
    FUN_1eba_002ee0e8(&object_ptr->voidptr_b58);
    GT_STORE_P(object_ptr->ptr_b4c , (void *) gen_tbl_004bd730);
    FUN_1eba_002ee0e8(&object_ptr->voidptr_b4c);
    GT_STORE_P(object_ptr->ptr_b40 , (void *) gen_tbl_004bd730);
    FUN_1eba_002ee0e8(&object_ptr->voidptr_b40);
    GT_STORE_P(object_ptr->ptr_b30 , (void *) gen_tbl_004bd730);
    FUN_1eba_002ee0e8(&object_ptr->voidptr_b30);
    GT_STORE_P(object_ptr->ptr_b20 , (void *) gen_tbl_004bd730);
    FUN_1eba_002ee0e8((VtableObject_p2r9g_b02_00_004bd730 *) (((u8 *) object_ptr) + 0xb20));
    GT_STORE_P(object_ptr->ptr_b14 , (void *) gen_tbl_004be2b0);
    FUN_002f46dc((VtableObject_p2r9g_b02_00_004bd730 *) (((u8 *) object_ptr) + 0xb14));
    GT_STORE_P(object_ptr->ptr_b0c , (void *) gen_tbl_004be288);
    FUN_002f46dc((VtableObject_p2r9g_b02_00_004bd730 *) (((u8 *) object_ptr) + 0xb0c));
    FUN_003a8238(object_ptr->u32_8e0, object_ptr->u32_8e4, frame.slot_80);
    if (object_ptr->s32_8e0 != 0)
    {
      FUN_00331254(object_ptr->s32_8e0);
    }
    FUN_00105d98((VtableObject_p2r9g_b02_00_004bd730 *) (((u8 *) object_ptr) + 0x60));
    owner_ptr = (void *) GT_LOAD_P(VtableObject_p2r9g_b02_00_004bd730, object_ptr->ptr_5c);
    if ((owner_ptr != 0) && ((record_ptr = (void *) GT_LOAD_P(VtableObject_p2r9g_b02_00_004bd730, owner_ptr->ptr_4), GT_STORE_P(owner_ptr->ptr_4 , (VtableObject_p2r9g_b02_00_004bd730 *) (((u8 *) record_ptr) + (-1))), record_ptr == ((void *) ((__INTPTR_TYPE__) 1)))))
    {
      GT_LOAD_FN(Vcall_000982c0_1, GT_LOAD_P(Vtable_000982c0_obj1, owner_ptr->ptr_0)->ptr_8)(owner_ptr);
      record_ptr = (void *) GT_LOAD_P(VtableObject_p2r9g_b02_00_004bd730, owner_ptr->ptr_8);
      GT_STORE_P(owner_ptr->ptr_8 , (void *) (((u8 *) record_ptr) + (-1)));
      if (record_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
      {
        GT_LOAD_FN(Vcall_000982c0_1, GT_LOAD_P(Vtable_000982c0_obj1, owner_ptr->ptr_0)->ptr_c)(owner_ptr);
      }
    }
    if (object_ptr != ((void *) ((__INTPTR_TYPE__) (-0x38))))
    {
      record_ptr = (VtableObject_p2r9g_b02_00_004bd730 *) (((u8 *) object_ptr) + 0x48);
      node_ptr = (VtableObject_p2r9g_b02_00_004bd730 *) (((u8 *) object_ptr) + 0x58);
      while (aux_ptr = record_ptr, ((void *) node_ptr) != ((VtableObject_p2r9g_b02_00_004bd730 *) (((u8 *) object_ptr) + 0x38)))
      {
        FUN_00105d98(aux_ptr);
        record_ptr = (VtableObject_p2r9g_b02_00_004bd730 *) (((u8 *) aux_ptr) + (-0x10));
        node_ptr = aux_ptr;
      }

    }
    FUN_00105d98((VtableObject_p2r9g_b02_00_004bd730 *) (((u8 *) object_ptr) + 0x28));
    owner_ptr = (void *) GT_LOAD_P(VtableObject_p2r9g_b02_00_004bd730, object_ptr->ptr_24);
    if (owner_ptr == 0)
    {
      label_1:
      owner_ptr = (void *) GT_LOAD_P(VtableObject_p2r9g_b02_00_004bd730, object_ptr->ptr_1c);

    }
    else
    {
      record_ptr = (void *) GT_LOAD_P(VtableObject_p2r9g_b02_00_004bd730, owner_ptr->ptr_4);
      GT_STORE_P(owner_ptr->ptr_4 , (VtableObject_p2r9g_b02_00_004bd730 *) (((u8 *) record_ptr) + (-1)));
      if (record_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
      {
        GT_LOAD_FN(Vcall_000982c0_1, GT_LOAD_P(Vtable_000982c0_obj1, owner_ptr->ptr_0)->ptr_8)(owner_ptr);
        record_ptr = (void *) GT_LOAD_P(VtableObject_p2r9g_b02_00_004bd730, owner_ptr->ptr_8);
        GT_STORE_P(owner_ptr->ptr_8 , (void *) (((void *) record_ptr) + (-1)));
        if (record_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
        {
          GT_LOAD_FN(Vcall_000982c0_1, GT_LOAD_P(Vtable_000982c0_obj1, owner_ptr->ptr_0)->ptr_c)(owner_ptr);
          goto label_1;
        }
        owner_ptr = (void *) GT_LOAD_P(VtableObject_p2r9g_b02_00_004bd730, object_ptr->ptr_1c);
      }
      else
      {
        owner_ptr = (void *) GT_LOAD_P(VtableObject_p2r9g_b02_00_004bd730, object_ptr->ptr_1c);
      }
    }
    if (owner_ptr == 0)
    {
      label_2:
      owner_ptr = (void *) GT_LOAD_P(VtableObject_p2r9g_b02_00_004bd730, object_ptr->ptr_14);

    }
    else
    {
      record_ptr = (void *) GT_LOAD_P(VtableObject_p2r9g_b02_00_004bd730, owner_ptr->ptr_4);
      GT_STORE_P(owner_ptr->ptr_4 , (void *) (((void *) record_ptr) + (-1)));
      if (record_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
      {
        GT_LOAD_FN(Vcall_000982c0_1, GT_LOAD_P(Vtable_000982c0_obj1, owner_ptr->ptr_0)->ptr_8)(owner_ptr);
        record_ptr = (void *) GT_LOAD_P(VtableObject_p2r9g_b02_00_004bd730, owner_ptr->ptr_8);
        GT_STORE_P(owner_ptr->ptr_8 , (void *) (((void *) record_ptr) + (-1)));
        if (record_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
        {
          GT_LOAD_FN(Vcall_000982c0_1, GT_LOAD_P(Vtable_000982c0_obj1, owner_ptr->ptr_0)->ptr_c)(owner_ptr);
          goto label_2;
        }
        owner_ptr = (void *) GT_LOAD_P(VtableObject_p2r9g_b02_00_004bd730, object_ptr->ptr_14);
      }
      else
      {
        owner_ptr = (void *) GT_LOAD_P(VtableObject_p2r9g_b02_00_004bd730, object_ptr->ptr_14);
      }
    }
    if (owner_ptr == 0)
    {
      label_3:
      owner_ptr = (void *) GT_LOAD_P(VtableObject_p2r9g_b02_00_004bd730, object_ptr->ptr_c);

    }
    else
    {
      record_ptr = (void *) GT_LOAD_P(VtableObject_p2r9g_b02_00_004bd730, owner_ptr->ptr_4);
      GT_STORE_P(owner_ptr->ptr_4 , (void *) (((void *) record_ptr) + (-1)));
      if (record_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
      {
        GT_LOAD_FN(Vcall_000982c0_1, GT_LOAD_P(Vtable_000982c0_obj1, owner_ptr->ptr_0)->ptr_8)(owner_ptr);
        record_ptr = (void *) GT_LOAD_P(VtableObject_p2r9g_b02_00_004bd730, owner_ptr->ptr_8);
        GT_STORE_P(owner_ptr->ptr_8 , (void *) (((void *) record_ptr) + (-1)));
        if (record_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
        {
          GT_LOAD_FN(Vcall_000982c0_1, GT_LOAD_P(Vtable_000982c0_obj1, owner_ptr->ptr_0)->ptr_c)(owner_ptr);
          goto label_3;
        }
        owner_ptr = (void *) GT_LOAD_P(VtableObject_p2r9g_b02_00_004bd730, object_ptr->ptr_c);
      }
      else
      {
        owner_ptr = (void *) GT_LOAD_P(VtableObject_p2r9g_b02_00_004bd730, object_ptr->ptr_c);
      }
    }
    if (owner_ptr == 0)
    {
      label_4:
      owner_ptr = (void *) GT_LOAD_P(VtableObject_p2r9g_b02_00_004bd730, object_ptr->ptr_4);

    }
    else
    {
      record_ptr = (void *) GT_LOAD_P(VtableObject_p2r9g_b02_00_004bd730, owner_ptr->ptr_4);
      GT_STORE_P(owner_ptr->ptr_4 , (void *) (((void *) record_ptr) + (-1)));
      if (record_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
      {
        GT_LOAD_FN(Vcall_000982c0_1, GT_LOAD_P(Vtable_000982c0_obj1, owner_ptr->ptr_0)->ptr_8)(owner_ptr);
        record_ptr = (void *) GT_LOAD_P(VtableObject_p2r9g_b02_00_004bd730, owner_ptr->ptr_8);
        GT_STORE_P(owner_ptr->ptr_8 , (void *) (((void *) record_ptr) + (-1)));
        if (record_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
        {
          GT_LOAD_FN(Vcall_000982c0_1, GT_LOAD_P(Vtable_000982c0_obj1, owner_ptr->ptr_0)->ptr_c)(owner_ptr);
          goto label_4;
        }
        owner_ptr = (void *) GT_LOAD_P(VtableObject_p2r9g_b02_00_004bd730, object_ptr->ptr_4);
      }
      else
      {
        owner_ptr = (void *) GT_LOAD_P(VtableObject_p2r9g_b02_00_004bd730, object_ptr->ptr_4);
      }
    }
    if ((owner_ptr != 0) && ((record_ptr = (void *) GT_LOAD_P(VtableObject_p2r9g_b02_00_004bd730, owner_ptr->ptr_4), GT_STORE_P(owner_ptr->ptr_4 , (void *) (((void *) record_ptr) + (-1))), record_ptr == ((void *) ((__INTPTR_TYPE__) 1)))))
    {
      GT_LOAD_FN(Vcall_000982c0_1, GT_LOAD_P(Vtable_000982c0_obj1, owner_ptr->ptr_0)->ptr_8)(owner_ptr);
      record_ptr = (void *) GT_LOAD_P(VtableObject_p2r9g_b02_00_004bd730, owner_ptr->ptr_8);
      GT_STORE_P(owner_ptr->ptr_8 , (void *) (((void *) record_ptr) + (-1)));
      if (record_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
      {
        GT_LOAD_FN(Vcall_000982c0_1, GT_LOAD_P(Vtable_000982c0_obj1, owner_ptr->ptr_0)->ptr_c)(owner_ptr);
      }
    }
    FUN_00360654(object_ptr);
  }
  FUN_0038a380(((void *) object) + 1, object_ptr, object_ptr);
  result = GT_LOAD_FN(Vcall_000982c0_2, GT_LOAD_P(Vtable_000982c0_obj1, object2->ptr_0)->ptr_104)(object2);
  call_result = 5;
  if (value5 == '\0')
  {
    call_result = 4;
  }
  fn_str_car_hq_s_0009cdd4(call_result, 0, result, frame.slot_5c, 0x20);
  frame.slot_64 = object->s32_0;
  GT_STORE_P(frame.slot_60 , (void *) GT_LOAD_P(VtableObject_p2r9g_b02_00_004bd730, object->ptr_4));
  if (GT_LOAD_P(VtableObject_p2r9g_b02_00_004bd730, frame.slot_60) != 0)
  {
    ((u32 *) GT_LOAD_P(VtableObject_p2r9g_b02_00_004bd730, frame.slot_60))[1] = ((u32 *) GT_LOAD_P(VtableObject_p2r9g_b02_00_004bd730, frame.slot_60))[1] + 1;
  }
  FUN_00106188(frame.slot_64 + 0x20, value3, frame.slot_5c, gen_arru8_0049c8bc, 0, value6, &frame.slot_64);
  owner_ptr = (void *) GT_LOAD_P(VtableObject_p2r9g_b02_00_004bd730, frame.slot_60);
  if ((GT_LOAD_P(VtableObject_p2r9g_b02_00_004bd730, frame.slot_60) != 0) && ((object_ptr = (void *) GT_LOAD_P(void, ((GT_PTR32(void) *) GT_LOAD_P(VtableObject_p2r9g_b02_00_004bd730, frame.slot_60))[1]), GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(VtableObject_p2r9g_b02_00_004bd730, frame.slot_60))[1], (void *) ((void *) (((void *) object_ptr) + (-1)))), object_ptr == ((void *) ((__INTPTR_TYPE__) 1)))))
  {
    GT_LOAD_FN(Vcall_000982c0_1, GT_LOAD_P(Vtable_000982c0_obj1, ((VtableObject_p2r9g_b02_00_004bd730 *) GT_LOAD_P(VtableObject_p2r9g_b02_00_004bd730, frame.slot_60))->ptr_0)->ptr_8)(GT_LOAD_P(VtableObject_p2r9g_b02_00_004bd730, frame.slot_60));
    object_ptr = (void *) GT_LOAD_P(VtableObject_p2r9g_b02_00_004bd730, owner_ptr->ptr_8);
    GT_STORE_P(owner_ptr->ptr_8 , (void *) (((void *) object_ptr) + (-1)));
    if (object_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
    {
      GT_LOAD_FN(Vcall_000982c0_1, GT_LOAD_P(Vtable_000982c0_obj1, owner_ptr->ptr_0)->ptr_c)(owner_ptr);
    }
  }
  call_result = 7;
  if (value5 == '\0')
  {
    call_result = 6;
  }
  fn_str_car_hq_s_0009cdd4(call_result, 0, result, frame.slot_5c, 0x20);
  frame.slot_6c = object->s32_0;
  GT_STORE_P(frame.slot_68 , (void *) GT_LOAD_P(VtableObject_p2r9g_b02_00_004bd730, object->ptr_4));
  if (GT_LOAD_P(VtableObject_p2r9g_b02_00_004bd730, frame.slot_68) != 0)
  {
    ((u32 *) GT_LOAD_P(VtableObject_p2r9g_b02_00_004bd730, frame.slot_68))[1] = ((u32 *) GT_LOAD_P(VtableObject_p2r9g_b02_00_004bd730, frame.slot_68))[1] + 1;
  }
  FUN_0010678c(frame.slot_6c + 0x28, value3, frame.slot_5c, 0, value6, &frame.slot_6c);
  owner_ptr = (void *) GT_LOAD_P(VtableObject_p2r9g_b02_00_004bd730, frame.slot_68);
  if ((GT_LOAD_P(VtableObject_p2r9g_b02_00_004bd730, frame.slot_68) != 0) && ((object_ptr = (void *) GT_LOAD_P(void, ((GT_PTR32(void) *) GT_LOAD_P(VtableObject_p2r9g_b02_00_004bd730, frame.slot_68))[1]), GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(VtableObject_p2r9g_b02_00_004bd730, frame.slot_68))[1], (void *) ((void *) (((void *) object_ptr) + (-1)))), object_ptr == ((void *) ((__INTPTR_TYPE__) 1)))))
  {
    GT_LOAD_FN(Vcall_000982c0_1, GT_LOAD_P(Vtable_000982c0_obj1, ((VtableObject_p2r9g_b02_00_004bd730 *) GT_LOAD_P(VtableObject_p2r9g_b02_00_004bd730, frame.slot_68))->ptr_0)->ptr_8)(GT_LOAD_P(VtableObject_p2r9g_b02_00_004bd730, frame.slot_68));
    object_ptr = (void *) GT_LOAD_P(VtableObject_p2r9g_b02_00_004bd730, owner_ptr->ptr_8);
    GT_STORE_P(owner_ptr->ptr_8 , (void *) (((void *) object_ptr) + (-1)));
    if (object_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
    {
      GT_LOAD_FN(Vcall_000982c0_1, GT_LOAD_P(Vtable_000982c0_obj1, owner_ptr->ptr_0)->ptr_c)(owner_ptr);
    }
  }
  fn_str_car_hq_s_0009cdd4(10, 0, result, frame.slot_5c, 0x20);
  frame.slot_74 = 0;
  GT_STORE_P(frame.slot_70 , 0);
  FUN_003a89ec(object->s32_0 + 0x58, value3, frame.slot_5c, gen_str_0049c8c4, value6, gen_code_003a8228, 0x10, &frame.slot_74);
  owner_ptr = (void *) GT_LOAD_P(VtableObject_p2r9g_b02_00_004bd730, frame.slot_70);
  if (GT_LOAD_P(VtableObject_p2r9g_b02_00_004bd730, frame.slot_70) != 0)
  {
    object_ptr = (void *) GT_LOAD_P(void, ((GT_PTR32(void) *) GT_LOAD_P(VtableObject_p2r9g_b02_00_004bd730, frame.slot_70))[1]);
    GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(VtableObject_p2r9g_b02_00_004bd730, frame.slot_70))[1], (void *) ((void *) (((u8 *) object_ptr) + (-1))));
    if (object_ptr != ((void *) ((__INTPTR_TYPE__) 1)))
    {
      object_ptr = (void *) GT_LOAD_P(void, object2->voidptr_0);
      goto label_5;
    }
    GT_LOAD_FN(Vcall_000982c0_1, GT_LOAD_P(Vtable_000982c0_obj1, ((VtableObject_p2r9g_b02_00_004bd730 *) GT_LOAD_P(VtableObject_p2r9g_b02_00_004bd730, frame.slot_70))->ptr_0)->ptr_8)(GT_LOAD_P(VtableObject_p2r9g_b02_00_004bd730, frame.slot_70));
    object_ptr = (void *) GT_LOAD_P(VtableObject_p2r9g_b02_00_004bd730, owner_ptr->ptr_8);
    GT_STORE_P(owner_ptr->ptr_8 , (void *) (((u8 *) object_ptr) + (-1)));
    if (object_ptr != ((void *) ((__INTPTR_TYPE__) 1)))
    {
      object_ptr = (void *) GT_LOAD_P(void, object2->voidptr_0);
      goto label_5;
    }
    GT_LOAD_FN(Vcall_000982c0_1, GT_LOAD_P(Vtable_000982c0_obj1, owner_ptr->ptr_0)->ptr_c)(owner_ptr);
  }
  object_ptr = (void *) GT_LOAD_P(void, object2->voidptr_0);
  label_5:
  object_ptr = (void *) ((__INTPTR_TYPE__) GT_LOAD_FN(Vcall_000982c0_2, GT_LOAD_P(Vtable_000982c0_obj1, object2->ptr_0)->ptr_fc)(object2));

  if (object_ptr != 0)
  {
    fn_str_car_hq_s_0009cdd4(3, 0, result, frame.slot_5c, 0x20);
    frame.slot_7c = object->s32_0;
    GT_STORE_P(frame.slot_78 , (void *) GT_LOAD_P(VtableObject_p2r9g_b02_00_004bd730, object->ptr_4));
    if (GT_LOAD_P(VtableObject_p2r9g_b02_00_004bd730, frame.slot_78) != 0)
    {
      ((u32 *) GT_LOAD_P(VtableObject_p2r9g_b02_00_004bd730, frame.slot_78))[1] = ((u32 *) GT_LOAD_P(VtableObject_p2r9g_b02_00_004bd730, frame.slot_78))[1] + 1;
    }
    FUN_0010678c(frame.slot_7c + 0x60, value4, frame.slot_5c, 0, value6, &frame.slot_7c);
    owner_ptr = (void *) GT_LOAD_P(VtableObject_p2r9g_b02_00_004bd730, frame.slot_78);
    if ((GT_LOAD_P(VtableObject_p2r9g_b02_00_004bd730, frame.slot_78) != 0) && ((object_ptr = (void *) GT_LOAD_P(void, ((GT_PTR32(void) *) GT_LOAD_P(VtableObject_p2r9g_b02_00_004bd730, frame.slot_78))[1]), GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(VtableObject_p2r9g_b02_00_004bd730, frame.slot_78))[1], (void *) ((void *) ((void *) (((void *) object_ptr) + (-1))))), object_ptr == ((void *) ((__INTPTR_TYPE__) 1)))))
    {
      GT_LOAD_FN(Vcall_000982c0_1, GT_LOAD_P(Vtable_000982c0_obj1, ((VtableObject_p2r9g_b02_00_004bd730 *) GT_LOAD_P(VtableObject_p2r9g_b02_00_004bd730, frame.slot_78))->ptr_0)->ptr_8)(GT_LOAD_P(VtableObject_p2r9g_b02_00_004bd730, frame.slot_78));
      object_ptr = (void *) GT_LOAD_P(VtableObject_p2r9g_b02_00_004bd730, owner_ptr->ptr_8);
      GT_STORE_P(owner_ptr->ptr_8 , (void *) (((void *) object_ptr) + (-1)));
      if (object_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
      {
        GT_LOAD_FN(Vcall_000982c0_1, GT_LOAD_P(Vtable_000982c0_obj1, owner_ptr->ptr_0)->ptr_c)(owner_ptr);
      }
    }
  }
  return;
}
