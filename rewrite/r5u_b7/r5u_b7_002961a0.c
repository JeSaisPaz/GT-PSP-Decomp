/* GT PSP EBOOT 0x002961a0 - join object text of a list with separators */
#include "r5u_b7.h"

R5uB7Out_002961a0 *r5u_b7_002961a0(R5uB7Out_002961a0 *out, R5uB7List_002961a0 *list, R5uB7StrSlot_002961a0 *separator)
{
  u8 *text GT_SLOT_INIT;
  u8 *item GT_SLOT_INIT;
  u8 alloc_tmp;
  s32 count;
  s32 index;
  R5uB7Obj_002961a0 *element;

  text = r5u_data_00570fdc;
  count = (s32)(GT_LOAD_P(GT_PTR32(R5uB7Obj_002961a0), list->f_18) - GT_LOAD_P(GT_PTR32(R5uB7Obj_002961a0), list->f_14));
  if (count > 0)
  {
    for (index = 0; index < count; index++)
    {
      element = GT_LOAD_P(R5uB7Obj_002961a0, GT_LOAD_P(GT_PTR32(R5uB7Obj_002961a0), list->f_14)[index]);
      if (element == 0)
      {
        r5u_callee_00257b7c(r5u_str_004ae328);
      }
      GT_LOAD_FN(GtFn_R5uB7Vt_002961a0_f_c, GT_LOAD_P(R5uB7Vt_002961a0, element->f_0)->f_c)((GT_PTR32(u8) *) &item, element);
      r5u_callee_00385054(&text, &item);
      r5u_b7_release_string(item, &alloc_tmp);
      if (index + 1 == count)
      {
        break;
      }
      r5u_callee_00385054(&text, separator);
    }
  }
  r5u_callee_002692d4(out, &text);
  r5u_b7_release_string(text, &alloc_tmp);
  return out;
}
