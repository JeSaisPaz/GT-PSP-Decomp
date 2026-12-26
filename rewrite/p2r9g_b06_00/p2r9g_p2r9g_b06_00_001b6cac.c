/* GT PSP EBOOT 0x001b6cac - leaf helper */
#include "p2r9g_b06_00.h"
void p2r9g_p2r9g_b06_00_001b6cac(Arg0Object_e07d12 *value, Arg1Object_9eba0d *object2)
{
  Frame_001b6cac frame;
  void *aux_ptr;
  FnPtr_001b6cac_ptr data_word;
  void *temp_ptr;
  Vtable_001b6cac_tmp2 *object_ptr;
  temp_ptr = (void *) GT_LOAD_P(void, value->voidptr_4c);
  if (((*((s32 *) (((u8 *) GT_LOAD_P(void, object2->voidptr_0)) + (-0xc)))) == 0) || (temp_ptr == 0))
  {
    FUN_00265654(frame.slot_60, object2);
    FUN_00277cc8(value, frame.slot_60);
    FUN_00265d68(frame.slot_60);
  }
  else
  {
    aux_ptr = (void *) FUN_00277cc0(value);
    FUN_0026572c(&frame.slot_44, aux_ptr);
    FUN_00265654(&frame.slot_40, object2);
    FUN_00259438(&frame.slot_3c);
    FUN_002795fc(temp_ptr, &frame.slot_3c, &frame.slot_44);
    if (GT_LOAD_P(LocalView_p2r9g_b06_00_001b6cac_obj1, frame.slot_3c) == 0)
    {
      if (frame.slot_44 != frame.slot_40)
      {
        FUN_00277cc8(value, &frame.slot_40);
      }
      FUN_00214f14(frame.slot_5c, value);
      FUN_002785c8(temp_ptr, frame.slot_5c);
      FUN_002579ec(frame.slot_5c);
    }
    else
    {
      FUN_00272aa0(frame.slot_38);
      if (GT_LOAD_P(LocalView_p2r9g_b06_00_001b6cac_obj1, frame.slot_3c) == 0)
      {
        FUN_00257b7c(gen_str_004a1ca0);
      }
      object_ptr = GT_LOAD_P(void, ((GT_PTR32(void) *) (GT_LOAD_P(LocalView_p2r9g_b06_00_001b6cac_obj1, frame.slot_3c)))[0]);
      data_word = (FnPtr_001b6cac_ptr) ((__INTPTR_TYPE__) GT_LOAD_FN(FnPtr_001b6cac_ptr, object_ptr->ptr_1c));
      FUN_00272aa0(frame.slot_48);
      (*data_word)(GT_LOAD_P(LocalView_p2r9g_b06_00_001b6cac_obj1, frame.slot_3c), frame.slot_38, frame.slot_48);
      FUN_002579ec(frame.slot_48);
      if (frame.slot_38[0] == ((u32) ((__UINTPTR_TYPE__) value)))
      {
        if (frame.slot_44 != frame.slot_40)
        {
          FUN_00257a28(value);
          FUN_00279e18(temp_ptr, &frame.slot_44);
          FUN_0027b5fc(frame.slot_4c, temp_ptr, &frame.slot_40);
          FUN_00277cc8(value, frame.slot_4c);
          FUN_00265d68(frame.slot_4c);
          FUN_00214f14(frame.slot_50, value);
          FUN_002785c8(temp_ptr, frame.slot_50);
          FUN_002579ec(frame.slot_50);
          FUN_00257970(value);
        }
      }
      else
      {
        FUN_0027b5fc(frame.slot_54, temp_ptr, &frame.slot_40);
        FUN_00277cc8(value, frame.slot_54);
        FUN_00265d68(frame.slot_54);
        FUN_00214f14(frame.slot_58, value);
        FUN_002785c8(temp_ptr, frame.slot_58);
        FUN_002579ec(frame.slot_58);
      }
      FUN_4202_002579ec(frame.slot_38);
    }
    FUN_002579ec(&frame.slot_3c);
    FUN_4202_00265d68(&frame.slot_40);
    FUN_4202_00265d68(&frame.slot_44);
  }
  return;
}
