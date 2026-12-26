/* GT PSP EBOOT 0x002d5404 - leaf helper */
#include "gen_r6_sample.h"
#include "../include/gt_fpu.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

void fn_sgxsys_002d5404(void)
{
  if (gen_data_0053c5d0 == 0)
  {
    if ((gen_data_004dbb3c & 1) != 0)
    {
      gen_callee_002d43b8(GT_LOAD_P(void, gen_ptr_004dbb40), gen_str_0048c85c, 0x335, gen_str_0048c9b8);
    }
  }
  else
  {
    gen_data_0053c5d4 = 1;
    if ((gen_data_004dbb3c & 4) != 0)
    {
      gen_callee_002d4464(gen_str_0048c9d0);
    }
    gen_callee_002dbc20(0);
    gen_callee_002d56d8(0, 0.0f);
    gen_callee_002d7ad0();
    gen_callee_002e7320();
    gen_callee_002e60a4();
    gen_callee_002d9f3c();
    gen_callee_002deeb4();
    gen_callee_002e287c();
    gen_callee_002d74bc();
    gen_callee_002d5ff0();
    gen_callee_002e73bc();
    if (gen_data_0053c5f8 != 0)
    {
      gen_callee_002e78c8(gt_ptr_from_u32(gen_data_0053c5f8));
    }
    if (gen_data_0053c5f4 != 0)
    {
      gen_callee_002e78c8(gt_ptr_from_u32(gen_data_0053c5f4));
    }
    if (gen_data_0053c5e8 != 0)
    {
      gen_callee_002d45c8(gen_data_0053c5e8);
    }
    gen_data_0053c5d0 = 0;
    gen_data_0053c5f8 = 0;
    gen_data_0053c5d4 = 0;
    gen_data_0053c5d8 = 0;
    gen_data_0053c5dc = 0;
    gen_data_0053c5e0 = 0;
    gen_data_0053c5e4 = 0;
    gen_data_0053c5e8 = 0;
    gen_data_0053c5ec = 0;
    gen_data_0053c5f0 = 0;
    gen_data_0053c5f4 = 0;
    if ((gen_data_004dbb3c & 4) != 0)
    {
      gen_callee_002d4464(gen_str_0048c9f4);
    }
  }
  return;
}
