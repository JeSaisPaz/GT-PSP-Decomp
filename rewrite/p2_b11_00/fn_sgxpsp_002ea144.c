/* GT PSP EBOOT 0x002ea144 - leaf helper */
#include "p2_b11_00.h"
u32 fn_sgxpsp_002ea144(u32 value, s32 value2)
{
  s32 state;
  u32 result;
  s8 *aux_ptr;
  FUN_002d4960(value, gen_str_0048e378, gen_arru32_0053dfb0, 0x10);
  FUN_002d4960(value, gen_str_0048e38c, gen_arru32_0053dfb4, 0x4000);
  gen_data_0053e000 = 0;
  gen_data_0053dfe8 = 0xffffffff;
  gen_data_0053dfb8 = 1;
  gen_data_0053dfbc = -1;
  gen_data_0053dfc0 = -1;
  gen_data_0053dfc4 = -1;
  gen_data_0053dfc8 = -1;
  gen_data_0053dfcc = -1;
  gen_data_0053dfd0 = 0;
  gen_data_0053dfd8 = 0;
  gen_data_0053dfdc = 0;
  gen_data_0053dfe0 = 0;
  gen_data_0053dfec = 0;
  gen_data_0053dff0 = 0;
  gen_data_0053dff4 = 0;
  gen_data_0053dff8 = 0;
  gen_data_0053dffc = 0;
  gen_data_0053dfe4 = 0xffffffff;
  gen_data_0053dfd4 = value2;
  gen_data_0053dfd0 = fn_sgxsys_35d9_002d44b4(value2 << 5, 1);
  if (gen_data_0053dfd0 == 0)
  {
    if ((gen_data_004dbb3c & 1) != 0)
    {
      fn_str_s_s_d_s_9c4c_002d43b8(GT_LOAD_P(void, gen_ptr_004dbb40), gen_str_0048df50, 0xb2c, gen_str_0048e3a0, gen_data_0053dfd4);
    }
  }
  else
  {
    gen_data_0053dfc0 = sceKernelCreateSema_00476998(gen_str_0048e3cc, 0, 0, gen_data_0053dfd4 + 1, 0);
    if ((((gen_data_0053dfc0 < 0) || ((gen_data_0053dfc4 = sceKernelCreateSema_00476998(gen_str_0048e3e4, 0, gen_data_0053dfd4, gen_data_0053dfd4, 0), gen_data_0053dfc4 < 0))) || ((gen_data_0053dfc8 = sceKernelCreateSema_00476998(gen_str_0048e3fc, 0, 1, 1, 0), gen_data_0053dfc8 < 0))) || ((gen_data_0053dfcc = sceKernelCreateEventFlag_00476a30(gen_str_0048e414, 0x200, 0, 0), gen_data_0053dfcc < 0)))
    {
      if ((gen_data_004dbb3c & 1) == 0)
        goto label_1;
      aux_ptr = (void *) gen_str_0048e490;
      result = 0xb37;
    }
    else
    {
      gen_data_0053dfbc = sceKernelCreateThread_4223_00476a18(gen_str_0048e42c, gen_code_002eab08, gen_data_0053dfb0, gen_data_0053dfb4, 0, 0);
      if (gen_data_0053dfbc < 0)
      {
        if ((gen_data_004dbb3c & 1) == 0)
          goto label_1;
        aux_ptr = (void *) gen_str_0048e468;
        result = 0xb3f;
      }
      else
      {
        state = sceKernelStartThread_a30a_004769d0(gen_data_0053dfbc, 0, 0);
        if ((-1) < state)
        {
          gen_data_0053dfac = 1;
          return 1;
        }
        if ((gen_data_004dbb3c & 1) == 0)
          goto label_1;
        aux_ptr = (void *) gen_str_0048e440;
        result = 0xb45;
      }
    }
    fn_str_s_s_d_s_002d43b8(GT_LOAD_P(void, gen_ptr_004dbb40), gen_str_0048df50, result, aux_ptr);
  }
  label_1:
  if ((-1) < gen_data_0053dfbc)
  {
    sceKernelDeleteThread_00476aa0(gen_data_0053dfbc);
    gen_data_0053dfbc = -1;
  }

  if ((-1) < gen_data_0053dfcc)
  {
    sceKernelDeleteEventFlag_004769c8(gen_data_0053dfcc);
    gen_data_0053dfcc = -1;
  }
  if ((-1) < gen_data_0053dfc8)
  {
    sceKernelDeleteSema_004769e0(gen_data_0053dfc8);
    gen_data_0053dfc8 = -1;
  }
  if ((-1) < gen_data_0053dfc4)
  {
    sceKernelDeleteSema_004769e0(gen_data_0053dfc4);
    gen_data_0053dfc4 = -1;
  }
  if ((-1) < gen_data_0053dfc0)
  {
    sceKernelDeleteSema_004769e0(gen_data_0053dfc0);
    gen_data_0053dfc0 = -1;
  }
  if (gen_data_0053dfd0 != 0)
  {
    FUN_5ca4_002d45c8(gen_data_0053dfd0);
    gen_data_0053dfd0 = 0;
  }
  return 0;
}
