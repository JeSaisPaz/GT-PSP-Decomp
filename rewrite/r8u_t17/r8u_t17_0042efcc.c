/* GT PSP EBOOT 0x0042efcc - leaf helper */
#include "r8u_t17.h"

void *r8u_t17_0042efcc(u32 value, u32 value2, GenObj_t17_arg2_53c6dd *object3)
{
  GenFrame_0042efcc frame;
  GT_PTR32(GenObj_t17_0042efcc_ptr) *slot;
  GenObj_t17_0042efcc_ptr *entry;
  GenObj_t17_arg2_53c6dd *obj;
  u8 *handle;
  (void) value;
  slot = (GT_PTR32(GenObj_t17_0042efcc_ptr) *)(void *) object3;
  entry = GT_LOAD_P(GenObj_t17_0042efcc_ptr, *slot);
  if ((entry == 0) || ((handle = (u8 *) GT_LOAD_FN(GenVfn_0042efcc_1, GT_LOAD_P(GenVt_0042efcc_ptr, entry->f_0)->f_ec)(entry, slot), handle != GT_LOAD_P(void, gen_ptr_004db7c4))))
  {
    return gt_ptr_from_u32(gen_callee_0042ead4(value2, object3));
  }
  else
  {
    gen_callee_00272aa0(frame.f_20);
    gen_callee_0042ead4(value2, frame.f_20);
    obj = (GenObj_t17_arg2_53c6dd *)GT_LOAD_P(GenObj_t17_0042efcc_ptr, *slot);
    if (obj == 0)
    {
      gen_callee_00257b7c(gen_str_004af0b8);
    }
    GT_LOAD_FN(GenVfn_0042efcc_2, GT_LOAD_P(GenVt_0042efcc_object3, obj->f_0)->f_f4)(obj, frame.f_20);
    return gt_ptr_from_u32(gen_callee_002579ec(frame.f_20));
  }
}
