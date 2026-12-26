/* GT PSP EBOOT 0x002e73bc - leaf helper */
#include "p2_b11_00.h"
void gen_p2_b11_00_002e73bc(void)
{
  u8 *aux_ptr;
  s32 offset;
  if (gen_data_0053dad0 != 0)
  {
    FUN_002e54dc();
    gen_data_0053db60 = 0;
    offset = 0;
    if (0 < gen_data_0053db5c)
    {
      aux_ptr = gen_arru8_0053db0c;
      do
      {
        FUN_1eba_002e7cb8(aux_ptr);
        offset = offset + 1;
        aux_ptr = aux_ptr + 0x28;
      }
      while (((s32) (((u32) offset))) < ((s32) gen_data_0053db5c));
    }
    if (gen_data_0053df38 != 0)
    {
      FUN_002e8d60();
    }
    if (gen_data_0053df68 != 0)
    {
      FUN_002e81a4();
    }
    FUN_002ebf5c();
    FUN_002ea490();
    FUN_0037effc();
    sceKernelDeleteLwMutex_00476a38(gen_arru8_0053dae0);
    if ((-1) < gen_data_0053dadc)
    {
      sceKernelDeleteSema_004769e0(gen_data_0053dadc);
      gen_data_0053dadc = -1;
    }
    FUN_f1a2_00332018(gen_arru32_0053dad0, 0, 0x568);
  }
  return;
}
