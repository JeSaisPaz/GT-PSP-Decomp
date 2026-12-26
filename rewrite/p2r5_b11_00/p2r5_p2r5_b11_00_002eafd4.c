/* GT PSP EBOOT 0x002eafd4 - leaf helper */
#include "p2r5_b11_00.h"
s32 p2r5_p2r5_b11_00_002eafd4(u32 value, s32 value2)
{
  s32 result;
  s32 offset;
  s32 state;
  do
  {
    sceKernelWaitSema_00476a20(gen_data_0053dfc8, 1, 0);
    state = 0;
    offset = 0;
    if (0 < ((s32) gen_data_0053dfe0))
    {
      result = gen_data_0053dfdc;
      do
      {
        if (gen_data_0053dfd4 == 0)
        {
          GenTrap();
        }
        offset = offset + 1;
        if ((*((u32 *) (((u8 *) GT_LOAD_P(void, gen_ptr_0053dfd0)) + (GenSrem(result, gen_data_0053dfd4) * 0x20)))) == value)
        {
          state = 1;
          break;
        }
        result = gen_data_0053dfdc + offset;
      }
      while (((s32) offset) < ((s32) gen_data_0053dfe0));
    }
    if (gen_data_0053dfe4 == value)
    {
      state = 1;
    }
    sceKernelSignalSema_00476a08(gen_data_0053dfc8, 1);
    if ((state == 0) || (value2 == 0))
    {
      return state;
    }
    sceKernelWaitEventFlag_00476a10(gen_data_0053dfcc, 1 << (value & 0x1f), 0x20, 0, 0);
  }
  while (1);
}
