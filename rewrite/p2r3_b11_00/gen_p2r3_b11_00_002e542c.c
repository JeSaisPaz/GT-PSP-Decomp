/* GT PSP EBOOT 0x002e542c - leaf helper */
#include "p2r3_b11_00.h"
s32 gen_p2r3_b11_00_002e542c(s32 value)
{
  s32 offset;
  s32 delta;
  FUN_00332018(gen_arru32_0053ca38, 0, 0x108c);
  gen_data_0053ca40 = value;
  GT_STORE_P(gen_ptr_0053ca3c , (GT_PTR32(void) *) fn_sgxsys_35d9_002d44b4(value * 0x38, 1));
  offset = 0;
  if (GT_LOAD_P(void, gen_ptr_0053ca3c) != 0)
  {
    if (0 < ((s32) gen_data_0053ca40))
    {
      delta = 0;
      do
      {
        *((s32 *) (((u8 *) GT_LOAD_P(void, gen_ptr_0053ca3c)) + delta)) = offset;
        offset = offset + 1;
        delta = delta + 0x38;
      }
      while (((s32) (__INTPTR_TYPE__) offset) < ((s32) (__INTPTR_TYPE__) gen_data_0053ca40));
    }
    gen_data_0053ca38 = 1;
    offset = 1;
  }
  return offset;
}
