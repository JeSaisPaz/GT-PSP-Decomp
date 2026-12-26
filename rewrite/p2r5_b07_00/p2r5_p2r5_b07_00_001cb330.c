/* GT PSP EBOOT 0x001cb330 - leaf helper */
#include "p2r5_b07_00.h"
void p2r5_p2r5_b07_00_001cb330(Arg0Object_5542f0 *value, void *value2, s32 value3, s32 *object4)
{
  Frame_001cb330 frame;
  LocalView_p2r5_b07_00_001cb330_tmp *object_ptr;
  u32 result;
  u32 word;
  s32 *aux_ptr;
  LocalView_p2r5_b07_00_001cb330_tmp *state;
  state = (LocalView_p2r5_b07_00_001cb330_tmp *) FUN_001ca09c(value, value2);
  if (state != 0)
  {
    FUN_003304e0(gen_arru8_004f1134);
    state = (LocalView_p2r5_b07_00_001cb330_tmp *) FUN_1250_001ca1f4(value, value2);
    if ((*object4) == state->s32_c)
    {
      FUN_0033057c(gen_arru8_004f1134);
    }
    else
    {
      FUN_0033057c(gen_arru8_004f1134);
      if ((*object4) != 0)
      {
        thunk_FUN_2081_00257a78(frame.slot_2c, object4);
        object_ptr = GT_LOAD_P(LocalView_p2r5_b07_00_001cb330_tmp, frame.slot_2c[0]);
        if (GT_LOAD_P(LocalView_p2r5_b07_00_001cb330_tmp, frame.slot_2c[0]) == 0)
        {
          FUN_00257b7c(gen_str_004a2984);
        }
        FUN_001b66cc(object_ptr, ((void *) value) + 0xe8);
        object_ptr = GT_LOAD_P(LocalView_p2r5_b07_00_001cb330_tmp, frame.slot_2c[0]);
        if (GT_LOAD_P(LocalView_p2r5_b07_00_001cb330_tmp, frame.slot_2c[0]) == 0)
        {
          FUN_00257b7c(gen_str_004a2984);
        }
        result = FUN_001cb134(value, value2);
        FUN_001647d8(object_ptr, result);
        object_ptr = GT_LOAD_P(LocalView_p2r5_b07_00_001cb330_tmp, frame.slot_2c[0]);
        if (GT_LOAD_P(LocalView_p2r5_b07_00_001cb330_tmp, frame.slot_2c[0]) == 0)
        {
          FUN_00257b7c(gen_str_004a2984);
        }
        result = FUN_001cb084(value, value2);
        FUN_00164850(object_ptr, result);
        object_ptr = GT_LOAD_P(LocalView_p2r5_b07_00_001cb330_tmp, frame.slot_2c[0]);
        if (GT_LOAD_P(LocalView_p2r5_b07_00_001cb330_tmp, frame.slot_2c[0]) == 0)
        {
          FUN_00257b7c(gen_str_004a2984);
          word = 0xae028504;
        }
        else
        {
          word = GT_LOAD_P(LocalView_p2r5_b07_00_001cb330_tmp, frame.slot_2c[0])->u32_60;
        }
        object_ptr->u32_60 = word | 8;
        if (value3 != 0)
        {
          if (GT_LOAD_P(LocalView_p2r5_b07_00_001cb330_tmp, frame.slot_2c[0]) == 0)
          {
            FUN_00257b7c(gen_str_004a2984);
          }
          FUN_001b6a60(GT_LOAD_P(LocalView_p2r5_b07_00_001cb330_tmp, frame.slot_2c[0]), value3);
        }
        FUN_002579ec(frame.slot_2c);
      }
      thunk_FUN_15a5_00257ab8(&frame.slot_30, gen_arrs32_004f2ed8);
      FUN_003304e0(gen_arru8_004f1134);
      state = (LocalView_p2r5_b07_00_001cb330_tmp *) FUN_1250_001ca1f4(value, value2);
      aux_ptr = &state->s32_c;
      if ((&frame.slot_30) != aux_ptr)
      {
        FUN_56a5_00257ad8(&frame.slot_30, state->u32_c);
      }
      if (object4 == aux_ptr)
      {
        object_ptr = GT_LOAD_P(LocalView_p2r5_b07_00_001cb330_tmp, value->ptr_198);
      }
      else
      {
        FUN_f599_00257ad8(aux_ptr, *object4);
        object_ptr = GT_LOAD_P(LocalView_p2r5_b07_00_001cb330_tmp, value->ptr_198);
      }
      if (value2 == object_ptr)
      {
        value->u32_1c0 = 1;
      }
      FUN_0033057c(gen_arru8_004f1134);
      if (frame.slot_30 != 0)
      {
        if (value3 != 0)
        {
          FUN_fix223ba9_001b64d8(frame.slot_30, value3);
        }
        if (frame.slot_30 == 0)
        {
          FUN_00257b7c(gen_str_004a2984);
        }
        FUN_caf3_001b66cc(frame.slot_30, 0);
      }
      FUN_4202_002579ec(&frame.slot_30);
    }
  }
  return;
}
