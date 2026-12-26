/* GT PSP EBOOT 0x00233dd0 - leaf helper */
#include "gen_save_23.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void *gen_save_23_00233dd0(u32 value_word)
{
  u8 value = (u8) value_word;
  void *handle;
  if (value == '\0')
  {
    if (GT_LOAD_P(void, gen_ptr_004f2750) != 0)
    {
      return GT_LOAD_P(void, gen_ptr_004f2750);
    }
    handle = gen_callee_583cf8_00257c20(0x9dc, 4);
    gen_callee_1dd8f9_00233d94(handle);
    GT_STORE_P(gen_ptr_004f2750 , handle);
  }
  else
  {
    GT_STORE_P(gen_ptr_004f2750 , 0);
  }
  return GT_LOAD_P(void, gen_ptr_004f2750);
}
