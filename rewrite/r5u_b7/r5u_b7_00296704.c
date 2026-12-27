/* GT PSP EBOOT 0x00296704 - format an array object and its elements as text */
#include "r5u_b7.h"
#include "../include/gt_script.h"

R5uB7StrSlot_00296704 *r5u_b7_00296704(R5uB7StrSlot_00296704 *out, R5uB7Obj_00296704 *object)
{
  u8 *text GT_SLOT_INIT;
  u8 *item GT_SLOT_INIT;
  u8 *name;
  u8 alloc_tmp;
  void *named;
  GT_PTR32(R5uB7Elem_00296704) *begin;
  GT_PTR32(R5uB7Elem_00296704) *end;
  GT_PTR32(R5uB7Elem_00296704) *cursor;
  R5uB7Elem_00296704 *element;
  GT_PTR32(u8) *slot;

  text = 0;
  item = 0;
  if (GT_SCRIPT_FAIL(gt_stack_left(&alloc_tmp) < 0x4000u, "makes a text of a list that holds itself"))
  {
    r5u_callee_002a75dc(&text); /* an empty text */
    slot = r5u_callee_002a7540(&text);
    r5u_callee_00384f44(out, slot);
    r5u_b7_release_string(text, &alloc_tmp);
    return out;
  }
  r5u_callee_002a75dc(&text);
  r5u_callee_002a7a8c(&text, r5u_str_004ae3d4);
  named = GT_LOAD_FN(GtFn_R5uB7Vt_00296704_f_24, GT_LOAD_P(R5uB7Vt_00296704, object->f_0)->f_24)(object);
  name = r5u_callee_00277db0(named);
  r5u_callee_002a7a8c(&text, name);
  r5u_callee_002a7a8c(&text, r5u_str_004ae3d4);
  r5u_callee_002a78f0(&text, (u32)(GT_LOAD_P(GT_PTR32(R5uB7Elem_00296704), object->f_18) - GT_LOAD_P(GT_PTR32(R5uB7Elem_00296704), object->f_14)));
  r5u_callee_002a7a8c(&text, r5u_str_004ae3d8);
  r5u_callee_002a7a8c(&text, r5u_str_004ae3dc);
  begin = GT_LOAD_P(GT_PTR32(R5uB7Elem_00296704), object->f_14);
  end = GT_LOAD_P(GT_PTR32(R5uB7Elem_00296704), object->f_18);
  if (begin != end)
  {
    cursor = begin;
    for (;;)
    {
      if (cursor != begin)
      {
        r5u_callee_002a7a8c(&text, r5u_str_004ae3e0);
      }
      element = GT_LOAD_P(R5uB7Elem_00296704, *cursor);
      if (element == 0)
      {
        r5u_callee_002a7a8c(&text, r5u_str_004ae3e4);
      }
      else
      {
        GT_LOAD_FN(GtFn_R5uB7ElemVt_00296704_f_c, GT_LOAD_P(R5uB7ElemVt_00296704, element->f_0)->f_c)((GT_PTR32(u8) *) &item, element);
        r5u_callee_002a7710(&text, &item);
        r5u_b7_release_string(item, &alloc_tmp);
      }
      slot = r5u_callee_002a7540(&text);
      cursor++;
      if (r5u_b7_rep(GT_LOAD_P(u8, *slot))->length > 0x80u)
      {
        r5u_callee_002a7a8c(&text, r5u_str_004ae3e8);
        break;
      }
      if (cursor == end)
      {
        break;
      }
    }
  }
  r5u_callee_002a7a8c(&text, r5u_str_004ae3f0);
  r5u_callee_002a7a8c(&text, r5u_str_004ae3f4);
  slot = r5u_callee_002a7540(&text);
  r5u_callee_00384f44(out, slot);
  r5u_b7_release_string(text, &alloc_tmp);
  return out;
}
