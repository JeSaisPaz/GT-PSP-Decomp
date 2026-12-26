/* GT PSP EBOOT 0x00330c1c - leaf helper */
#include "p2_b12_01.h"
void gen_p2_b12_01_00330c1c(Arg0Object_e07b8f *value)
{
  s32 state;
  u32 result;
  s32 *aux_ptr;
  state = FUN_0032a6dc();
  result = sceKernelCpuSuspendIntr_00476888();
  if (((value->s32_20 != 0) && (state == value->s32_18)) && ((aux_ptr = GT_LOAD_P(void, value->voidptr_8), aux_ptr != 0)))
  {
    state = *aux_ptr;
    value->s32_8 = state;
    if (state == 0)
    {
      value->u32_c = 0;
    }
    *aux_ptr = 0;
    if (GT_LOAD_P(LocalView_p2_b12_01_NestedView_00330c1c_1, value->ptr_14) == 0)
    {
      GT_STORE_P(value->ptr_10 , aux_ptr);
    }
    else
    {
      GT_STORE_P(GT_LOAD_P(LocalView_p2_b12_01_NestedView_00330c1c_1, value->ptr_14)->ptr_0 , aux_ptr);
    }
    GT_STORE_P(value->ptr_14 , (void *) aux_ptr);
  }
  sceKernelCpuResumeIntr_004768a8(result);
  return;
}
