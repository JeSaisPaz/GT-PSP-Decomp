/* GT PSP EBOOT 0x0022e974 - leaf helper */
#include "gen_save_22.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_save_22_0022e974(GenObj_save_22_arg0_0d0ba0 *object, u32 value2, u32 value3, float fvalue4)
{
  GenFrame_0022e974 frame;
  s32 offset;
  GenObj_save_22_0022e974_ptr *entry;
  entry = (void *) GT_LOAD_P(void, object->f_42c_ptr);
  GT_STORE_P(object->f_0 , gen_tbl_004b4ac8);
  if (entry != 0)
  {
    GT_LOAD_FN(GenVfn_0022e974_1, GT_LOAD_P(GenVt_0022e974_ptr, entry->f_0)->f_4)(entry, gt_ptr_from_u32(value2), gt_ptr_from_u32(value3), fvalue4);
  }
  object->f_42c = 0;
  gen_callee_56a67d_003836e0(object->f_420, object->f_424, frame.f_20);
  offset = object->f_420;
  if (offset != 0)
  {
    gen_callee_8d52c2_00257c54(offset, ((object->f_428 - offset) >> 2) << 2, 4);
  }
  gen_callee_3403e7_002579ec(((void *) object) + 0x14);
  return gen_callee_cf9bd4_002740b0(object);
}
