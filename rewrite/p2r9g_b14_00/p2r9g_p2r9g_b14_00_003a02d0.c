/* GT PSP EBOOT 0x003a02d0 - leaf helper */
#include "p2r9g_b14_00.h"
void p2r9g_p2r9g_b14_00_003a02d0(Arg0Object_7cdaae *object)
{
  Frame_003a02d0 frame;
  LocalView_p2r9g_b14_00_003a02d0_ptr *object_ptr;
  void *aux_ptr;
  void *temp_ptr;
  void *call_ptr;
  void *data_ptr;
  data_ptr = (void *) FUN_0035e344(0x2c);
  FUN_000ad214(data_ptr);
  frame.slot_28 = (s32) ((__INTPTR_TYPE__) data_ptr);
  GT_STORE_P(frame.slot_24 , (void *) FUN_0035e344(0x10));
  GT_STORE_P(GT_LOAD_P(LocalView_p2r9g_b14_00_003a02d0_ptr, frame.slot_24)->ptr_0 , (Vtable_003a02d0_ptr *) gen_tbl_004bcf70);
  GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9g_b14_00_003a02d0_ptr, frame.slot_24))[1], (void *) ((void *) ((__INTPTR_TYPE__) 1)));
  GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9g_b14_00_003a02d0_ptr, frame.slot_24))[2], (void *) ((void *) ((__INTPTR_TYPE__) 1)));
  GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9g_b14_00_003a02d0_ptr, frame.slot_24))[3], (void *) data_ptr);
  FUN_0038a380(&frame.slot_24, data_ptr, data_ptr);
  GT_STORE_P(frame.slot_1c , (void *) GT_LOAD_P(void, object->voidptr_4));
  frame.slot_20 = object->u32_0;
  if (GT_LOAD_P(LocalView_p2r9g_b14_00_003a02d0_ptr, frame.slot_1c) != 0)
  {
    ((u32 *) GT_LOAD_P(LocalView_p2r9g_b14_00_003a02d0_ptr, frame.slot_1c))[1] = ((u32 *) GT_LOAD_P(LocalView_p2r9g_b14_00_003a02d0_ptr, frame.slot_1c))[1] + 1;
  }
  data_ptr = (void *) FUN_0035e344(0x68);
  FUN_000ac418(data_ptr, &frame.slot_20, &frame.slot_28);
  GT_STORE_P(frame.slot_2c , (void *) FUN_0035e344(0x10));
  temp_ptr = ((u8 *) data_ptr) + 0x20;
  GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9g_b14_00_003a02d0_ptr, frame.slot_2c))[1], (void *) ((void *) ((__INTPTR_TYPE__) 1)));
  if (data_ptr == 0)
  {
    temp_ptr = 0;
  }
  GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9g_b14_00_003a02d0_ptr, frame.slot_2c))[3], (void *) data_ptr);
  GT_STORE_P(GT_LOAD_P(LocalView_p2r9g_b14_00_003a02d0_ptr, frame.slot_2c)->ptr_0 , (Vtable_003a02d0_ptr *) gen_tbl_004bbbf8);
  GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9g_b14_00_003a02d0_ptr, frame.slot_2c))[2], (void *) ((void *) ((__INTPTR_TYPE__) 1)));
  FUN_00393820(&frame.slot_2c, temp_ptr, data_ptr);
  FUN_000acc18(data_ptr);
  object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b14_00_003a02d0_ptr, frame.slot_2c);
  if ((GT_LOAD_P(LocalView_p2r9g_b14_00_003a02d0_ptr, frame.slot_2c) != 0) && ((aux_ptr = (void *) GT_LOAD_P(void, ((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9g_b14_00_003a02d0_ptr, frame.slot_2c))[1]), GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9g_b14_00_003a02d0_ptr, frame.slot_2c))[1], (void *) ((void *) (((u8 *) aux_ptr) + (-1)))), aux_ptr == ((void *) ((__INTPTR_TYPE__) 1)))))
  {
    GT_LOAD_FN(Vcall_003a02d0_1, GT_LOAD_P(Vtable_003a02d0_obj1, ((LocalView_p2r9g_b14_00_003a02d0_obj1 *) GT_LOAD_P(LocalView_p2r9g_b14_00_003a02d0_ptr, frame.slot_2c))->ptr_0)->ptr_8)(GT_LOAD_P(LocalView_p2r9g_b14_00_003a02d0_ptr, frame.slot_2c));
    aux_ptr = (void *) GT_LOAD_P(u8, object_ptr->ptr_8);
    GT_STORE_P(object_ptr->ptr_8 , (void *) (((u8 *) aux_ptr) + (-1)));
    if (aux_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
    {
      GT_LOAD_FN(Vcall_003a02d0_1, GT_LOAD_P(Vtable_003a02d0_ptr, object_ptr->ptr_0)->ptr_c)(object_ptr);
    }
  }
  object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b14_00_003a02d0_ptr, frame.slot_1c);
  if ((GT_LOAD_P(LocalView_p2r9g_b14_00_003a02d0_ptr, frame.slot_1c) != 0) && ((aux_ptr = (void *) GT_LOAD_P(void, ((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9g_b14_00_003a02d0_ptr, frame.slot_1c))[1]), GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9g_b14_00_003a02d0_ptr, frame.slot_1c))[1], (void *) ((void *) (((u8 *) aux_ptr) + (-1)))), aux_ptr == ((void *) ((__INTPTR_TYPE__) 1)))))
  {
    GT_LOAD_FN(Vcall_003a02d0_1, GT_LOAD_P(Vtable_003a02d0_obj2, ((LocalView_p2r9g_b14_00_003a02d0_obj2 *) GT_LOAD_P(LocalView_p2r9g_b14_00_003a02d0_ptr, frame.slot_1c))->ptr_0)->ptr_8)(GT_LOAD_P(LocalView_p2r9g_b14_00_003a02d0_ptr, frame.slot_1c));
    aux_ptr = (void *) GT_LOAD_P(u8, object_ptr->ptr_8);
    GT_STORE_P(object_ptr->ptr_8 , (void *) (((u8 *) aux_ptr) + (-1)));
    if (aux_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
    {
      GT_LOAD_FN(Vcall_003a02d0_1, GT_LOAD_P(Vtable_003a02d0_ptr, object_ptr->ptr_0)->ptr_c)(object_ptr);
    }
  }
  object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b14_00_003a02d0_ptr, frame.slot_24);
  if ((GT_LOAD_P(LocalView_p2r9g_b14_00_003a02d0_ptr, frame.slot_24) != 0) && ((aux_ptr = (void *) GT_LOAD_P(void, ((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9g_b14_00_003a02d0_ptr, frame.slot_24))[1]), GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9g_b14_00_003a02d0_ptr, frame.slot_24))[1], (void *) ((void *) (((u8 *) aux_ptr) + (-1)))), aux_ptr == ((void *) ((__INTPTR_TYPE__) 1)))))
  {
    GT_LOAD_FN(Vcall_003a02d0_1, GT_LOAD_P(Vtable_003a02d0_obj3, ((LocalView_p2r9g_b14_00_003a02d0_obj3 *) GT_LOAD_P(LocalView_p2r9g_b14_00_003a02d0_ptr, frame.slot_24))->ptr_0)->ptr_8)(GT_LOAD_P(LocalView_p2r9g_b14_00_003a02d0_ptr, frame.slot_24));
    aux_ptr = (void *) GT_LOAD_P(u8, object_ptr->ptr_8);
    GT_STORE_P(object_ptr->ptr_8 , (void *) (((u8 *) aux_ptr) + (-1)));
    if (aux_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
    {
      GT_LOAD_FN(Vcall_003a02d0_1, GT_LOAD_P(Vtable_003a02d0_ptr, object_ptr->ptr_0)->ptr_c)(object_ptr);
    }
  }
  return;
}
