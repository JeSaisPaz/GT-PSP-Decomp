/* GT PSP EBOOT 0x0030cef0 - leaf helper */
#include "gen_bulk2_2c_j.h"

void gen_2c_j_0030cef0(void)
{
  GenObj_2c_j_0030cef0_ptr *entry;
  GenObj_2c_j_0030cef0_ptr2 *entry2;
  if (gen_u8_00543494 != '\0')
  {
    gen_callee_0032a064();
    return;
  }
  gen_u8_00543494 = 1;
  gen_callee_00313924();
  for (entry2 = GT_LOAD_P(void, gen_ptr_00573350); entry = GT_LOAD_P(void, gen_ptr_00543460), entry2 != 0; entry2 = GT_LOAD_P(GenObj_2c_j_0030cef0_ptr2, entry2->f_0))
  {
    gen_callee_0030ce58(entry2->f_4);
  }

  for (; entry != 0; entry = GT_LOAD_P(GenObj_2c_j_0030cef0_ptr, entry->f_8))
  {
    gen_callee_0030c598(GT_LOAD_P(void, entry->f_0));
  }

  return;
}
