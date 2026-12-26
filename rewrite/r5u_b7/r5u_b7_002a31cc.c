/* GT PSP EBOOT 0x002a31cc - append bytes from an object buffer to a string slot */
#include "r5u_b7.h"

void r5u_b7_002a31cc(s8 reverse, R5uB7ObjSlot_002a31cc *object_slot, s32 count, R5uB7StrSlot_002a31cc *text)
{
  R5uB7Obj_002a31cc *object;
  R5uB7StringRep *rep;
  u8 *chars;
  u8 *data;
  u32 length;
  s32 index;
  s32 dst_index;

  object = GT_LOAD_P(R5uB7Obj_002a31cc, object_slot->f_0);
  if (object != 0)
  {
    if (count == -1)
    {
      count = GT_LOAD_FN(GtFn_R5uB7Vt_002a31cc_f_d8, GT_LOAD_P(R5uB7Vt_002a31cc, object->f_0)->f_d8)(object);
    }
    if (count != 0)
    {
      r5u_callee_00382598(text, (u32)count, 0);
      chars = GT_LOAD_P(u8, text->f_0);
      rep = r5u_b7_rep(chars);
      if (rep->refs < 0)
      {
        length = rep->length;
      }
      else
      {
        r5u_callee_00384ff8(text);
        chars = GT_LOAD_P(u8, text->f_0);
        length = r5u_b7_rep(chars)->length;
      }
      object = GT_LOAD_P(R5uB7Obj_002a31cc, object_slot->f_0);
      if (object == 0)
      {
        r5u_callee_00257b7c(r5u_str_004aef34);
      }
      data = GT_LOAD_FN(GtFn_R5uB7Vt_002a31cc_f_dc, GT_LOAD_P(R5uB7Vt_002a31cc, object->f_0)->f_dc)(object, 0);
      for (index = 0; index < count; index++)
      {
        if (reverse != 0)
        {
          dst_index = count - 1 - index;
        }
        else
        {
          dst_index = index;
        }
        chars[(s32) (length - (u32)count + (u32)dst_index)] = data[index];
      }
    }
  }
}
