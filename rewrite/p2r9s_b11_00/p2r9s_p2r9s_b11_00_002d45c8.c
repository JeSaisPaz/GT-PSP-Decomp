/* GT PSP EBOOT 0x002d45c8 - leaf helper */
#include "p2r9s_b11_00.h"
void p2r9s_p2r9s_b11_00_002d45c8(s32 value)
{
  if (value != 0)
  {
    ((void (*)(s32)) ((__INTPTR_TYPE__) GT_LOAD_P(void, gen_ptr_004dbb38)))(value);
    __asm__ volatile("" ::: "memory"); /* jalr + epilogue like the original, not a sibling call */
  }
  return;
}
