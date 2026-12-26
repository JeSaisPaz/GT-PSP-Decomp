/* GT PSP EBOOT 0x003a64e0 - leaf helper */
#include "gen_bulk2_38_c_nt.h"

void gen_38_c_nt_003a64e0(GenObj_38_c_nt_arg0_c58c21 *value, void *value2)
{
  if (value != value2)
  {
    GT_STORE_P(value->f_a4 , gen_tbl_004bdaa8);
    while (value2 != (((void *) value) + 0xac))
    {
      GT_STORE_P(value->f_150 , gen_tbl_004bdaa8);
      value = ((void *) value) + 0xac;
    }

  }
  return;
}
