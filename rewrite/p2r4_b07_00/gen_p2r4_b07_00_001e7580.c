/* GT PSP EBOOT 0x001e7580 - leaf helper */
#include "p2r4_b07_00.h"
s32 gen_p2r4_b07_00_001e7580(Arg0Object_4fe19e *value, u32 value2, Arg2Object_93a16c *value3)
{
  Frame_001e7580 frame;
  u8 state;
  s32 status;
  s32 offset;
  s32 delta;
  u32 result;
  u32 call_result;
  s32 distance;
  status = fn_str_onkeypress_0016ad94(value, value2, value3);
  if (status != 0)
  {
    return status;
  }
  distance = value3->s32_28;
  if (distance == 0xfee6)
  {
    label_1:
    state = value3->u8_3c;

    label_2:
    if (state == '\0')
    {
      call_result = FUN_192f_001e0ea0(value);
      value->u32_1ac = call_result;
      delta = value->s32_1ac;
    }
    else
    {
      delta = value->s32_1ac;
    }

    if (delta < 0)
    {
      call_result = value->u32_12c;
    }
    else
    {
      offset = FUN_192f_001e0ea0(value);
      offset = offset - delta;
      if (offset < (-offset))
      {
        offset = -offset;
      }
      if (offset < 10)
      {
        call_result = value->u32_12c;
      }
      else
      {
        call_result = value->u32_130;
      }
    }
  }
  else
  {
    if (0xfee6 < distance)
    {
      if ((distance != 0xff51) && (distance != 0xff96))
        goto label_3;
      goto label_1;
    }
    if (distance == 0xfee4)
    {
      state = value3->u8_3c;
      goto label_2;
    }
    label_3:
    if (distance == 0xfee7)
      goto label_1;

    if (distance < 0xfee8)
    {
      if (distance == 0xfee5)
      {
        state = value3->u8_3c;
        goto label_2;
      }
      call_result = value->u32_12c;
    }
    else
    {
      if ((distance == 0xff53) || (distance == 0xff98))
        goto label_1;
      call_result = value->u32_12c;
    }
  }
  if (distance == 0xff52)
  {
    label_4:
    state = value3->u8_3c;

    label_5:
    if (state == '\0')
    {
      result = FUN_192f_001e0ec8(value);
      value->u32_1b0 = result;
      delta = value->s32_1b0;
    }
    else
    {
      delta = value->s32_1b0;
    }

    if (delta < 0)
    {
      result = value->u32_12c;
    }
    else
    {
      offset = FUN_192f_001e0ec8(value);
      offset = offset - delta;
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
    }
  }
  else
  {
    if (0xff52 < distance)
    {
      if (distance != 0xff97)
        goto label_6;
      goto label_4;
    }
    if ((distance - 0xfee4U) < 2)
    {
      state = value3->u8_3c;
      goto label_5;
    }
    label_6:
    if (distance == 0xff54)
      goto label_4;

    if (distance < 0xff55)
    {
      if ((distance - 0xfee6U) < 2)
      {
        state = value3->u8_3c;
        goto label_5;
      }
      result = value->u32_12c;
    }
    else
    {
      if (distance == 0xff99)
        goto label_4;
      result = value->u32_12c;
    }
  }
  FUN_003304e0(gen_arru8_004f175c);
  if (distance == 0xff52)
  {
    label_7:
    delta = FUN_001e3e4c(value, result);

  }
  else
  {
    if (distance < 0xff53)
    {
      if ((distance - 0xfee4U) < 2)
        goto label_7;
    }
    else
      if (distance == 0xff97)
      goto label_7;
    if (distance == 0xff54)
    {
      label_8:
      delta = FUN_001e3d1c(value, result);

    }
    else
    {
      if (distance < 0xff55)
      {
        if ((distance - 0xfee6U) < 2)
          goto label_8;
      }
      else
        if (distance == 0xff99)
        goto label_8;
      if (distance == 0xfee6)
      {
        label_9:
        delta = FUN_001e40a4(value, call_result);

      }
      else
      {
        if (distance < 0xfee7)
        {
          if (distance == 0xfee4)
            goto label_9;
        }
        else
          if ((distance == 0xff51) || (distance == 0xff96))
          goto label_9;
        if (distance == 0xfee7)
        {
          label_10:
          delta = FUN_001e3f74(value, call_result);

        }
        else
          if (distance < 0xfee8)
        {
          if (distance == 0xfee5)
            goto label_10;
          delta = 0;
        }
        else
        {
          if ((distance == 0xff53) || (distance == 0xff98))
            goto label_10;
          delta = 0;
        }
      }
    }
  }
  FUN_0033057c(gen_arru8_004f175c);
  if (delta != 0)
  {
    FUN_001e7244(value, value2);
    value->u32_1d8 = 1;
    delta = 1;
    if ((*((s32 *) (((u8 *) GT_LOAD_P(void, value->voidptr_1e0)) + (-0xc)))) != 0)
    {
      FUN_00232c3c(frame.slot_30);
      if (frame.slot_30[0] == 0)
      {
        FUN_00257b7c(gen_str_004a3c9c);
        call_result = value->u32_1e0;
      }
      else
      {
        call_result = value->u32_1e0;
      }
      FUN_0670_00230da8(frame.slot_30[0], call_result);
      FUN_4202_002579ec(frame.slot_30);
      delta = 1;
    }
    goto label_11;
  }
  if (distance == 0xfee6)
  {
    label_12:
    call_result = FUN_192f_001e0ea0(value);

    value->u32_1ac = call_result;
  }
  else
  {
    if (0xfee6 < distance)
    {
      if ((distance != 0xff51) && (distance != 0xff96))
        goto label_13;
      goto label_12;
    }
    if (distance == 0xfee4)
      goto label_12;
    label_13:
    if (distance == 0xfee7)
      goto label_12;

    if (distance < 0xfee8)
    {
      if (distance == 0xfee5)
        goto label_12;
    }
    else
      if ((distance == 0xff53) || (distance == 0xff98))
      goto label_12;
  }
  if (distance == 0xff52)
  {
    label_14:
    call_result = FUN_192f_001e0ec8(value);

    value->u32_1b0 = call_result;
    delta = 0;
  }
  else
  {
    if (0xff52 < distance)
    {
      if (distance != 0xff97)
        goto label_15;
      goto label_14;
    }
    if ((distance - 0xfee4U) < 2)
      goto label_14;
    label_15:
    if (distance == 0xff54)
      goto label_14;

    if (distance < 0xff55)
    {
      delta = 0;
      if ((distance - 0xfee6U) < 2)
        goto label_14;
    }
    else
    {
      delta = 0;
      if (distance == 0xff99)
        goto label_14;
    }
  }
  label_11:
  if (distance == 0xfee6)
  {
    label_16:
    state = value3->u8_3c;

    label_17:
    if (state != '\0')
    {
      delta = 1;
    }

  }
  else
  {
    if (0xfee6 < distance)
    {
      if ((distance != 0xff51) && (distance != 0xff96))
        goto label_18;
      goto label_16;
    }
    if (distance == 0xfee4)
    {
      state = value3->u8_3c;
      goto label_17;
    }
    label_18:
    if (distance == 0xfee7)
      goto label_16;

    if (distance < 0xfee8)
    {
      if (distance == 0xfee5)
      {
        state = value3->u8_3c;
        goto label_17;
      }
    }
    else
      if ((distance == 0xff53) || (distance == 0xff98))
      goto label_16;
  }

  if (distance != 0xff52)
  {
    if (distance < 0xff53)
    {
      if ((distance - 0xfee4U) < 2)
      {
        state = value3->u8_3c;
        goto label_19;
      }
    }
    else
      if (distance == 0xff97)
      goto label_20;
    if (distance != 0xff54)
    {
      if (distance < 0xff55)
      {
        if (1 < (distance - 0xfee6U))
        {
          return delta;
        }
        state = value3->u8_3c;
        goto label_19;
      }
      if (distance != 0xff99)
      {
        return delta;
      }
    }
  }
  label_20:
  state = value3->u8_3c;

  label_19:
  if (state != '\0')
  {
    delta = 1;
  }

  return delta;
}
