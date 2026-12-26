/* GT PSP EBOOT 0x00329c98 - leaf helper */
#include "p2r8_b12_00.h"
u32 p2r8_p2r8_b12_00_00329c98(u32 value, u32 value2)
{
  u32 result;
  LocalView_p2r8_b12_00_00329c98_tmp2 *object_ptr;
  LocalView_p2r8_b12_00_00329c98_ptr *item_ptr;
  (void) value;
  result = sceKernelCpuSuspendIntr_00476888();
  if ((value2 & 0xf0000) != 0)
  {
    gen_data_00564d60 = gen_data_00564d60 + 1;
  }
  gen_data_00564d5c = value2;
  sceKernelCpuResumeIntr_004768a8(result);
  if (GT_LOAD_P(void, gen_ptr_005733f8) != 0)
  {
    object_ptr = (LocalView_p2r8_b12_00_00329c98_tmp2 *) GT_LOAD_P(void, ((GT_PTR32(void) *) GT_LOAD_P(void, gen_ptr_005733f8))[1]);
    item_ptr = GT_LOAD_P(void, gen_ptr_005733f8);
    while (1)
    {
      if (GT_LOAD_FN(Vcall_00329c98_1, object_ptr->ptr_8) != 0)
      {
        GT_LOAD_FN(Vcall_00329c98_1, object_ptr->ptr_8)(value2, object_ptr->u32_c);
      }
      item_ptr = GT_LOAD_P(LocalView_p2r8_b12_00_00329c98_ptr, item_ptr->ptr_0);
      if (item_ptr == 0)
        break;
      object_ptr = GT_LOAD_P(LocalView_p2r8_b12_00_00329c98_tmp2, item_ptr->ptr_4);
    }

  }
  return 0;
}
