/* GT PSP EBOOT 0x002af8ac - leaf helper */
#include "r5u_core.h"

R5uObj_002af8ac_object *r5u_core_002af8ac(R5uObj_002af8ac_object *object, R5uObj_002af8ac_value2 *value2, u32 value3, u32 value4, u32 value5, u32 value6, float fvalue7, float fvalue8)
{
  (void) value3;
  R5uFrame_002af8ac frame;
  R5uObj_002af8ac_ptr *entry;
  s32 offset;
  GT_STORE_P(object->f_0 , r5u_arru8_00570fdc);
  offset = value2->f_2c;
  entry = GT_LOAD_P(R5uObj_002af8ac_ptr, GT_LOAD_P(GT_PTR32(R5uObj_002af8ac_ptr), value2->f_28)[offset]);
  if ((entry != 0) && (offset < value2->f_24))
  {
    GT_LOAD_FN(R5uVfn_002af8ac_1, GT_LOAD_P(R5uVt_002af8ac_ptr, entry->f_0)->f_c)(frame.f_2c, entry, gt_ptr_from_u32(*((u32 *) (((void *) value2) + 0x2c))), gt_ptr_from_u32(value4), gt_ptr_from_u32(value5), gt_ptr_from_u32(value6), fvalue7, fvalue8);
    r5u_callee_003815e0(object, frame.f_2c);
    if (((GT_LOAD_P(u8, frame.f_2c[0]) + (-0xc)) == r5u_arru8_00570fd0) || ((offset = r5u_callee_0035c804(GT_LOAD_P(u8, frame.f_2c[0]) + (-4), 0xffffffff), 0 < offset)))
    {
      offset = value2->f_2c;
    }
    else
    {
      r5u_callee_0038142c(GT_LOAD_P(u8, frame.f_2c[0]) + (-0xc), frame.f_30);
      offset = value2->f_2c;
    }
  }
  value2->f_2c = offset + 1;
  return object;
}
