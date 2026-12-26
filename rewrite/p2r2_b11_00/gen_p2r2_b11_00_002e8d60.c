/* GT PSP EBOOT 0x002e8d60 - leaf helper */
#include "p2r2_b11_00.h"
void gen_p2r2_b11_00_002e8d60(void)
{
  LocalView_p2r2_b11_00_002e8d60_tmp *object_ptr;
  s32 offset;
  s32 delta;
  if (gen_data_0053df34 != 0)
  {
    delta = 0;
    if (0 < ((s32) gen_data_0053df4c))
    {
      offset = 0;
      do
      {
        delta = delta + 1;
        object_ptr = (LocalView_p2r2_b11_00_002e8d60_tmp *) (GT_LOAD_P(void, gen_ptr_0053df48) + offset);
        offset = offset + 0x60b0;
        if ((-1) < object_ptr->s32_14)
        {
          object_ptr->u32_10 = 0;
          sceKernelSignalSema_00476a08(object_ptr->u32_18, 1);
          sceKernelWaitThreadEnd_004769d8(object_ptr->u32_14, 0);
          sceKernelDeleteThread_00476aa0(object_ptr->u32_14);
          object_ptr->u32_14 = 0xffffffff;
        }
        FUN_002e8800(object_ptr);
        FUN_002eaef4(object_ptr->u32_4);
        if ((-1) < object_ptr->s32_2c)
        {
          FUN_002eae50(object_ptr->u32_4, object_ptr->u32_20, object_ptr->s32_2c);
          object_ptr->u8_3f = 0;
          object_ptr->u32_2c = 0xffffffff;
        }
        if ((-1) < object_ptr->s32_1c)
        {
          sceKernelDeleteSema_004769e0(object_ptr->s32_1c);
          object_ptr->u32_1c = 0xffffffff;
        }
        if ((-1) < object_ptr->s32_18)
        {
          sceKernelDeleteSema_004769e0(object_ptr->s32_18);
          object_ptr->u32_18 = 0xffffffff;
        }
      }
      while (((s32) (((u32) delta))) < ((s32) gen_data_0053df4c));
    }
    if (GT_LOAD_P(void, gen_ptr_0053df48) != 0)
    {
      FUN_1eba_002d45c8(GT_LOAD_P(void, gen_ptr_0053df48));
      GT_STORE_P(gen_ptr_0053df48 , 0);
    }
    if ((-1) < gen_data_0053df44)
    {
      sceKernelDeleteSema_004769e0(gen_data_0053df44);
      gen_data_0053df44 = -1;
    }
  }
  return;
}
