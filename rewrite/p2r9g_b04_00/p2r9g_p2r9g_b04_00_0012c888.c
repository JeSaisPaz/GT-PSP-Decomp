/* GT PSP EBOOT 0x0012c888 - leaf helper */
#include "p2r9g_b04_00.h"
void p2r9g_p2r9g_b04_00_0012c888(s32 value)
{
  LocalView_p2r9g_b04_00_0012c888_ptr *object_ptr;
  object_ptr = GT_LOAD_P(LocalView_p2r9g_b04_00_0012c888_ptr, ((GT_PTR32(LocalView_p2r9g_b04_00_0012c888_ptr) *) gen_arru8_004ee97c)[value]);
  if (object_ptr != 0)
  {
    GT_LOAD_FN(Vcall_0012c888_1, GT_LOAD_P(Vtable_0012c888_ptr, object_ptr->ptr_0)->ptr_4)(object_ptr);
    ((u32 *) gen_arru8_004ee97c)[value] = 0;
  }
  object_ptr = GT_LOAD_P(LocalView_p2r9g_b04_00_0012c888_ptr, ((GT_PTR32(LocalView_p2r9g_b04_00_0012c888_ptr) *) gen_arru8_004ee96c)[value]);
  if (object_ptr != 0)
  {
    GT_LOAD_FN(Vcall_0012c888_1, GT_LOAD_P(Vtable_0012c888_ptr, object_ptr->ptr_0)->ptr_4)(object_ptr);
    ((u32 *) gen_arru8_004ee96c)[value] = 0;
  }
  return;
}
