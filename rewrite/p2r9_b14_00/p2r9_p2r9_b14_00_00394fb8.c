/* GT PSP EBOOT 0x00394fb8 - leaf helper */
#include "p2r9_b14_00.h"
void p2r9_p2r9_b14_00_00394fb8(Arg0Object_7cdaae *object)
{
  Frame_00394fb8 frame;
  LocalView_p2r9_b14_00_00394fb8_ptr *object_ptr;
  LocalView_p2r9_b14_00_00394fb8_ptr2 *item_ptr;
  void *aux_ptr;
  void *temp_ptr;
  void *call_ptr;
  item_ptr = FUN_0035e344(0x30);
  FUN_000ad1d4(item_ptr);
  GT_STORE_P(item_ptr->ptr_0 , (void *) gen_tbl_004bbca8);
  item_ptr->u8_2c = 0;
  GT_STORE_P(frame.slot_28 , item_ptr);
  GT_STORE_P(frame.slot_24 , FUN_0035e344(0x10));
  GT_STORE_P(GT_LOAD_P(LocalView_p2r9_b14_00_00394fb8_ptr, frame.slot_24)->ptr_0 , (Vtable_00394fb8_ptr *) gen_tbl_004bbcc0);
  GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9_b14_00_00394fb8_ptr, frame.slot_24))[1], (void *) ((void *) 1));
  GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9_b14_00_00394fb8_ptr, frame.slot_24))[2], (void *) ((void *) 1));
  GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9_b14_00_00394fb8_ptr, frame.slot_24))[3], (void *) ((void *) item_ptr));
  FUN_0038a380(&frame.slot_24, item_ptr, item_ptr);
  GT_STORE_P(frame.slot_1c , GT_LOAD_P(void, object->voidptr_4));
  frame.slot_20 = object->u32_0;
  if (GT_LOAD_P(LocalView_p2r9_b14_00_00394fb8_ptr, frame.slot_1c) != 0)
  {
    ((u32 *) GT_LOAD_P(LocalView_p2r9_b14_00_00394fb8_ptr, frame.slot_1c))[1] = ((u32 *) GT_LOAD_P(LocalView_p2r9_b14_00_00394fb8_ptr, frame.slot_1c))[1] + 1;
  }
  call_ptr = FUN_0035e344(0x68);
  FUN_000ac418(call_ptr, &frame.slot_20, &frame.slot_28);
  GT_STORE_P(frame.slot_2c , FUN_0035e344(0x10));
  temp_ptr = ((u8 *) call_ptr) + 0x20;
  GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9_b14_00_00394fb8_ptr, frame.slot_2c))[1], (void *) ((void *) 1));
  if (call_ptr == 0)
  {
    temp_ptr = 0;
  }
  GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9_b14_00_00394fb8_ptr, frame.slot_2c))[3], (void *) call_ptr);
  GT_STORE_P(GT_LOAD_P(LocalView_p2r9_b14_00_00394fb8_ptr, frame.slot_2c)->ptr_0 , (Vtable_00394fb8_ptr *) gen_tbl_004bbbf8);
  GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9_b14_00_00394fb8_ptr, frame.slot_2c))[2], (void *) ((void *) 1));
  FUN_00393820(&frame.slot_2c, temp_ptr, call_ptr);
  FUN_000acc18(call_ptr);
  object_ptr = GT_LOAD_P(LocalView_p2r9_b14_00_00394fb8_ptr, frame.slot_2c);
  if ((GT_LOAD_P(LocalView_p2r9_b14_00_00394fb8_ptr, frame.slot_2c) != 0) && ((aux_ptr = (void *) GT_LOAD_P(void, ((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9_b14_00_00394fb8_ptr, frame.slot_2c))[1]), GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9_b14_00_00394fb8_ptr, frame.slot_2c))[1], (void *) ((void *) (((u8 *) aux_ptr) + (-1)))), aux_ptr == ((void *) 1))))
  {
    GT_LOAD_FN(Vcall_00394fb8_1, GT_LOAD_P(Vtable_00394fb8_obj1, ((LocalView_p2r9_b14_00_00394fb8_obj1 *) GT_LOAD_P(LocalView_p2r9_b14_00_00394fb8_ptr, frame.slot_2c))->ptr_0)->ptr_8)(GT_LOAD_P(LocalView_p2r9_b14_00_00394fb8_ptr, frame.slot_2c));
    aux_ptr = GT_LOAD_P(u8, object_ptr->ptr_8);
    GT_STORE_P(object_ptr->ptr_8 , (void *) (((u8 *) aux_ptr) + (-1)));
    if (aux_ptr == ((void *) 1))
    {
      GT_LOAD_FN(Vcall_00394fb8_1, GT_LOAD_P(Vtable_00394fb8_ptr, object_ptr->ptr_0)->ptr_c)(object_ptr);
    }
  }
  object_ptr = GT_LOAD_P(LocalView_p2r9_b14_00_00394fb8_ptr, frame.slot_1c);
  if ((GT_LOAD_P(LocalView_p2r9_b14_00_00394fb8_ptr, frame.slot_1c) != 0) && ((aux_ptr = (void *) GT_LOAD_P(void, ((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9_b14_00_00394fb8_ptr, frame.slot_1c))[1]), GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9_b14_00_00394fb8_ptr, frame.slot_1c))[1], (void *) ((void *) (((u8 *) aux_ptr) + (-1)))), aux_ptr == ((void *) 1))))
  {
    GT_LOAD_FN(Vcall_00394fb8_1, GT_LOAD_P(Vtable_00394fb8_obj2, ((LocalView_p2r9_b14_00_00394fb8_obj2 *) GT_LOAD_P(LocalView_p2r9_b14_00_00394fb8_ptr, frame.slot_1c))->ptr_0)->ptr_8)(GT_LOAD_P(LocalView_p2r9_b14_00_00394fb8_ptr, frame.slot_1c));
    aux_ptr = GT_LOAD_P(u8, object_ptr->ptr_8);
    GT_STORE_P(object_ptr->ptr_8 , (void *) (((u8 *) aux_ptr) + (-1)));
    if (aux_ptr == ((void *) 1))
    {
      GT_LOAD_FN(Vcall_00394fb8_1, GT_LOAD_P(Vtable_00394fb8_ptr, object_ptr->ptr_0)->ptr_c)(object_ptr);
    }
  }
  object_ptr = GT_LOAD_P(LocalView_p2r9_b14_00_00394fb8_ptr, frame.slot_24);
  if ((GT_LOAD_P(LocalView_p2r9_b14_00_00394fb8_ptr, frame.slot_24) != 0) && ((aux_ptr = (void *) GT_LOAD_P(void, ((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9_b14_00_00394fb8_ptr, frame.slot_24))[1]), GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9_b14_00_00394fb8_ptr, frame.slot_24))[1], (void *) ((void *) (((u8 *) aux_ptr) + (-1)))), aux_ptr == ((void *) 1))))
  {
    GT_LOAD_FN(Vcall_00394fb8_1, GT_LOAD_P(Vtable_00394fb8_obj3, ((LocalView_p2r9_b14_00_00394fb8_obj3 *) GT_LOAD_P(LocalView_p2r9_b14_00_00394fb8_ptr, frame.slot_24))->ptr_0)->ptr_8)(GT_LOAD_P(LocalView_p2r9_b14_00_00394fb8_ptr, frame.slot_24));
    aux_ptr = GT_LOAD_P(u8, object_ptr->ptr_8);
    GT_STORE_P(object_ptr->ptr_8 , (void *) (((u8 *) aux_ptr) + (-1)));
    if (aux_ptr == ((void *) 1))
    {
      GT_LOAD_FN(Vcall_00394fb8_1, GT_LOAD_P(Vtable_00394fb8_ptr, object_ptr->ptr_0)->ptr_c)(object_ptr);
    }
  }
  return;
}
