/* GT PSP EBOOT 0x00232c3c - leaf helper */
#include "gen_sg2_c6.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"
#pragma GCC diagnostic ignored "-Wreturn-type"
#pragma GCC diagnostic ignored "-Wstrict-aliasing"

void gen_sg2_c6_00232c3c(void *value)
{
  GenFrame_00232c3c frame;
  void *handle;
  if (GT_LOAD_P(void, gen_ptr_0057315c) == 0)
  {
    handle = gen_callee_583cf8_00257c20(0x28, 4);
    gen_callee_14728c_00231594(handle);
    GT_STORE_P(gen_ptr_0057315c , handle);
    gen_callee_2570b2_00257a28(handle);
    gen_callee_d6fdf3_00299d14(&frame.f_20);
    if (frame.f_20 == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_004a8efc);
    }
    gen_callee_351941_00297acc(frame.f_20, gt_u32_from_ptr((const void *)gen_func_004172bc));
    gen_callee_5725f3_002579ec(&frame.f_20);
  }
  frame.f_1c[0] = (s32)(__INTPTR_TYPE__) GT_LOAD_P(void, gen_ptr_0057315c);
  gen_callee_807329_00272ab4(value, frame.f_1c);
  return;
}
