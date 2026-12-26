/* GT PSP EBOOT 0x00296448 - leaf helper */
#include "r5u_core.h"

void r5u_core_00296448(u32 *object, u32 value2, s32 value3, R5uObj_00296448_object4 *object4)
{
  R5uFrame_00296448 frame;
  u32 result;
  u32 result2;
  s32 word;
  void *handle;
  R5uObj_00296448_ptr *entry;
  (void) value2;
  if (value3 == 1)
  {
    r5u_callee_00294674(&frame.f_24, gt_ptr_from_u32(value2));
    handle = GT_LOAD_P(R5uObjNest_00296448_1, frame.f_24);
    if (GT_LOAD_P(R5uObjNest_00296448_1, frame.f_24) == 0)
    {
      r5u_callee_00257b7c(r5u_str_004ae3cc);
      entry = GT_LOAD_P(R5uObj_00296448_ptr, object4->f_0);
    }
    else
    {
      entry = GT_LOAD_P(R5uObj_00296448_ptr, object4->f_0);
    }
    if (entry == 0)
    {
      r5u_callee_00257b7c(r5u_str_004ae328);
      word = 0;
    }
    else
    {
      (void) word;
    }
    result = GT_LOAD_FN(R5uVfn_00296448_1, GT_LOAD_P(R5uVt_00296448_ptr, entry->f_0)->f_3c)(entry);
    if (GT_LOAD_P(R5uObjNest_00296448_1, frame.f_24) == 0)
    {
      r5u_callee_00257b7c(r5u_str_004ae3cc);
    }
    r5u_callee_00295728(&frame.f_28, handle, result, (GT_LOAD_P(R5uObjNest_00296448_1, frame.f_24)->f_18 - GT_LOAD_P(R5uObjNest_00296448_1, frame.f_24)->f_14) >> 2);
    if (object != (&frame.f_28))
    {
      r5u_callee_00257ad8(object, frame.f_28);
    }
    r5u_callee_002579ec(&frame.f_28);
    r5u_callee_002579ec(&frame.f_24);
  }
  else
    if (value3 == 2)
  {
    r5u_callee_00294674(&frame.f_30, gt_ptr_from_u32(value2));
    if (frame.f_30 == 0)
    {
      r5u_callee_00257b7c(r5u_str_004ae3cc);
      entry = GT_LOAD_P(R5uObj_00296448_ptr, object4->f_0);
    }
    else
    {
      entry = GT_LOAD_P(R5uObj_00296448_ptr, object4->f_0);
    }
    if (entry == 0)
    {
      r5u_callee_00257b7c(r5u_str_004ae328);
      handle = 0;
    }
    else
    {
      (void) handle;
    }
    result = GT_LOAD_FN(R5uVfn_00296448_1, GT_LOAD_P(R5uVt_00296448_ptr, entry->f_0)->f_3c)(entry);
    entry = GT_LOAD_P(R5uObj_00296448_ptr, object4->f_4);
    if (entry == 0)
    {
      r5u_callee_00257b7c(r5u_str_004ae328);
    }
    result2 = GT_LOAD_FN(R5uVfn_00296448_1, GT_LOAD_P(R5uVt_00296448_ptr, entry->f_0)->f_3c)(entry);
    r5u_callee2_00295728(&frame.f_2c, frame.f_30, result, result2);
    if (object != (&frame.f_2c))
    {
      r5u_callee_00257ad8(object, frame.f_2c);
    }
    r5u_callee_002579ec(&frame.f_2c);
    r5u_callee2_002579ec(&frame.f_30);
  }
  return;
}
