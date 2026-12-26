/* GT PSP EBOOT 0x00344bfc - leaf helper */
#include "gen_bulk2_33_b.h"

GT_PTR32(u8) *gen_33_b_00344bfc(s32 *object)
{
  GT_PTR32(u8) *handle;
  if ((*object) == 0)
  {
    handle = gen_arru8ptr_004b1668;
  }
  else
  {
    handle = gen_arru8ptr_004b1660;
    if ((*object) != 1)
    {
      handle = gen_tbl_004b1664;
    }
  }
  return handle;
}
