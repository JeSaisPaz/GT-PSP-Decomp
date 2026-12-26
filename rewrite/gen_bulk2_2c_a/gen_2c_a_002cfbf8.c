/* GT PSP EBOOT 0x002cfbf8 - leaf helper */
#include "gen_bulk2_2c_a.h"

u32 gen_2c_a_002cfbf8(void)
{
  u32 word;
  word = 0;
  if (GT_LOAD_P(void, gen_ptr_0053c4cc) != 0)
  {
    word = *((u32 *) (GT_LOAD_P(void, gen_ptr_0053c4cc) + 0x18));
  }
  return word;
}
