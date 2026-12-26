/* GT PSP EBOOT 0x00247318 - leaf helper */
#include "r4u_io.h"

void r4u_io_00247318(u32 *object, s32 value2, R4uObj_00247318_object3 *object3)
{
  R4uFrame_00247318 frame;
  u32 *handle;
  u32 result;
  u32 result2;
  void *handle2;
  s32 ref_result;
  u32 word;
  R4uObj_00247318_ptr2 *entry;
  R4uObj_00247318_ptr3 *entry2;
  R4uObj_00247318_ptr4 *entry3;
  u32 *handle3;
  if (1 < value2)
  {
    entry2 = GT_LOAD_P(R4uObj_00247318_ptr3, object3->f_0);
    if (entry2 == 0)
    {
      r4u_callee_00257b7c(r4u_str_004aad38);
      handle2 = 0;
    }
    else
    {
      (void) handle2;
    }
    GT_LOAD_FN(R4uVfn_00247318_1, GT_LOAD_P(R4uVt_00247318_ptr3, entry2->f_0)->f_c)(frame.f_a8, entry2);
    handle2 = GT_LOAD_P(u8, frame.f_a8[0]);
    entry2 = GT_LOAD_P(R4uObj_00247318_ptr3, object3->f_4);
    if (entry2 == 0)
    {
      r4u_callee_00257b7c(r4u_str_004aad38);
    }
    result = GT_LOAD_FN(R4uVfn_00247318_2, GT_LOAD_P(R4uVt_00247318_ptr3, entry2->f_0)->f_dc)(entry2, 0);
    entry2 = GT_LOAD_P(R4uObj_00247318_ptr3, object3->f_4);
    if (entry2 == 0)
    {
      r4u_callee_00257b7c(r4u_str_004aad38);
    }
    result2 = GT_LOAD_FN(R4uVfn_00247318_3, GT_LOAD_P(R4uVt_00247318_ptr3, entry2->f_0)->f_d8)(entry2);
    r4u_callee_0030b6f0(frame.f_60, handle2, result, result2);
    handle = frame.f_a0;
    handle3 = frame.f_60;
    do
    {
      entry3 = (void *) handle3;
      entry = (void *) handle;
      result = entry3->f_4;
      result2 = entry3->f_8;
      word = entry3->f_c;
      entry->f_0 = entry3->f_0;
      handle3 = ((void *) entry3) + 0x10;
      entry->f_4 = result;
      entry->f_8 = result2;
      entry->f_c = word;
      handle = &entry->f_10;
    }
    while (handle3 != (frame.f_60 + 0xc));
    result = entry3->f_18;
    result2 = *handle3;
    entry->f_14 = entry3->f_14;
    entry->f_18 = result;
    entry->f_10 = result2;
    r4u_callee_00281b1c(&frame.f_ac, frame.f_a0[0]);
    if (object != (&frame.f_ac))
    {
      r4u_callee_00257ad8(object, frame.f_ac);
    }
    r4u_callee_002579ec(&frame.f_ac);
    if (((GT_LOAD_P(u8, frame.f_a8[0]) + (-0xc)) != r4u_arru8_00570fd0) && ((ref_result = r4u_callee_0035c804(GT_LOAD_P(u8, frame.f_a8[0]) + (-4), 0xffffffff), ref_result < 1)))
    {
      r4u_callee_0038142c(GT_LOAD_P(u8, frame.f_a8[0]) + (-0xc), frame.f_b0);
    }
  }
  return;
}
