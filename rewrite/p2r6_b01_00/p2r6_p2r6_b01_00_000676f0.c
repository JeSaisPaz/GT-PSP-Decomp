/* GT PSP EBOOT 0x000676f0 - leaf helper */
#include "p2r6_b01_00.h"
void p2r6_p2r6_b01_00_000676f0(s32 value, s32 value2)
{
  u32 *aux_ptr;
  u32 *temp_ptr;
  LocalView_p2r6_b01_00_000676f0_ptr3 *object_ptr;
  if (value == 1)
  {
    if (value2 == 0xffff)
    {
      temp_ptr = (void *) gen_arru32_004dee58;
      do
      {
        object_ptr = (LocalView_p2r6_b01_00_000676f0_ptr3 *) (((u8 *) temp_ptr) + 12);
        FUN_0038fa70(temp_ptr);
        temp_ptr = (void *) object_ptr;
      }
      while (((void *) object_ptr) != gen_arru32_004dee88);
      gen_data_004dee88 = 0;
      thunk_FUN_003304b0(gen_arru8_004dee30);
      return;
    }
  }
  else
    if ((value == 0) && (value2 == 0xffff))
  {
    sceKernelDeleteLwMutex_00324dc4(gen_arru8_004dee30);
    temp_ptr = (void *) gen_arru32_004dee88;
    object_ptr = (void *) gen_arru32_004dee7c;
    do
    {
      (void) aux_ptr;
      temp_ptr = (u32 *) (((u8 *) temp_ptr) + (-12));
      object_ptr = ((void *) object_ptr) + (-12);
      GT_LOAD_FN(Vcall_000676f0_1, GT_LOAD_P(Vtable_000676f0_ptr3, object_ptr->ptr_0)->ptr_0)(temp_ptr);
    }
    while (temp_ptr != gen_arru32_004dee58);
  }
  return;
}
