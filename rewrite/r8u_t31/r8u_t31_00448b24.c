/* GT PSP EBOOT 0x00448b24 - leaf helper */
#include "r8u_t31.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

void r8u_t31_00448b24(void)
{
  GenVt_00448b24_tmp *entry;
  GenObj_t31_00448b24_ptr *entry2;
  if (GT_LOAD_P(u32, gen_ptr_00573354) != 0)
  {
    entry = R8U_P(GT_LOAD_P(u32, gen_ptr_00573354)[1]);
    entry2 = GT_LOAD_P(u32, gen_ptr_00573354);
    while (1)
    {
      GT_LOAD_FN(GenVfn_00448b24_1, entry->f_8)(0);
      entry2 = GT_LOAD_P(GenObj_t31_00448b24_ptr, entry2->f_0);
      if (entry2 == 0)
        break;
      entry = GT_LOAD_P(void, entry2->f_4);
    }

  }
  return;
}
