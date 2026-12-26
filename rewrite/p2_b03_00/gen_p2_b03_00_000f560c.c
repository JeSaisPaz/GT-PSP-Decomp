/* GT PSP EBOOT 0x000f560c - leaf helper */
#include "p2_b03_00.h"
void gen_p2_b03_00_000f560c(Arg0Object_095ca5 *value, u32 value2, u32 value3, u32 value4, u32 value5, u32 value6, float fvalue7, float fvalue8)
{
  (void) value2;
  u8 result;
  LocalView_p2_b03_00_000f560c_ptr *object_ptr;
  LocalView_p2_b03_00_000f560c_tmp *item_ptr;
  item_ptr = GT_LOAD_P(LocalView_p2_b03_00_000f560c_tmp, value->ptr_8);
  if ((((u8) item_ptr->s8_14) == '\0') && ((object_ptr = GT_LOAD_P(LocalView_p2_b03_00_000f560c_ptr, item_ptr->ptr_10), object_ptr != 0)))
  {
    result = GT_LOAD_FN(Vcall_000f560c_1, GT_LOAD_P(Vtable_000f560c_ptr, object_ptr->ptr_0)->ptr_8)(object_ptr, ((void *) item_ptr) + 4, gt_ptr_from_u32(value3), gt_ptr_from_u32(value4), gt_ptr_from_u32(value5), gt_ptr_from_u32(value6), fvalue7, fvalue8);
    item_ptr->u8_14 = result;
  }
  return;
}
