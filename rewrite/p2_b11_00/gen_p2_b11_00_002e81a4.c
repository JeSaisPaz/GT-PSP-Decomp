/* GT PSP EBOOT 0x002e81a4 - leaf helper */
#include "p2_b11_00.h"
void gen_p2_b11_00_002e81a4(void)
{
  if (gen_data_0053df64 != 0)
  {
    if ((-1) < gen_data_0053df6c)
    {
      sceKernelDeleteSema_004769e0(gen_data_0053df6c);
      gen_data_0053df6c = -1;
    }
    FUN_00380698();
    if (gen_data_0053df80 != 0)
    {
      FUN_a7cb_002d45c8(gen_data_0053df80);
      gen_data_0053df80 = 0;
    }
  }
  return;
}
