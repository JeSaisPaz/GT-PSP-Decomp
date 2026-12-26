/* GT PSP EBOOT 0x001b6f40 - leaf helper */
#include "p2r9g_b06_00.h"
void p2r9g_p2r9g_b06_00_001b6f40(void *value, Arg1Object_9eba0d *object2)
{
  Frame_001b6f40 frame;
  s32 state;
  u32 result;
  FnPtr_001b6f40_ptr data_word;
  void *aux_ptr;
  Vtable_001b6f40_tmp3 *object_ptr;
  u8 *value_bytes = (u8 *) value;
  if ((*((s32 *) (((u8 *) GT_LOAD_P(void, object2->voidptr_0)) + (-0xc)))) == 0)
  {
    FUN_002656e4(frame.slot_50);
    FUN_0026623c((void *) (value_bytes + 0x58), frame.slot_50);
    FUN_00265d68(frame.slot_50);
  }
  else
  {
    state = FUN_00277dbc(value);
    if (state != 0)
    {
      FUN_00259438(&frame.slot_4c);
      result = FUN_192f_00277cc0(value);
      FUN_aca6_002795fc(state, &frame.slot_4c, result);
      if (frame.slot_4c != 0)
      {
        state = FUN_001b69b4(value);
        if (state == 0)
        {
          FUN_00265654(frame.slot_60, object2);
          FUN_0026623c((void *) (value_bytes + 0x58), frame.slot_60);
          FUN_00265d68(frame.slot_60);
        }
        else
        {
          aux_ptr = value_bytes + 0x58;
          FUN_0026572c(&frame.slot_48, aux_ptr);
          FUN_00265654(&frame.slot_44, object2);
          FUN_00259438(&frame.slot_40);
          FUN_f34c_002795fc(state, &frame.slot_40, &frame.slot_48);
          if (GT_LOAD_P(LocalView_p2r9g_b06_00_001b6f40_obj1, frame.slot_40) == 0)
          {
            if (frame.slot_48 != frame.slot_44)
            {
              FUN_e187_0026623c(aux_ptr, &frame.slot_44);
            }
            FUN_0027a6e0(state, aux_ptr, &frame.slot_4c);
          }
          else
          {
            FUN_00272aa0(frame.slot_3c);
            if (GT_LOAD_P(LocalView_p2r9g_b06_00_001b6f40_obj1, frame.slot_40) == 0)
            {
              FUN_00257b7c(gen_str_004a1ca0);
            }
            object_ptr = GT_LOAD_P(void, ((GT_PTR32(void) *) (GT_LOAD_P(LocalView_p2r9g_b06_00_001b6f40_obj1, frame.slot_40)))[0]);
            data_word = (FnPtr_001b6f40_ptr) ((__INTPTR_TYPE__) GT_LOAD_FN(FnPtr_001b6f40_ptr, object_ptr->ptr_1c));
            FUN_00272aa0(frame.slot_54);
            (*data_word)(GT_LOAD_P(LocalView_p2r9g_b06_00_001b6f40_obj1, frame.slot_40), frame.slot_3c, frame.slot_54);
            FUN_002579ec(frame.slot_54);
            if (frame.slot_3c[0] == ((u32) ((__UINTPTR_TYPE__) value)))
            {
              if (frame.slot_48 != frame.slot_44)
              {
                FUN_00257a28(value);
                FUN_3d38_00279e18(state, &frame.slot_48);
                FUN_56fb_0027b5fc(frame.slot_58, state, &frame.slot_44);
                FUN_0026623c(aux_ptr, frame.slot_58);
                FUN_00265d68(frame.slot_58);
                FUN_0027a6e0(state, aux_ptr, &frame.slot_4c);
                FUN_4202_00257970(value);
              }
            }
            else
            {
              FUN_56fb_0027b5fc(frame.slot_5c, state, &frame.slot_44);
              FUN_0026623c(aux_ptr, frame.slot_5c);
              FUN_00265d68(frame.slot_5c);
              FUN_0027a6e0(state, aux_ptr, &frame.slot_4c);
            }
            FUN_4202_002579ec(frame.slot_3c);
          }
          FUN_002579ec(&frame.slot_40);
          FUN_4202_00265d68(&frame.slot_44);
          FUN_4202_00265d68(&frame.slot_48);
        }
      }
      FUN_4202_002579ec(&frame.slot_4c);
    }
  }
  return;
}
