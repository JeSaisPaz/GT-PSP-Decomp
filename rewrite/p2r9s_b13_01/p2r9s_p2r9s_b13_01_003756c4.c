/* GT PSP EBOOT 0x003756c4 - leaf helper */
#include "p2r9s_b13_01.h"
void *p2r9s_p2r9s_b13_01_003756c4(void)
{
  u32 *kernel_context;
  kernel_context = gt_k0();
  if ((kernel_context == 0) || (kernel_context[1] == 0))
  {
    return GT_LOAD_P(void, gen_ptr_004dce60);
  }
  return gt_ptr_from_u32(kernel_context[1]);
}
