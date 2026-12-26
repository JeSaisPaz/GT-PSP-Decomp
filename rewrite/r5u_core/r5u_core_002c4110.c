/* GT PSP EBOOT 0x002c4110 - leaf helper */
#include "r5u_core.h"

void r5u_core_002c4110(R5uObj_002c4110_value *value)
{
  R5uFrame_002c4110 frame;
  s32 offset;
  u32 result;
  s32 state;
  s32 offset2;
  s8 state3;
  s32 state4;
  s64 seek;
  u8 *handle;
  u8 *handle2;
  u8 *handle3;
  u32 state5;
  handle3 = (u8 *) value + 8;
  handle2 = (u8 *) value + 0x438;
  do
  {
    offset = r5u_callee_0030899c(handle2, (u8 *) value + 0x34, 0, 0);
    if (offset < 0)
      break;
    frame.f_4c.f_size = 0x20000;
    GT_STORE_P(frame.f_4c.f_buffer , (u8 *) value + 0x640);
    offset = r5u_callee_00308650(handle2, &frame.f_4c);
    if (offset < 0)
    {
      value->f_566_u8 = 0;
    }
    state4 = 0;
    handle = (u8 *) value + 0x5bc;
    if (value->f_566 != '\0')
    {
      state4 = r5u_callee_002c2fe0(handle, (u8 *) value + 0x640, 0x20000);
      if (state4 == 0)
      {
        value->f_566_u8 = 0;
        state4 = 0;
      }
      else
      {
        state4 = value->f_5ec;
        value->f_5ac = value->f_5f8;
        value->f_5b0 = value->f_5fc;
        value->f_5b4 = value->f_600;
        value->f_5a8 = 0;
        value->f_5b8 = 0;
      }
    }
    if ((value->f_598 < 0) && (value->f_566 != '\0'))
    {
      r5u_callee_00330888(handle3);
      value->f_5a0 = state4 << 0xb;
      result = r5u_callee_002ec508(0xffffffff, state4, (u8 *) value + 0x26680, state4 << 0xb);
      value->f_598_u32 = result;
      value->f_568 = 1;
      GT_STORE_P(frame.f_3c , r5u_code_002c3e54);
      GT_STORE_P(frame.f_38 , value);
      result = r5u_callee_0032a314(6, 0);
      result = r5u_callee_0032a134(result);
      result = r5u_callee_002c39b0(&frame.f_3c, result);
      value->f_574_u32 = result;
      r5u_callee2_00330b24(handle3);
    }
    if (value->f_566 == '\0')
    {
      state4 = 0;
    }
    else
    {
      value->f_567 = 1;
      GT_STORE_P(frame.f_44 , r5u_code_002c3d2c);
      GT_STORE_P(frame.f_40 , value);
      result = r5u_callee_0032a314(6, 0);
      result = r5u_callee_0032a134(result);
      result = r5u_callee_002c39b0(&frame.f_44, result);
      value->f_570_u32 = result;
      state4 = 0;
    }
    do
    {
      do
      {
        while (1)
        {
          if (value->f_566 == '\0')
          {
            offset = value->f_570;
            goto label_1;
          }
          if (state4 != 0)
          {
            offset = value->f_570;
            goto label_1;
          }
          state4 = r5u_callee_002c3508(handle);
          offset2 = r5u_callee_002c3488(handle);
          if (offset2 != 0)
            break;
          sceKernelDelayThread(20000);
        }

        state = r5u_callee_002c3384(handle, &frame.f_60, &frame.f_5c, &frame.f_58);
        offset2 = frame.f_58;
        if (state == 0)
        {
          value->f_566_u8 = 0;
          offset = value->f_570;
          goto label_1;
        }
      }
      while (frame.f_5c == 0);
      if (offset != frame.f_58)
      {
        seek = r5u_callee_003085c0(handle2, 0, frame.f_58, 0);
        if (seek < 0)
        {
          value->f_566_u8 = 0;
        }
        if (value->f_566 == '\0')
        {
          offset = value->f_570;
          goto label_1;
        }
        offset = offset2;
      }
      frame.f_54[0] = frame.f_60;
      frame.f_54[1] = (u32) frame.f_5c;
      offset2 = r5u_callee_00308650(handle2, frame.f_54);
      offset = offset + offset2;
      if (offset2 != frame.f_5c)
      {
        value->f_566_u8 = 0;
      }
      if (value->f_566 == '\0')
      {
        offset = value->f_570;
        goto label_1;
      }
      offset2 = r5u_callee_002c3428(handle, offset2);
      if (offset2 == 0)
      {
        value->f_566_u8 = 0;
      }
    }
    while (value->f_566 != '\0');
    offset = value->f_570;
    label_1:
    value->f_567 = 0;

    if (offset != 0)
    {
      r5u_callee_002c29c0(offset);
      value->f_570_u32 = 0;
    }
    r5u_callee2_002c3140(handle);
    r5u_callee_00308778(handle2);
    r5u_callee_00330888(handle3);
    state3 = '\0';
    if (value->f_566 != '\0')
    {
      state3 = value->f_564;
    }
    r5u_callee2_00330b24(handle3);
  }
  while (state3 != '\0');
  r5u_callee_002c3e5c(value);
  r5u_callee_00330888(handle3);
  state5 = value->f_574_u32;
  value->f_568 = 0;
  value->f_574_u32 = 0;
  r5u_callee2_00330b24(handle3);
  if (state5 == 0)
  {
    result = value->f_598_u32;
  }
  else
  {
    r5u_callee2_002c29c0(state5);
    result = value->f_598_u32;
  }
  r5u_callee_002ec7c8(result, 1);
  value->f_569 = 1;
  return;
}
