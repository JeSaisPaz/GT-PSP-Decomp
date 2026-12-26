/* GT PSP EBOOT 0x00249508 - leaf helper */
#include "r4u_io.h"

void fn_str_font_logoimage_psp_bin_00249508(void)
{
  void *handle;
  if (GT_LOAD_P(void, r4u_ptr_004f28e8) == 0)
  {
    handle = r4u_callee_0035e344(0xa8);
    r4u_callee_00249420(handle);
    GT_STORE_P(r4u_ptr_004f28e8 , handle);
    r4u_callee_00248d1c(handle);
    r4u_callee_00249db8(GT_LOAD_P(void, r4u_ptr_004f28e8), r4u_str_004ab14c);
    return;
  }
  return;
}
