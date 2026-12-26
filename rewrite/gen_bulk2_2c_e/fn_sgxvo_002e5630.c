/* GT PSP EBOOT 0x002e5630 - leaf helper */
#include "gen_bulk2_2c_e.h"

void fn_sgxvo_002e5630(u32 value, u32 value2, s32 value3, s32 value4)
{
  s32 offset;
  s32 offset2;
  s32 offset3;
  if (((value < 0x20) && (value2 < 3)) && (value3 <= value4))
  {
    offset = *((s32 *) (void *) ((u8 *) gen_arrs32_0053ca44 + (value2 * 0x10)));
    offset3 = offset + value3;
    offset2 = offset + value4;
    if ((offset <= offset3) && (offset3 <= (*((s32 *) (void *) ((u8 *) gen_arrs32_0053ca48 + (value2 * 0x10))))))
    {
      if ((offset <= offset2) && (offset2 <= (*((s32 *) (void *) ((u8 *) gen_arrs32_0053ca48 + (value2 * 0x10))))))
      {
        offset = ((value2 * 0x20) + value) * 0x10;
        *((s32 *) (void *) ((u8 *) gen_arrs32_0053cad0 + offset)) = offset3;
        *((s32 *) (void *) ((u8 *) gen_arrs32_0053cac8 + offset)) = offset2;
        *((s32 *) (void *) ((u8 *) gen_arrs32_0053cacc + offset)) = (offset2 - offset3) + 1;
        *((s32 *) (void *) ((u8 *) gen_arrs32_0053cac4 + offset)) = offset3;
        return;
      }
    }
  }
  if ((gen_data_004dbb3c & 1) != 0)
  {
    gen_callee_002d43b8(GT_LOAD_P(void, gen_ptr_004dbb40), gen_str_0048dab4, 0xb2, gen_str_0048dabc, value, value2, value3, value4);
  }
  return;
}
