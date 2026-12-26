/* GT PSP EBOOT 0x00330ca0 - leaf helper */
#include "p2_b12_01.h"
void gen_p2_b12_01_00330ca0(Arg0Object_ed4b18 *value)
{
  s32 state;
  u32 result;
  void *aux_ptr;
  state = FUN_0032a6dc();
  result = sceKernelCpuSuspendIntr_00476888();
  if ((value->s32_20 != 0) && (state == value->s32_18))
  {
    state = value->s32_8;
    aux_ptr = GT_LOAD_P(void, value->voidptr_c);
    value->u32_8 = 0;
    value->u32_c = 0;
    if (state != 0)
    {
      if (GT_LOAD_P(LocalView_p2_b12_01_NestedView_00330ca0_1, value->ptr_14) == 0)
      {
        value->s32_10 = state;
      }
      else
      {
        GT_LOAD_P(LocalView_p2_b12_01_NestedView_00330ca0_1, value->ptr_14)->u32_0 = state;
      }
      GT_STORE_P(value->ptr_14 , aux_ptr);
    }
  }
  sceKernelCpuResumeIntr_004768a8(result);
  return;
}
