/* GT PSP EBOOT 0x0032961c - leaf helper */
#include "p2_b12_00.h"
void *fn_str_usbpspcm_0032961c(void *value, u32 value2, u32 value3)
{
  s32 state;
  void *aux_ptr;
  gen_data_00564d58 = 0;
  gen_data_00564d40 = 0;
  gen_u8_00564d4c = 0;
  gen_data_00564cf8 = 0;
  GT_STORE_P(gen_ptr_00564d44 , 0);
  gen_data_00564d48 = 0;
  gen_data_00564d50 = value3;
  gen_data_00564d54 = value2;
  FUN_f1a2_00332018(gen_arru32_00564d00, 0, 0x40);
  FUN_440f_00378830(gen_arrs8_00564d00, value, 4);
  gen_data_00564d48 = sceKernelCreateThread_00476a18(gen_str_004b1438, gt_u32_from_ptr((const void *)gen_func_00329314), 0x20, 0x1000, 0x200000, 0);
  aux_ptr = (void *) 1;
  if ((-1) < ((s32) gen_data_00564d48))
  {
    aux_ptr = FUN_0035e344(0x14);
    FUN_0032ae10(aux_ptr, 2, 0x200);
    GT_STORE_P(gen_ptr_00564d44 , aux_ptr);
    FUN_0032aeb8(aux_ptr);
    state = fn_str_usbbusdriver_003294e0();
    if (state < 0)
    {
      FUN_0032ae2c(GT_LOAD_P(void, gen_ptr_00564d44));
      sceKernelTerminateDeleteThread_00476a00(gen_data_00564d48);
      aux_ptr = (void *) 3;
    }
    else
    {
      state = sceIoDevctl_00476820(gen_str_004b142c, 0x3415001, gen_arru8_00564d48, 4, 0, 0);
      aux_ptr = 0;
      if (state < 0)
      {
        fn_str_usbbusdriver_0032945c(0);
        FUN_0032ae2c(GT_LOAD_P(void, gen_ptr_00564d44));
        sceKernelTerminateDeleteThread_00476a00(gen_data_00564d48);
        aux_ptr = (void *) 2;
      }
    }
  }
  return aux_ptr;
}
