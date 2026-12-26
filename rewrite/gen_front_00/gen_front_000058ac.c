/* GT PSP EBOOT 0x000058ac - leaf helper */
#include "gen_front_00.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_000058ac(u32 value, u32 value2, s32 value3, GenObj_front_arg3_5f5451 *value4)
{
  GenFrame_000058ac frame;
  s32 result;
  (void) value;
  (void) value2;
  if (0 < value3)
  {
    gen_callee_002369d0(&frame.f_30, gt_ptr_from_u32(value2));
    gen_callee_00272abc(frame.f_2c, value4);
    gen_callee_00272aa0(frame.f_28);
    if ((1 < value3) && (frame.f_28 != ((void *) (&value4->f_4))))
    {
      gen_callee2_00257ad8(frame.f_28, value4->f_4);
    }
    result = frame.f_30;
    if (frame.f_30 == 0)
    {
      gen_callee_00257b7c(gen_str_00494178);
    }
    gen_callee2_00237330(result, gt_u32_from_ptr((const void *)gen_func_00005740), frame.f_30, frame.f_2c, frame.f_28);
    gen_callee2_002579ec(frame.f_28);
    gen_callee2_002579ec(frame.f_2c);
    gen_callee_002579ec(&frame.f_30);
  }
  return;
}
