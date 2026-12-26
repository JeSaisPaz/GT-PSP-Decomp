/* GT PSP EBOOT 0x001c01fc - leaf helper */
#include "b07_proj_r2_00.h"
void gen_b07_proj_r2_00_001c01fc(s32 value)
{
  s16 result;
  u32 call_result;
  u32 out_value;
  s32 offset;
  s32 state;
  u32 status_value;
  FUN_0031e630(value + 0x208);
  call_result = FUN_002149a8(value + 0x240);
  out_value = FUN_826d_0031d410(call_result, 1);
  offset = FUN_826d_0031d410(call_result, 2);
  if (offset != 0)
  {
    out_value = out_value | 2;
  }
  offset = FUN_826d_0031d410(call_result, 3);
  if (offset != 0)
  {
    out_value = out_value | 4;
  }
  offset = FUN_826d_0031d410(call_result, 4);
  if (offset != 0)
  {
    out_value = out_value | 8;
  }
  offset = FUN_826d_0031d410(call_result, 7);
  if (offset != 0)
  {
    out_value = out_value | 0x4000;
  }
  offset = FUN_826d_0031d410(call_result, 8);
  if (offset != 0)
  {
    out_value = out_value | 0x8000;
  }
  offset = FUN_826d_0031d410(call_result, 0xd);
  if (offset != 0)
  {
    out_value = out_value | 0x10;
  }
  offset = FUN_826d_0031d410(call_result, 0xe);
  if (offset != 0)
  {
    out_value = out_value | 0x20;
  }
  offset = FUN_826d_0031d410(call_result, 0xf);
  if (offset != 0)
  {
    out_value = out_value | 0x40;
  }
  offset = FUN_826d_0031d410(call_result, 0x10);
  if (offset != 0)
  {
    out_value = out_value | 0x80;
  }
  offset = FUN_826d_0031d410(call_result, 0x11);
  if (offset != 0)
  {
    out_value = out_value | 0x100;
  }
  offset = FUN_826d_0031d410(call_result, 0x12);
  if (offset != 0)
  {
    out_value = out_value | 0x200;
  }
  offset = FUN_826d_0031d410(call_result, 0x13);
  if (offset != 0)
  {
    out_value = out_value | 0x400;
  }
  offset = FUN_826d_0031d410(call_result, 0x14);
  if (offset != 0)
  {
    out_value = out_value | 0x800;
  }
  offset = FUN_826d_0031d410(call_result, 0x15);
  if (offset != 0)
  {
    out_value = out_value | 0x1000;
  }
  offset = FUN_826d_0031d410(call_result, 0x16);
  if (offset != 0)
  {
    out_value = out_value | 0x2000;
  }
  offset = FUN_826d_0031d410(call_result, 5);
  if (offset != 0)
  {
    out_value = out_value | 0x10000;
  }
  offset = FUN_826d_0031d410(call_result, 6);
  if (offset != 0)
  {
    out_value = out_value | 0x20000;
  }
  offset = FUN_826d_0031d410(call_result, 10);
  if (offset != 0)
  {
    out_value = out_value | 0x40000;
  }
  offset = FUN_826d_0031d410(call_result, 0xb);
  if (offset != 0)
  {
    out_value = out_value | 0x80000;
  }
  offset = FUN_826d_0031d410(call_result, 0xc);
  if (offset != 0)
  {
    out_value = out_value | 0x100000;
  }
  offset = FUN_826d_0031d410(call_result, 9);
  if (offset != 0)
  {
    out_value = out_value | 0x200000;
  }
  offset = FUN_826d_0031d410(call_result, 0);
  if (offset != 0)
  {
    out_value = out_value | 0x400000;
  }
  FUN_ab8c_00173358(value, 0, out_value);
  status_value = FUN_002149b4(value + 0x240);
  offset = 0;
  do
  {
    result = FUN_0031d590(status_value, offset);
    state = offset + 1;
    FUN_00173368(GenMulF(gt_fpu_cvt_s_w((s32) result), 0.0078125f), value, 0, offset);
    offset = state;
  }
  while (state != 0x16);
  return;
}
