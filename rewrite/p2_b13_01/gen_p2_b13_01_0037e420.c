/* GT PSP EBOOT 0x0037e420 - leaf helper */
#include "p2_b13_01.h"
u32 gen_p2_b13_01_0037e420(void)
{
  s32 state;
  u32 offset;
  u8 *aux_ptr;
  s32 delta;
  s32 distance;
  if (gen_data_0056ee4c == 0)
  {
    GT_STORE_P(gen_ptr_005700e4 , (GT_PTR32(void) *) gen_arru8_0056ee54);
    aux_ptr = gen_arru8_0056fcd4;
    GT_STORE_P(gen_ptr_005700e0 , (GT_PTR32(void) *) gen_arru8_0056eec4);
    offset = 0;
    do
    {
      offset = offset + 1;
      *aux_ptr = 0;
      aux_ptr = aux_ptr + 1;
    }
    while (offset < 0x200);
    aux_ptr = gen_arru8_0056fed4;
    offset = 0;
    do
    {
      offset = offset + 1;
      *aux_ptr = 0;
      aux_ptr = aux_ptr + 1;
    }
    while (offset < 0x200);
    gen_data_005700d8 = sceAudioChReserve_00476bb0(0xffffffff, 0x1c0, 0);
    if ((-1) < ((s32) gen_data_005700d8))
    {
      distance = 0;
      delta = 0;
      while (1)
      {
        state = sceAudioChReserve_00476bb0(0xffffffff, 0x100, 0);
        *((s32 *) (gen_arru8_005700ec + delta)) = state;
        if (state < 0)
          break;
        distance = distance + 1;
        delta = distance * 4;
        if (2 < distance)
        {
          gen_data_0056ee4c = 1;
          return 0;
        }
      }

      while (distance = distance + (-1), (-1) < distance)
      {
        sceAudioChRelease_00476bb8(distance);
      }

      sceAudioChRelease_00476bb8(gen_data_005700d8);
    }
  }
  return 0x80440001;
}
