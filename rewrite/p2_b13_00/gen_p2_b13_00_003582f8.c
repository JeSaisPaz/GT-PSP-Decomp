/* GT PSP EBOOT 0x003582f8 - leaf helper */
#include "p2_b13_00.h"
void gen_p2_b13_00_003582f8(Arg0Object_402260 *value, Arg1Object_a66d99 *object2, s32 value3)
{
  gen_data_0056a12c = sceKernelCpuSuspendIntr_00476888();
  if ((*((s32 *) (((u8 *) GT_LOAD_P(void, value->voidptr_c)) + (value3 * 4)))) == 0)
  {
    thunk_FUN_0035c804(((void *) object2) + 4, 1);
    GT_STORE_P(*((GT_PTR32(s32) *) (((u8 *) GT_LOAD_P(void, value->voidptr_c)) + (value3 * 4))), (void *) object2);
  }
  else
    if (object2 != 0)
  {
    GT_LOAD_FN(Vcall_003582f8_1, GT_LOAD_P(Vtable_003582f8_object2, object2->ptr_0)->ptr_4)(object2);
  }
  sceKernelCpuResumeIntr_004768a8(gen_data_0056a12c);
  return;
}
