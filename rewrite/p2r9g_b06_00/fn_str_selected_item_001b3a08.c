/* GT PSP EBOOT 0x001b3a08 - leaf helper */
#include "p2r9g_b06_00.h"
void fn_str_selected_item_001b3a08(Arg0Object_4500be *object, u32 value2)
{
  Frame_001b3a08 frame;
  LocalView_p2r9g_b06_00_001b3a08_ptr *object_ptr;
  s32 *aux_ptr;
  void *temp_ptr;
  void *call_ptr;
  FnPtr_001b3a08_ptr3 word;
  Vtable_001b3a08_tmp2 *item_ptr;
  temp_ptr = (void *) FUN_001b1e10(object);
  if (temp_ptr != 0)
  {
    if (object->u8_15a != '\0')
    {
      FUN_00165160(&frame.slot_40);
      FUN_00265b3c(frame.slot_44, gen_str_004a19bc);
      FUN_00277fd0(object, &frame.slot_40, frame.slot_44);
      FUN_00265d68(frame.slot_44);
      FUN_00273444(frame.slot_48, temp_ptr);
      FUN_00165244(&frame.slot_3c, frame.slot_48);
      FUN_002579ec(frame.slot_48);
      object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b06_00_001b3a08_ptr, frame.slot_3c);
      if (GT_LOAD_P(LocalView_p2r9g_b06_00_001b3a08_ptr, frame.slot_3c) == 0)
      {
        FUN_00257b7c(gen_str_004a19e4);
      }
      item_ptr = GT_LOAD_P(void, ((GT_PTR32(void) *) (GT_LOAD_P(LocalView_p2r9g_b06_00_001b3a08_ptr, frame.slot_3c)))[0]);
      word = (FnPtr_001b3a08_ptr3) ((__INTPTR_TYPE__) GT_LOAD_FN(FnPtr_001b3a08_ptr3, item_ptr->ptr_108));
      FUN_00381eb8(&frame.slot_4c, gen_str_004a19bc, frame.slot_4f);
      (*word)(object_ptr, &frame.slot_4c);
      if (GenNeedsDestroy(GT_LOAD_P(u8, frame.slot_4c), gen_arru8_00570fd0))
      {
        FUN_0038142c(GT_LOAD_P(u8, frame.slot_4c) + (-0xc), &frame.slot_50);
      }
      object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b06_00_001b3a08_ptr, frame.slot_3c);
      if (GT_LOAD_P(LocalView_p2r9g_b06_00_001b3a08_ptr, frame.slot_3c) == 0)
      {
        FUN_00257b7c(gen_str_004a19e4);
      }
      frame.slot_34 = 0;
      frame.slot_38 = 0;
      FUN_001669c4(object_ptr, &frame.slot_34, &frame.slot_38, 0, 0);
      object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b06_00_001b3a08_ptr, frame.slot_3c);
      if (GT_LOAD_P(LocalView_p2r9g_b06_00_001b3a08_ptr, frame.slot_3c) == 0)
      {
        FUN_00257b7c(gen_str_004a19e4);
      }
      FUN_001647d8(object_ptr, 0);
      object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b06_00_001b3a08_ptr, frame.slot_3c);
      if (GT_LOAD_P(LocalView_p2r9g_b06_00_001b3a08_ptr, frame.slot_3c) == 0)
      {
        FUN_00257b7c(gen_str_004a19e4);
        call_ptr = (void *) ((__INTPTR_TYPE__) 0x3c020000);
      }
      else
      {
        call_ptr = (void *) GT_LOAD_P(void, ((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9g_b06_00_001b3a08_ptr, frame.slot_3c))[0x38]);
      }
      aux_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b06_00_001b3a08_ptr, frame.slot_3c);
      GT_STORE_P(object_ptr->voidptr_e0 , (void *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) call_ptr)) & 0xfffdffff)));
      if (GT_LOAD_P(LocalView_p2r9g_b06_00_001b3a08_ptr, frame.slot_3c) == 0)
      {
        FUN_00257b7c(gen_str_004a19e4);
      }
      FUN_00166824(aux_ptr, 1);
      object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b06_00_001b3a08_ptr, frame.slot_3c);
      if (GT_LOAD_P(LocalView_p2r9g_b06_00_001b3a08_ptr, frame.slot_3c) == 0)
      {
        FUN_00257b7c(gen_str_004a19e4);
      }
      FUN_001623bc(object_ptr, 1);
      if (frame.slot_40 != 0)
      {
        GT_LOAD_FN(Vcall_001b3a08_1, GT_LOAD_P(Vtable_001b3a08_object, object->ptr_0)->ptr_234)(object, value2);
      }
      GT_LOAD_FN(Vcall_001b3a08_2, GT_LOAD_P(Vtable_001b3a08_object, object->ptr_0)->ptr_230)(object, value2, GT_LOAD_P(LocalView_p2r9g_b06_00_001b3a08_ptr, frame.slot_3c), object->s32_120);
      FUN_001b2344(GT_LOAD_P(LocalView_p2r9g_b06_00_001b3a08_ptr, frame.slot_3c));
      FUN_002579ec(&frame.slot_3c);
      FUN_4202_002579ec(&frame.slot_40);
    }
    FUN_001b1c4c(object, temp_ptr);
  }
  return;
}
