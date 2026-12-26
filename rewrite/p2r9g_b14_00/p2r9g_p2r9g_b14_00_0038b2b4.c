/* GT PSP EBOOT 0x0038b2b4 - leaf helper */
#include "p2r9g_b14_00.h"
Arg0Object_51fe67 *p2r9g_p2r9g_b14_00_0038b2b4(Arg0Object_51fe67 *object, u32 value2, void *value3, void *value4, void *value5)
{
  Frame_0038b2b4 frame;
  LocalView_p2r9g_b14_00_0038b2b4_ptr *object_ptr;
  void *aux_ptr;
  void *temp_ptr;
  void *call_ptr;
  (void) value2;
  call_ptr = (void *) FUN_0038b080(value3);
  if (call_ptr == 0)
  {
    object->s32_0 = 0;
    object->s32_4 = 0;
  }
  else
  {
    call_ptr = (void *) FUN_0035e344(0x48);
    FUN_0009b1dc(call_ptr, value3, value4, value5, 0, 0);
    frame.slot_28 = (s32) ((__INTPTR_TYPE__) call_ptr);
    GT_STORE_P(frame.slot_24 , (void *) FUN_0035e344(0x10));
    GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9g_b14_00_0038b2b4_ptr, frame.slot_24))[1], (void *) ((void *) ((__INTPTR_TYPE__) 1)));
    GT_STORE_P(GT_LOAD_P(LocalView_p2r9g_b14_00_0038b2b4_ptr, frame.slot_24)->ptr_0 , (Vtable_0038b2b4_ptr *) gen_tbl_004bb458);
    GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9g_b14_00_0038b2b4_ptr, frame.slot_24))[2], (void *) ((void *) ((__INTPTR_TYPE__) 1)));
    GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9g_b14_00_0038b2b4_ptr, frame.slot_24))[3], (void *) call_ptr);
    FUN_0038a380(&frame.slot_24, call_ptr, call_ptr);
    frame.slot_30 = frame.slot_28;
    GT_STORE_P(frame.slot_2c , (void *) GT_LOAD_P(LocalView_p2r9g_b14_00_0038b2b4_ptr, frame.slot_24));
    if (GT_LOAD_P(LocalView_p2r9g_b14_00_0038b2b4_ptr, frame.slot_24) != 0)
    {
      ((u32 *) GT_LOAD_P(LocalView_p2r9g_b14_00_0038b2b4_ptr, frame.slot_24))[1] = ((u32 *) GT_LOAD_P(LocalView_p2r9g_b14_00_0038b2b4_ptr, frame.slot_24))[1] + 1;
    }
    FUN_0009a258(frame.slot_28, &frame.slot_30);
    object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b14_00_0038b2b4_ptr, frame.slot_2c);
    if ((GT_LOAD_P(LocalView_p2r9g_b14_00_0038b2b4_ptr, frame.slot_2c) != 0) && ((aux_ptr = (void *) GT_LOAD_P(void, ((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9g_b14_00_0038b2b4_ptr, frame.slot_2c))[1]), GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9g_b14_00_0038b2b4_ptr, frame.slot_2c))[1], (void *) ((void *) (((u8 *) aux_ptr) + (-1)))), aux_ptr == ((void *) ((__INTPTR_TYPE__) 1)))))
    {
      GT_LOAD_FN(Vcall_0038b2b4_1, GT_LOAD_P(Vtable_0038b2b4_obj1, ((LocalView_p2r9g_b14_00_0038b2b4_obj1 *) GT_LOAD_P(LocalView_p2r9g_b14_00_0038b2b4_ptr, frame.slot_2c))->ptr_0)->ptr_8)(GT_LOAD_P(LocalView_p2r9g_b14_00_0038b2b4_ptr, frame.slot_2c));
      aux_ptr = (void *) GT_LOAD_P(u8, object_ptr->ptr_8);
      GT_STORE_P(object_ptr->ptr_8 , (void *) (((u8 *) aux_ptr) + (-1)));
      if (aux_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
      {
        GT_LOAD_FN(Vcall_0038b2b4_1, GT_LOAD_P(Vtable_0038b2b4_ptr, object_ptr->ptr_0)->ptr_c)(object_ptr);
      }
    }
    object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b14_00_0038b2b4_ptr, frame.slot_24);
    GT_STORE_P(object->ptr_4 , (void *) GT_LOAD_P(LocalView_p2r9g_b14_00_0038b2b4_ptr, frame.slot_24));
    object->s32_0 = frame.slot_28;
    if (GT_LOAD_P(LocalView_p2r9g_b14_00_0038b2b4_ptr, frame.slot_24) != 0)
    {
      ((u32 *) GT_LOAD_P(LocalView_p2r9g_b14_00_0038b2b4_ptr, frame.slot_24))[1] = ((u32 *) GT_LOAD_P(LocalView_p2r9g_b14_00_0038b2b4_ptr, frame.slot_24))[1] + 1;
      if ((GT_LOAD_P(LocalView_p2r9g_b14_00_0038b2b4_ptr, frame.slot_24) != 0) && ((aux_ptr = (void *) GT_LOAD_P(void, ((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9g_b14_00_0038b2b4_ptr, frame.slot_24))[1]), GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9g_b14_00_0038b2b4_ptr, frame.slot_24))[1], (void *) ((void *) (((u8 *) aux_ptr) + (-1)))), aux_ptr == ((void *) ((__INTPTR_TYPE__) 1)))))
      {
        GT_LOAD_FN(Vcall_0038b2b4_1, GT_LOAD_P(Vtable_0038b2b4_obj2, ((LocalView_p2r9g_b14_00_0038b2b4_obj2 *) GT_LOAD_P(LocalView_p2r9g_b14_00_0038b2b4_ptr, frame.slot_24))->ptr_0)->ptr_8)(GT_LOAD_P(LocalView_p2r9g_b14_00_0038b2b4_ptr, frame.slot_24));
        aux_ptr = (void *) GT_LOAD_P(u8, object_ptr->ptr_8);
        GT_STORE_P(object_ptr->ptr_8 , (void *) (((u8 *) aux_ptr) + (-1)));
        if (aux_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
        {
          GT_LOAD_FN(Vcall_0038b2b4_1, GT_LOAD_P(Vtable_0038b2b4_ptr, object_ptr->ptr_0)->ptr_c)(object_ptr);
        }
      }
    }
  }
  return object;
}
