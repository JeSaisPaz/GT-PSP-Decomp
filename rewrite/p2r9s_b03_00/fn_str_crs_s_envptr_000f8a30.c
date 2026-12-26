/* GT PSP EBOOT 0x000f8a30 - leaf helper */
#include "p2r9s_b03_00.h"
void fn_str_crs_s_envptr_000f8a30(Arg0Object_188566 *object, Arg1Object_66833f *object2, Arg2Object_62788a *object3, u32 value4_word)
{
  u8 value4 = (u8) value4_word;
  Frame_000f8a30 frame;
  LocalView_p2r9s_b03_00_000f8a30_ptr *object_ptr;
  LocalView_p2r9s_b03_00_000f8a30_tmp *item_ptr;
  u32 result;
  u32 *aux_ptr;
  u64 call_result;
  GT_STORE_P(object->ptr_0 , (void *) gen_tbl_004c0310);
  item_ptr = (void *) FUN_0035e344(0x3c);
  FUN_00324d34(item_ptr);
  item_ptr->u32_2c = 0;
  item_ptr->u8_30 = 0;
  item_ptr->u32_34 = 0;
  item_ptr->u32_38 = 0;
  GT_STORE_P(object->ptr_4 , (void *) item_ptr);
  object->u32_8 = object2->u32_0;
  item_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b03_00_000f8a30_tmp, object2->ptr_4);
  GT_STORE_P(object->ptr_c , (void *) item_ptr);
  if (item_ptr != 0)
  {
    item_ptr->s32_4 = item_ptr->s32_4 + 1;
  }
  object->u32_10 = object2->u32_8;
  item_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b03_00_000f8a30_tmp, object2->ptr_c);
  GT_STORE_P(object->ptr_14 , (void *) item_ptr);
  if (item_ptr != 0)
  {
    item_ptr->s32_4 = item_ptr->s32_4 + 1;
  }
  aux_ptr = (void *) (&object->ptr_4);
  object->u8_30 = value4;
  object->u32_18 = 0;
  object->u32_1c = 0;
  object->u32_20 = 0;
  object->u32_24 = 0;
  object->u32_28 = 0;
  object->u32_2c = 0;
  fn_str_race_txs_00102a44(((void *) object) + 0x34, object2, object3, aux_ptr);
  GT_STORE_P(object->ptr_3c , (void *) gen_tbl_004c1470);
  FUN_000fca38(((void *) object) + 0x6c);
  FUN_0010cfa0(((void *) object) + 0x528);
  call_result = GT_LOAD_FN(Vcall_000f8a30_2, GT_LOAD_P(Vtable_000f8a30_object3, object3->ptr_0)->ptr_38)(object3);
  object->u64_530 = call_result;
  object->u32_538 = 0;
  object->u32_53c = 0;
  GT_STORE_P(object->ptr_544 , (void *) (&object->ptr_540));
  GT_STORE_P(object->ptr_540 , (void *) (&object->ptr_540));
  fn_str_crs_s_rwy_003c5a34(&frame.slot_68, object, object->u32_530, object->u32_534, aux_ptr);
  fn_str_coursedata_fix6a6c0f_003c3ed8(frame.slot_68);
  if (GT_LOAD_P(LocalView_p2r9s_b03_00_000f8a30_tmp, frame.slot_64) != 0)
  {
    item_ptr = (void *) GT_LOAD_P(void, ((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9s_b03_00_000f8a30_tmp, frame.slot_64))[1]);
    GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9s_b03_00_000f8a30_tmp, frame.slot_64))[1], (void *) ((void *) (((u8 *) item_ptr) + (-1))));
    if (item_ptr != ((void *) ((__INTPTR_TYPE__) 1)))
    {
      result = object->u32_530;
      goto label_1;
    }
    GT_LOAD_FN(Vcall_000f8a30_1, GT_LOAD_P(Vtable_000f8a30_obj1, ((LocalView_p2r9s_b03_00_000f8a30_obj1 *) GT_LOAD_P(LocalView_p2r9s_b03_00_000f8a30_tmp, frame.slot_64))->ptr_0)->ptr_8)(GT_LOAD_P(LocalView_p2r9s_b03_00_000f8a30_tmp, frame.slot_64));
    item_ptr = (void *) GT_LOAD_P(void, ((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9s_b03_00_000f8a30_tmp, frame.slot_64))[2]);
    GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9s_b03_00_000f8a30_tmp, frame.slot_64))[2], (void *) ((void *) (((u8 *) item_ptr) + (-1))));
    if (item_ptr != ((void *) ((__INTPTR_TYPE__) 1)))
    {
      result = object->u32_530;
      goto label_1;
    }
    GT_LOAD_FN(Vcall_000f8a30_1, GT_LOAD_P(Vtable_000f8a30_obj1, ((LocalView_p2r9s_b03_00_000f8a30_obj1 *) GT_LOAD_P(LocalView_p2r9s_b03_00_000f8a30_tmp, frame.slot_64))->ptr_0)->ptr_c)(GT_LOAD_P(LocalView_p2r9s_b03_00_000f8a30_tmp, frame.slot_64));
  }
  result = object->u32_530;
  label_1:
  result = FUN_0012d2dc(result, object->u32_534);

  FUN_0033367c(frame.slot_60, 0x40, gen_str_0049cf4c, result);
  frame.slot_70 = 0;
  GT_STORE_P(frame.slot_6c , 0);
  FUN_003bc808((Arg0Object_188566 *) (((u8 *) object) + 1336), object2, frame.slot_60, aux_ptr, 0x10, &frame.slot_70);
  object_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b03_00_000f8a30_tmp, frame.slot_6c);
  if ((GT_LOAD_P(LocalView_p2r9s_b03_00_000f8a30_tmp, frame.slot_6c) != 0) && ((item_ptr = (void *) GT_LOAD_P(void, ((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9s_b03_00_000f8a30_tmp, frame.slot_6c))[1]), GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9s_b03_00_000f8a30_tmp, frame.slot_6c))[1], (void *) ((void *) (((u8 *) item_ptr) + (-1)))), item_ptr == ((void *) ((__INTPTR_TYPE__) 1)))))
  {
    GT_LOAD_FN(Vcall_000f8a30_1, GT_LOAD_P(Vtable_000f8a30_obj2, ((LocalView_p2r9s_b03_00_000f8a30_obj2 *) GT_LOAD_P(LocalView_p2r9s_b03_00_000f8a30_tmp, frame.slot_6c))->ptr_0)->ptr_8)(GT_LOAD_P(LocalView_p2r9s_b03_00_000f8a30_tmp, frame.slot_6c));
    item_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b03_00_000f8a30_tmp, object_ptr->ptr_8);
    GT_STORE_P(object_ptr->ptr_8 , (LocalView_p2r9s_b03_00_000f8a30_tmp *) (((u8 *) item_ptr) + (-1)));
    if (item_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
    {
      GT_LOAD_FN(Vcall_000f8a30_1, GT_LOAD_P(Vtable_000f8a30_ptr, object_ptr->ptr_0)->ptr_c)(object_ptr);
    }
  }
  return;
}
