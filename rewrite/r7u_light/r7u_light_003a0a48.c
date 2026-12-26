/* GT PSP EBOOT 0x003a0a48 - leaf helper */
#include "r7u_light.h"

R7uObj_003a0a48_object *r7u_light_003a0a48(R7uObj_003a0a48_object *object, R7uObj_003a0a48_value2 *value2, u32 value3)
{
  R7uObj_003a0a48_ptr *ptr;
  R7uObj_003a0a48_ptr2 *ptr2;
  R7uObj_003a0a48_tmp *tmp;
  u8 *tmp2;
  ptr = (R7uObj_003a0a48_ptr *) r7u_callee_0035e344(0x60);
  GT_STORE_P(ptr->f_0 , &r7u_ptr_004bd218);
  GT_STORE_P(object->f_0 , (u8 *) ptr);
  ptr2 = (R7uObj_003a0a48_ptr2 *) r7u_callee_0035e344(0x10);
  ptr2->f_4 = 1;
  ptr2->f_8 = 1;
  GT_STORE_P(ptr2->f_c , ptr);
  GT_STORE_P(ptr2->f_0 , &r7u_ptr_004bd258);
  GT_STORE_P(object->f_4 , (u8 *) ptr2);
  r7u_callee_0038a380(((s32 *) object) + 1, ptr, ptr);
  tmp = GT_LOAD_P(void, object->f_0);
  tmp2 = gt_ptr_from_u32((u32) r7u_callee_000814a8(value2->f_4 + 4, value3));
  GT_STORE_P(tmp->f_50 , tmp2);
  r7u_callee_0034a648(((u8 *) tmp) + 0x10);
  return object;
}
