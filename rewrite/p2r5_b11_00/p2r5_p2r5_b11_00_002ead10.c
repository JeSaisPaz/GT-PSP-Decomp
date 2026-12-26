/* GT PSP EBOOT 0x002ead10 - leaf helper */
#include "p2r5_b11_00.h"
s32 p2r5_p2r5_b11_00_002ead10(u32 value, u32 value2, u32 value3, u32 value4, u32 value5, u32 value6, u32 value7)
{
  LocalView_p2r5_b11_00_002ead10_ptr *object_ptr;
  sceKernelWaitSema_00476a20(gen_data_0053dfc4, 1, 0);
  sceKernelWaitSema_00476a20(gen_data_0053dfc8, 1, 0);
  object_ptr = (void *) (((u8 *) GT_LOAD_P(void, gen_ptr_0053dfd0)) + (gen_data_0053dfd8 * 0x20));
  object_ptr->u32_0 = value;
  object_ptr->u32_4 = value2;
  object_ptr->u32_8 = value3;
  object_ptr->u32_c = value4;
  object_ptr->u32_10 = value5;
  object_ptr->u32_14 = value6;
  object_ptr->u32_18 = value7;
  object_ptr->u32_1c = 0;
  gen_data_0053dfd8 = GenSrem(gen_data_0053dfd8 + 1, gen_data_0053dfd4);
  if (gen_data_0053dfd4 == 0)
  {
    GenTrap();
  }
  gen_data_0053dfe0 = gen_data_0053dfe0 + 1;
  sceKernelSignalSema_00476a08(gen_data_0053dfc8, 1);
  return sceKernelSignalSema_00476a08(gen_data_0053dfc0, 1);
}
