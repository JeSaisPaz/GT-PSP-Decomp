/* GT PSP EBOOT 0x001c0cd0 - leaf helper */
#include "g2x_extra.h"
void fn_str_mmanager_001c0cd0(s32 value, s32 value2)
{
  if (value == 1)
  {
    if (value2 == 0xffff)
    {
      FUN_8b3a_0028e114(gen_arru32_004f0e7c, gen_str_004a230c, 0x80, gt_u32_from_ptr((const void *) gen_func_001c00ac), gen_code_001c39e4, gen_code_001c00d0);
      thunk_FUN_003304b0(gen_arru8_004f0e98);
      FUN_8b3a_0028e114(gen_arru32_004f0e64, gen_str_004a2318, 0x4d0, gt_u32_from_ptr((const void *) gen_func_001c010c), gen_code_001c45a0, gen_code_001c0130);
      FUN_0028e114(gen_arru32_004f0e4c, gen_str_004a232c, 0x260, gen_code_001c0560, gen_code_001c4674, gen_code_001c0584);
      return;
    }
  }
  else
    if ((value == 0) && (value2 == 0xffff))
  {
    sceKernelDeleteLwMutex_00324dc4(gen_arru8_004f0e98);
    return;
  }
  return;
}
