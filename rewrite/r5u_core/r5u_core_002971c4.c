/* GT PSP EBOOT 0x002971c4 - leaf helper */
#include "r5u_core.h"

void r5u_core_002971c4(u32 value, u32 value2, s32 value3, R5uObj_002971c4_object4 *object4)
{
  R5uFrame_002971c4 frame;
  u32 offset;
  u8 *cursor;
  u32 cursor2;
  R5uObj_002971c4_ptr *entry;
  (void) value;
  (void) value2;
  if (value3 == 1)
  {
    r5u_callee_00294674(frame.f_2c, gt_ptr_from_u32(value2));
    if (GT_LOAD_P(R5uObjNest_002971c4_1, frame.f_2c[0]) == 0)
    {
      r5u_callee_00257b7c(r5u_str_004ae3cc);
    }
    entry = GT_LOAD_P(R5uObj_002971c4_ptr, object4->f_0);
    if (entry == 0)
    {
      r5u_callee_00257b7c(r5u_str_004ae328);
    }
    offset = GT_LOAD_FN(R5uVfn_002971c4_1, GT_LOAD_P(R5uVt_002971c4_ptr, entry->f_0)->f_3c)(entry);
    r5u_callee_00272aa0(frame.f_30);
    cursor = GT_LOAD_P(u8, GT_LOAD_P(R5uObjNest_002971c4_1, frame.f_2c[0])->f_18);
    cursor2 = (cursor - GT_LOAD_P(u8, GT_LOAD_P(R5uObjNest_002971c4_1, frame.f_2c[0])->f_14)) >> 2;
    if (offset < cursor2)
    {
      r5u_callee2_00381798((u8 *) ((R5uObjNest_002971c4_1 *) ((void *) GT_LOAD_P(R5uObjNest_002971c4_1, frame.f_2c[0]) + 0x14)), GT_LOAD_P(u8, GT_LOAD_P(R5uObjNest_002971c4_1, frame.f_2c[0])->f_14) + (offset * 4), cursor);
    }
    else
    {
      r5u_callee2_00381f30((u8 *) ((R5uObjNest_002971c4_1 *) ((void *) GT_LOAD_P(R5uObjNest_002971c4_1, frame.f_2c[0]) + 0x14)), cursor, offset - cursor2, frame.f_30);
    }
    r5u_callee_002579ec(frame.f_30);
    r5u_callee_002579ec(frame.f_2c);
  }
  return;
}
