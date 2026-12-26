/* GT PSP EBOOT 0x00375e68 - leaf helper */
#include "p2r9s_b13_01.h"
u8 *fn_str_getmodreent_00375e68(void)
{
  u32 result;
  LocalView_p2r9s_b13_01_00375e68_ptr *object_ptr;
  s32 state;
  LocalView_p2r9s_b13_01_00375e68_tmp3 *item_ptr;
  u8 *aux_ptr;
  u32 *kernel_context;
  kernel_context = gt_k0();
  if ((kernel_context == 0) || ((item_ptr = gt_ptr_from_u32(kernel_context[1]), item_ptr == 0)))
  {
    sceKernelPrintf_00476960(gen_str_004b1e9c, gen_str_00492e90);
  }
  else
  {
    result = sceKernelCpuSuspendIntr_00476888();
    state = item_ptr->s32_37c;
    object_ptr = (void *) gen_arru32_0056ed1c;
    item_ptr = (LocalView_p2r9s_b13_01_00375e68_tmp3 *) ((__INTPTR_TYPE__) GenSrem(state, 0x20));
    do
    {
      if (state == ((u32 *) object_ptr)[(__UINTPTR_TYPE__) (((void *) item_ptr) + 0x21)])
      {
        aux_ptr = (u8 *) GT_LOAD_P(void, ((GT_PTR32(void) *) object_ptr)[(__UINTPTR_TYPE__) (((void *) item_ptr) + 1)]);
        sceKernelCpuResumeIntr_004768a8(result);
        return aux_ptr;
      }
      object_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b13_01_00375e68_ptr, object_ptr->ptr_0);
    }
    while (object_ptr != 0);
    sceKernelCpuResumeIntr_004768a8(result);
    sceKernelPrintf_00476960(gen_str_004b1ebc, gen_str_00492e90);
  }
  return GT_LOAD_P(void, gen_ptr_004dce60);
}
