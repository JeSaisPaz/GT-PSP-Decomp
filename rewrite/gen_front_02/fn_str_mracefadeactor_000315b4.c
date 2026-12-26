/* GT PSP EBOOT 0x000315b4 - leaf helper */
#include "gen_front_02.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void fn_str_mracefadeactor_000315b4(u32 value, u32 value2, s32 value3, GenObj_front02_arg3_2111a3 *value4)
{
  GenFrame_000315b4 frame;
  u32 result;
  void *handle;
  (void) value;
  (void) value2;
  if (0 < value3)
  {
    gen_callee_000314ac(&frame.f_30, gt_ptr_from_u32(value2));
    gen_callee_00165244(&frame.f_2c, value4);
    handle = GT_LOAD_P(u8, frame.f_30);
    if (GT_LOAD_P(u8, frame.f_30) == 0)
    {
      gen_callee2_00257b7c(gen_str_004975dc, frame.f_2c);
    }
    gen_callee_000310e4(handle, frame.f_2c);
    if (1 < value3)
    {
      handle = GT_LOAD_P(void, value4->f_4);
      if (handle == 0)
      {
        gen_callee_00257b7c(gen_str_00497568);
      }
      result = gen_callee_000252d0();
      handle = gen_callee_00272f20(handle, result);
      if (handle != 0)
      {
        gen_callee2_000257a8(frame.f_28, &value4->f_4);
        if (GT_LOAD_P(u8, frame.f_30) == 0)
        {
          gen_callee_00257b7c(gen_str_004975dc);
        }
        if (((void *) (GT_LOAD_P(u8, frame.f_30) + 0x7c)) != frame.f_28)
        {
          gen_callee3_00257ad8(GT_LOAD_P(u8, frame.f_30) + 0x7c, frame.f_28[0]);
        }
        gen_callee_002579ec(frame.f_28);
      }
    }
    gen_callee_002579ec(&frame.f_2c);
    gen_callee_002579ec(&frame.f_30);
  }
  return;
}
