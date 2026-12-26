/* GT PSP EBOOT 0x002eaef4 - leaf helper */
#include "p2r5_b11_00.h"
s32 p2r5_p2r5_b11_00_002eaef4(s32 value)
{
  LocalView_p2r5_b11_00_002eaef4_ptr *object_ptr;
  s32 offset;
  sceKernelWaitSema_00476a20(gen_data_0053dfc8, 1, 0);
  offset = 0;
  if (0 < ((s32) gen_data_0053dfe0))
  {
    do
    {
      if (gen_data_0053dfd4 == 0)
      {
        GenTrap();
      }
      object_ptr = (void *) (((u8 *) GT_LOAD_P(void, gen_ptr_0053dfd0)) + (GenSrem(gen_data_0053dfdc + offset, gen_data_0053dfd4) * 0x20));
      offset = offset + 1;
      if (object_ptr->s32_0 == value)
      {
        object_ptr->s32_4 = -1;
        object_ptr->s32_0 = -1;
      }
    }
    while (((s32) (((u32) offset))) < ((s32) gen_data_0053dfe0));
  }
  if (gen_data_0053dfe4 == ((u32) value))
  {
    gen_data_0053e000 = 1;
  }
  sceKernelSignalSema_00476a08(gen_data_0053dfc8, 1);
  return FUN_002eafd4(value, 1);
}
