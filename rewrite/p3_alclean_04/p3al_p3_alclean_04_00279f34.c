/* GT PSP EBOOT 0x00279f34 - leaf helper */
#include "p3_alclean_04.h"
void p3al_p3_alclean_04_00279f34(void *value, Arg1Object_31e67e *object2)
{
  Frame_00279f34 frame;
  u32 result;
  s32 offset;
  void *cursor;
  void *aux_ptr;
  s32 state;
  s32 call_result;
  if (((u32) ((object2->s32_4 - object2->s32_0) >> 2)) < 2)
  {
    FUN_00259438(&frame.slot_5c);
    FUN_00279710(&frame.slot_58, value, &frame.slot_5c, object2);
    if (frame.slot_5c != 0)
    {
      if (frame.slot_58 == 0)
      {
        FUN_00257b7c(gen_str_004ad360);
      }
      if (frame.slot_5c == 0)
      {
        FUN_00257b7c(gen_str_004ad358);
      }
      result = FUN_656a_00259444(frame.slot_5c);
      FUN_00279e18(frame.slot_58, result);
    }
    FUN_4202_002579ec(&frame.slot_58);
    FUN_4202_002579ec(&frame.slot_5c);
  }
  else
  {
    offset = FUN_192f_002719bc(object2);
    call_result = offset * 4;
    if (offset == 1)
    {
      FUN_00259438(&frame.slot_58);
      FUN_00279a34(&frame.slot_5c, value, &frame.slot_58, object2);
      if (frame.slot_58 != 0)
      {
        if (frame.slot_5c == 0)
        {
          FUN_00257b7c(gen_str_004ad360);
        }
        if (frame.slot_58 == 0)
        {
          FUN_00257b7c(gen_str_004ad358);
        }
        result = FUN_656a_00259444(frame.slot_58);
        FUN_00279e18(frame.slot_5c, result);
      }
      FUN_4202_002579ec(&frame.slot_5c);
      FUN_4202_002579ec(&frame.slot_58);
    }
    else
    {
      GT_STORE_P(frame.slot_54 , 0);
      state = offset + (-1);
      GT_STORE_P(frame.slot_50 , 0);
      GT_STORE_P(frame.slot_4c , 0);
      cursor = FUN_00257c20(call_result, 4);
      GT_STORE_P(frame.slot_4c , ((u32) call_result) + cursor);
      GT_STORE_P(frame.slot_54 , cursor);
      GT_STORE_P(frame.slot_50 , cursor);
      FUN_002656e4(frame.slot_6c);
      FUN_004211d0(cursor, offset, frame.slot_6c, frame.slot_6f);
      FUN_00265d68(frame.slot_6c);
      GT_STORE_P(frame.slot_50 , ((u32) call_result) + GT_LOAD_P(void, frame.slot_54));
      FUN_0026623c(GT_LOAD_P(void, frame.slot_54), gen_arrs32_004f2fdc);
      if (0 < state)
      {
        offset = 0;
        do
        {
          offset = offset + 1;
          aux_ptr = GT_LOAD_P(void, frame.slot_54) + (offset * 4);
          FUN_002719e0(frame.slot_60, object2, offset - 1);
          FUN_b3b3_0026623c(aux_ptr, frame.slot_60);
          FUN_00265d68(frame.slot_60);
        }
        while (offset != state);
      }
      FUN_00272744(frame.slot_48, &frame.slot_54);
      FUN_00272aa0(&frame.slot_5c);
      FUN_00279bb0(value, &frame.slot_5c, frame.slot_48);
      thunk_FUN_00257ab8(&frame.slot_58, gen_arrs32_004f2ed8);
      offset = FUN_0027828c(&frame.slot_58, &frame.slot_5c);
      if (offset != 0)
      {
        FUN_1bdc_002719e0(&frame.slot_64, object2, state);
        offset = gen_data_004f2fa0;
        FUN_4202_00265d68(&frame.slot_64);
        if (frame.slot_64 == offset)
        {
          if (frame.slot_58 == 0)
          {
            FUN_00257b7c(gen_str_004ad360);
          }
          FUN_5ca4_0027924c(frame.slot_58);
        }
        else
        {
          if (frame.slot_58 == 0)
          {
            FUN_00257b7c(gen_str_004ad360);
          }
          FUN_1bdc_002719e0(frame.slot_68, object2, state);
          FUN_650c_00279e18(frame.slot_58, frame.slot_68);
          FUN_00265d68(frame.slot_68);
        }
      }
      FUN_4202_002579ec(&frame.slot_58);
      FUN_4202_002579ec(&frame.slot_5c);
      FUN_00271a88(frame.slot_48);
      FUN_00420f04(GT_LOAD_P(void, frame.slot_54), GT_LOAD_P(void, frame.slot_50), &frame.slot_70);
      if (GT_LOAD_P(void, frame.slot_54) != 0)
      {
        thunk_FUN_00331254(GT_LOAD_P(void, frame.slot_54), ((((u8 *) GT_LOAD_P(void, frame.slot_4c)) - ((u8 *) GT_LOAD_P(void, frame.slot_54))) >> 2) << 2, 4);
      }
    }
  }
  return;
}
