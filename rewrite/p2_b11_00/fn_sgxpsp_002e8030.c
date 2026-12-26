/* GT PSP EBOOT 0x002e8030 - leaf helper */
#include "p2_b11_00.h"
u32 fn_sgxpsp_002e8030(s32 value, u32 value2)
{
  s32 state;
  gen_data_0053df6c = -1;
  state = FUN_0037fce8(value2);
  if (state < 0)
  {
    if ((gen_data_004dbb3c & 1) != 0)
    {
      fn_str_s_s_d_s_9c4c_002d43b8(GT_LOAD_P(void, gen_ptr_004dbb40), gen_str_0048df50, 0x553, gen_str_0048e0bc, state);
    }
  }
  else
  {
    FUN_0038043c(1, 0);
    FUN_003804d0(0, 0);
    gen_data_0053df84 = value;
    gen_data_0053df80 = fn_sgxsys_35d9_002d44b4(value * 0x6c, 1);
    if (gen_data_0053df80 != 0)
    {
      gen_data_0053df6c = sceKernelCreateSema_00476998(gen_str_0048e084, 0, 1, 1, 0);
      if ((-1) < gen_data_0053df6c)
      {
        gen_data_0053df64 = 1;
        return 1;
      }
      if ((gen_data_004dbb3c & 1) != 0)
      {
        fn_str_s_s_d_s_002d43b8(GT_LOAD_P(void, gen_ptr_004dbb40), gen_str_0048df50, 0x569, gen_str_0048e09c);
      }
    }
  }
  if ((-1) < gen_data_0053df6c)
  {
    sceKernelDeleteSema_004769e0(gen_data_0053df6c);
  }
  if (gen_data_0053df80 != 0)
  {
    FUN_5ca4_002d45c8(gen_data_0053df80);
  }
  FUN_00380698();
  return 0;
}
