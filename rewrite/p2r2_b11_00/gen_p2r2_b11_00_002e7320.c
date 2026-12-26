/* GT PSP EBOOT 0x002e7320 - leaf helper */
#include "p2r2_b11_00.h"
void gen_p2r2_b11_00_002e7320(void)
{
  s8 state;
  LocalView_p2r2_b11_00_002e7320_tmp *object_ptr;
  s32 offset;
  s32 delta;
  delta = 0;
  if (0 < ((s32) gen_data_0053df4c))
  {
    offset = 0;
    do
    {
      object_ptr = (LocalView_p2r2_b11_00_002e7320_tmp *) (GT_LOAD_P(void, gen_ptr_0053df48) + offset);
      state = ((u8) object_ptr->s8_38);
      while (state != '\0')
      {
        sceKernelDelayThread_00476988(10000);
        state = ((u8) object_ptr->s8_38);
      }

      delta = delta + 1;
      offset = offset + 0x60b0;
    }
    while (((s32) (((u32) delta))) < ((s32) gen_data_0053df4c));
  }
  return;
}
