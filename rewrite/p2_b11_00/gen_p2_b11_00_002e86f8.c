/* GT PSP EBOOT 0x002e86f8 - leaf helper */
#include "p2_b11_00.h"
u32 gen_p2_b11_00_002e86f8(Arg0Object_3a4746 *value)
{
  u16 state;
  s32 status;
  s32 mode;
  u32 word;
  FUN_002e8800(value);
  state = value->u16_30;
  if (state == 0x1000)
  {
    status = gen_data_0053df5c;
    mode = gen_data_0053df54;
  }
  else
  {
    if (state != 0x1001)
    {
      return 0;
    }
    status = gen_data_0053df58;
    mode = gen_data_0053df50;
  }
  word = 0;
  if (status < mode)
  {
    status = sceAtracGetAtracID_00476b48((s32) state);
    word = 0;
    if ((-1) < status)
    {
      value->s8_34 = (s8) status;
      sceKernelWaitSema_0670_00476a20(gen_data_0053df44, 1, 0);
      if (value->u16_30 == 0x1000)
      {
        gen_data_0053df5c = gen_data_0053df5c + 1;
      }
      else
        if (value->u16_30 == 0x1001)
      {
        gen_data_0053df58 = gen_data_0053df58 + 1;
      }
      sceKernelSignalSema_00476a08(gen_data_0053df44, 1);
      word = 1;
    }
  }
  return word;
}
