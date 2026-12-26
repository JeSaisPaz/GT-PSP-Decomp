/* GT PSP EBOOT 0x002e861c - leaf helper */
#include "p2r2_b11_00.h"
u32 gen_p2r2_b11_00_002e861c(void)
{
  u32 word;
  LocalView_p2r2_b11_00_002e861c_tmp2 *object_ptr;
  u32 value;
  u32 index;
  u32 data_word;
  u32 state;
  u32 *cursor;
  s32 offset;
  s32 delta;
  sceKernelWaitSema_00476a20(gen_data_0053df6c, 1, 0);
  delta = 0;
  if (0 < ((s32) gen_data_0053df84))
  {
    offset = 0;
    do
    {
      object_ptr = (LocalView_p2r2_b11_00_002e861c_tmp2 *) (GT_LOAD_P(void, gen_ptr_0053df80) + offset);
      state = object_ptr->u32_4;
      cursor = ((void *) object_ptr) + 0x38;
      if (state != 0)
      {
        value = ((s32) state) >> 1;
        index = 1;
        do
        {
          data_word = index + 1;
          if ((value & 1) != 0)
          {
            cursor[index] = ((u32 *) (&object_ptr->u32_4))[index];
          }
          value = ((s32) state) >> (data_word & 0x1f);
          index = data_word;
        }
        while (((s32) data_word) < 0xd);
        *cursor = (*cursor) | state;
        object_ptr->u32_4 = 0;
      }
      delta = delta + 1;
      offset = offset + 0x6c;
    }
    while (((s32) (__INTPTR_TYPE__) delta) < ((s32) (__INTPTR_TYPE__) gen_data_0053df84));
  }
  word = gen_data_0053df8c;
  sceKernelSignalSema_00476a08(gen_data_0053df6c, 1);
  return word;
}
