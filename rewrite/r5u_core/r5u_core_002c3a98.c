/* GT PSP EBOOT 0x002c3a98 - leaf helper */
#include "r5u_core.h"

void r5u_core_002c3a98(R5uObj_002c3a98_value *value)
{
  R5uFrame_002c3a98 frame;
  u32 *handle;
  s32 offset;
  u32 offset2;
  void *handle2;
  u32 offset3;
  s32 offset4;
  s32 word;
  void *handle3;
  handle3 = ((void *) value) + 0x5bc;
  offset4 = 0;
  offset3 = 0;
  word = value->f_5ec;
  while (1)
  {
    if (((u8) value->f_567) == '\0')
    {
      return;
    }
    offset = value->f_5a4;
    frame.f_3c = 0;
    if (0 < offset)
      break;
    offset = r5u_callee_002c3548(handle3, ((void *) value) + 0x20680, &frame.f_3c);
    if (offset == 0)
    {
      offset = 0;
      goto label_1;
    }
    if (offset == 2)
    {
      return;
    }
    sceKernelDelayThread(10000);
    label_2:
    offset = r5u_callee_002c3508(handle3);

    if (offset != 0)
    {
      return;
    }
  }

  handle = (void *) (&value->f_5a4);
  if (0x800 < offset)
  {
    handle = &frame.f_40;
  }
  frame.f_40 = 0x800;
  frame.f_3c = *handle;
  value->f_5a4_u32 = offset - frame.f_3c;
  r5u_callee_00332018(((void *) value) + 0x20680, 0, frame.f_3c << 2);
  offset = 0;
  label_1:
  if (frame.f_3c != 0)
  {
    if (offset4 == 0)
    {
      handle2 = ((void *) value) + 8;
      do
      {
        r5u_callee_00330888(handle2);
        if (value->f_590 == value->f_584)
        {
          value->f_594 = 1;
          r5u_callee_00330b2c(handle2);
        }
        offset4 = value->f_588 + (value->f_57c * value->f_58c);
        r5u_callee2_00330b24(handle2);
      }
      while ((((u8) value->f_567) != '\0') && (offset4 == 0));
      if (((u8) value->f_567) == '\0')
        goto label_2;
    }
    frame.f_38[0] = 0x400 - offset3;
    handle = frame.f_38;
    if (frame.f_3c <= (0x400 - offset3))
    {
      handle = &frame.f_3c;
    }
    offset2 = *handle;
    r5u_callee_00375a88(offset4 + ((offset3 * word) * 2), (((void *) value) + ((word * offset) * 2)) + 0x20680, (word * offset2) * 2);
    offset3 = offset3 + offset2;
    frame.f_3c = frame.f_3c - offset2;
    offset = offset2 + offset;
    if (offset3 < 0x400)
      goto label_3;
    goto label_4;
  }

  goto label_2;
  label_3:
  handle2 = r5u_callee2_002c3508(handle3);

  if (handle2 != 0)
  {
    if ((0x400 - offset3) != 0)
    {
      r5u_callee2_00332018(offset4 + ((word * offset3) * 2), 0, (word * (0x400 - offset3)) * 2);
    }
    label_4:
    r5u_callee2_00330888(((R5uObj_002c3a98_value *) ((void *) value + 0x8)));

    r5u_callee_00320a8c(((R5uObj_002c3a98_value *) ((void *) value + 0x578)), 1);
    r5u_callee_00330b24(((R5uObj_002c3a98_value *) ((void *) value + 0x8)));
    offset4 = 0;
    offset3 = 0;
  }
  goto label_1;
}
