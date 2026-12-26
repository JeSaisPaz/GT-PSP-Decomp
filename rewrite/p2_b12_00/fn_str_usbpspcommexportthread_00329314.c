/* GT PSP EBOOT 0x00329314 - leaf helper */
#include "p2_b12_00.h"
u32 fn_str_usbpspcommexportthread_00329314(u32 value, Arg1Object_5f5451 *value2)
{
  Frame_00329314 frame;
  u32 word;
  (void) value;
  gen_u8_00564d4c = 1;
  if (gen_data_00564cf8 != 1)
  {
    word = value2->u32_4;
    if ((word & 0x80) == 0)
    {
      gen_u8_00564d4c = 0;
      return 0;
    }
    if ((word & 1) != 0)
    {
      frame.slot_20[0] = 0xff;
      gen_data_00564d40 = 1;
      gen_data_00564d58 = sceKernelCreateThread_00476a18(gen_str_004b13e8, gt_u32_from_ptr((const void *)gen_func_00329824), 0x20, 0x1000, 0x200000, 0);
      if (((s32) gen_data_00564d58) < 0)
      {
        gen_data_00564d40 = 2;
        return 0;
      }
      sceKernelStartThread_5f3d_004769d0(gen_data_00564d58, 4, frame.slot_20);
      gen_u8_00564d4c = 0;
      return 0;
    }
    if ((word & 2) == 0)
    {
      if ((word & 0x40) == 0)
      {
        if ((word & 0x20) == 0)
        {
          if ((word & 8) == 0)
          {
            if ((word & 0x10) == 0)
            {
              gen_data_00564d40 = 8;
            }
            else
            {
              gen_data_00564d40 = 7;
            }
          }
          else
          {
            gen_data_00564d40 = 6;
          }
        }
        else
        {
          gen_data_00564d40 = 5;
        }
      }
      else
      {
        gen_data_00564d40 = 4;
      }
    }
    else
    {
      gen_data_00564d40 = 3;
    }
  }
  gen_u8_00564d4c = 0;
  return 0;
}
