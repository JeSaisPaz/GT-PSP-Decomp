/* GT PSP EBOOT 0x002aa3e0 - dump every value node returned by slot 0x20 and the base value. */
#include "r5u_b10.h"

void r5u_b10_002aa3e0(R5uB10DumpObj_002aa3e0 *object, void *dump, u32 value3, u32 value4, u32 value5, u32 value6, float fvalue7)
{
  (void) value3;
  R5uB10DumpObj_002aa3e0 *base GT_SLOT_INIT;
  R5uB10DumpObj_002aa3e0 *value;
  R5uB10ListNode_002aa3e0 sentinel;
  R5uB10ListNode_002aa3e0 *node;

  base = 0;
  GT_STORE_P(sentinel.f_0 , &sentinel);
  GT_STORE_P(sentinel.f_4 , &sentinel);
  GT_LOAD_FN(GtFn_R5uB10DumpVt_002aa3e0_f_20, GT_LOAD_P(R5uB10DumpVt_002aa3e0, object->f_0)->f_20)((GT_PTR32(R5uB10DumpObj_002aa3e0) *) &base, object, &sentinel, gt_ptr_from_u32(value4), gt_ptr_from_u32(value5), gt_ptr_from_u32(value6), fvalue7);
  node = GT_LOAD_P(R5uB10ListNode_002aa3e0, sentinel.f_0);
  while (node != &sentinel)
  {
    value = GT_LOAD_P(R5uB10DumpObj_002aa3e0, node->f_8);
    if (value == 0)
    {
      r5u_callee_00257b7c(r5u_str_004af974);
    }
    GT_LOAD_FN(GtFn_R5uB10DumpVt_002aa3e0_f_18, GT_LOAD_P(R5uB10DumpVt_002aa3e0, value->f_0)->f_18)(value, dump);
    node = GT_LOAD_P(R5uB10ListNode_002aa3e0, node->f_0);
  }
  if (base != 0)
  {
    GT_LOAD_FN(GtFn_R5uB10DumpVt_002aa3e0_f_18, GT_LOAD_P(R5uB10DumpVt_002aa3e0, base->f_0)->f_18)(base, dump);
  }
  r5u_callee_002579ec(&base);
  r5u_callee_00431220(&sentinel);
}
