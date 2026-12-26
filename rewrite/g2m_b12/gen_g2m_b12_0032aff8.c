/* GT PSP EBOOT 0x0032aff8 - leaf helper */
#include "g2m_b12.h"
void gen_g2m_b12_0032aff8(u32 value, u32 value2)
{
  (void) value;
  while (gen_u8_0056515c != '\0')
  {
    GT_LOAD_FN(FnPtr_0032aff8_gen_ptr_004dcc7c, gen_ptr_004dcc7c)();
    FUN_00318820(gen_arru8_00565138, value2, 0xffffffff, 0xffffffff);
  }

  return;
}
