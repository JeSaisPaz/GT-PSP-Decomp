/* GT PSP EBOOT 0x0030cfe8 - leaf helper */
#include "gen_bulk2_2c_j.h"

void gen_2c_j_0030cfe8(void)
{
  GenObj_2c_j_0030cfe8_ptr *entry;
  GenObj_2c_j_0030cfe8_ptr2 *entry2;
  entry2 = GT_LOAD_P(void, gen_ptr_00543460);
  if (gen_u8_00543494 == '\0')
  {
    gen_callee_0032a064();
    return;
  }
  for (; entry = GT_LOAD_P(void, gen_ptr_00573350), entry2 != 0; entry2 = GT_LOAD_P(GenObj_2c_j_0030cfe8_ptr2, entry2->f_8))
  {
    gen_callee_0030c5d0(GT_LOAD_P(void, entry2->f_0));
  }

  for (; entry != 0; entry = GT_LOAD_P(GenObj_2c_j_0030cfe8_ptr, entry->f_0))
  {
    gen_callee_0030cf7c(entry->f_4);
  }

  gen_callee_003134d4();
  gen_u8_00543494 = 0;
  return;
}
