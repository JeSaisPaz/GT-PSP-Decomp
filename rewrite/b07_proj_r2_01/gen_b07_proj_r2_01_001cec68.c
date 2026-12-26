/* GT PSP EBOOT 0x001cec68 - leaf helper */
#include "b07_proj_r2_01.h"
s32 gen_b07_proj_r2_01_001cec68(Arg0Object_48ce11 *value, u32 value2, Arg2Object_cbc33f *value3)
{
  Frame_001cec68 frame;
  u8 state;
  s32 offset;
  s32 status;
  u32 result;
  u32 call_result;
  offset = fn_str_onkeypress_0016ad94(value, value2, value3);
  if (offset != 0)
  {
    return offset;
  }
  call_result = value3->u32_28;
  offset = FUN_001c9228(value, call_result);
  if (offset == 0)
  {
    offset = FUN_001c8960(value, call_result);
    if (offset == 0)
    {
      offset = value->s32_198;
      goto label_1;
    }
    state = value3->u8_3c;
  }
  else
  {
    state = value3->u8_3c;
  }
  offset = value->s32_198;
  if (state == '\0')
  {
    value->s32_1a8 = offset;
  }
  label_1:
  offset = offset - value->s32_1a8;

  if (offset < (-offset))
  {
    offset = -offset;
  }
  if (offset < 10)
  {
    result = value->u32_12c;
  }
  else
  {
    result = value->u32_130;
  }
  FUN_003304e0(gen_arru8_004f1134);
  offset = FUN_001c9228(value, call_result);
  if (offset == 0)
  {
    status = FUN_001c8960(value, call_result);
    offset = 0;
    if (status != 0)
    {
      offset = FUN_8702_001cbab8(value, result);
    }
  }
  else
  {
    offset = FUN_8702_001cb9d4(value, result);
  }
  FUN_0033057c(gen_arru8_004f1134);
  if (offset == 0)
  {
    offset = 0;
    value->u32_1a8 = value->u32_198;
  }
  else
  {
    FUN_001ce91c(value, value2);
    value->u32_1c0 = 1;
    FUN_00384f44(frame.slot_28, ((void *) value) + 0x150);
    offset = *((s32 *) (GT_LOAD_P(u8, frame.slot_28[0]) + (-0xc)));
    if (offset == 0)
    {
      offset = FUN_192f_001b94dc(value);
      if (offset != 0)
      {
        FUN_70d5_003815e0(frame.slot_28, offset + 0x128);
      }
      offset = *((s32 *) (GT_LOAD_P(u8, frame.slot_28[0]) + (-0xc)));
    }
    if (offset != 0)
    {
      FUN_00232c3c(&frame.slot_2c);
      if (frame.slot_2c == 0)
      {
        FUN_6c6e_00257b7c(gen_str_004a2a5c, GT_LOAD_P(u8, frame.slot_28[0]));
      }
      FUN_00230da8(frame.slot_2c, GT_LOAD_P(u8, frame.slot_28[0]));
      FUN_4202_002579ec(&frame.slot_2c);
    }
    if ((GT_LOAD_P(u8, frame.slot_28[0]) + (-0xc)) == gen_arru8_00570fd0)
    {
      offset = 1;
    }
    else
    {
      offset = FUN_0035c804(GT_LOAD_P(u8, frame.slot_28[0]) + (-4), 0xffffffff);
      if (offset < 1)
      {
        FUN_0038142c(GT_LOAD_P(u8, frame.slot_28[0]) + (-0xc), frame.slot_30);
        offset = 1;
      }
      else
      {
        offset = 1;
      }
    }
  }
  status = FUN_001c9228(value, call_result);
  if (status == 0)
  {
    status = FUN_001c8960(value, call_result);
    if (status == 0)
    {
      return offset;
    }
    state = value3->u8_3c;
  }
  else
  {
    state = value3->u8_3c;
  }
  if (state != '\0')
  {
    offset = 1;
  }
  return offset;
}
