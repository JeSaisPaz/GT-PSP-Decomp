/* GT PSP EBOOT 0x003601d0 - leaf helper */
#include "p2r9g_b13_00.h"
void fn_str_gthread_lock_003601d0(void)
{
  s32 word;
  gen_data_0056e1b8 = sceKernelCreateMutex_00476ad0(gen_str_004b1b6c, 0x200, 0, 0);
  word = (s32) ((__INTPTR_TYPE__) GT_LOAD_P(void, gen_ptr_004ddf30));
  if (GT_LOAD_P(void, gen_ptr_004ddf30) == 0)
  {
    FUN_00373b1c(gt_u32_from_ptr((const void *)gen_func_00360188));
    gen_data_0056e1bc = (s32) ((__INTPTR_TYPE__) GT_LOAD_P(void, gen_ptr_004ddf30));
    GT_STORE_P(gen_ptr_004ddf30 , (void *) gen_arru8_0056e1b8);
    return;
  }
  GT_STORE_P(gen_ptr_004ddf30 , (void *) gen_arru8_0056e1b8);
  gen_data_0056e1bc = word;
  return;
}
