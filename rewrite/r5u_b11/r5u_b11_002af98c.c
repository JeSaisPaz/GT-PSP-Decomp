/* GT PSP EBOOT 0x002af98c - build a joined string from selected array elements in a JSON source. */
#include "r5u_b11.h"

R5uB11Out_002af98c *r5u_b11_002af98c(R5uB11Out_002af98c *out,
                                     R5uB11TextSource_002af98c *source,
                                     R5uB11ArraySlot_002af98c *target_slot)
{
  R5uB11HArray_002af98c *array GT_SLOT_INIT;
  R5uB11HObj_002af98c *object;
  R5uB11HArray_002af98c *inner GT_SLOT_INIT;
  void *element_value GT_SLOT_INIT;
  u8 *text GT_SLOT_INIT;
  u8 *part GT_SLOT_INIT;
  u8 *result GT_SLOT_INIT;
  u8 alloc_tmp[4];
  s32 index;
  s32 element_index;
  s32 target_count;

  array = 0;
  text = 0;
  result = 0;
  r5u_callee_00381eb8(&text, r5u_str_004afcf4, alloc_tmp);
  r5u_callee_0026b4d8(&array, source, &text);
  r5u_b10_release_string(text, alloc_tmp);
  object = GT_LOAD_P(R5uB11HObj_002af98c, GT_LOAD_P(GT_PTR32(R5uB11HObj_002af98c), array->f_14)[0]);
  if (object == 0)
  {
    r5u_callee_00257b7c(r5u_str_004afc64);
  }
  GT_LOAD_FN(GtFn_R5uB11HVt_002af98c_f_c, GT_LOAD_P(R5uB11HVt_002af98c, object->f_0)->f_c)((GT_PTR32(u8) *) &result, object);
  index = 1;
  while ((s32)(GT_LOAD_P(GT_PTR32(R5uB11HObj_002af98c), array->f_18) - GT_LOAD_P(GT_PTR32(R5uB11HObj_002af98c), array->f_14)) > index)
  {
    element_value = 0;
    r5u_callee_00268410(&element_value, &GT_LOAD_P(GT_PTR32(R5uB11HObj_002af98c), array->f_14)[index]);
    if (element_value == 0)
    {
      r5u_callee_00257b7c(r5u_str_004afcf8);
    }
    text = 0;
    r5u_callee_00381eb8(&text, r5u_str_004afd00, alloc_tmp);
    inner = 0;
    r5u_callee_0026b4d8(&inner, element_value, &text);
    r5u_b10_release_string(text, alloc_tmp);
    object = GT_LOAD_P(R5uB11HObj_002af98c, GT_LOAD_P(GT_PTR32(R5uB11HObj_002af98c), inner->f_14)[0]);
    if (object == 0)
    {
      r5u_callee_00257b7c(r5u_str_004afc64);
    }
    element_index = GT_LOAD_FN(GtFn_R5uB11HVt_002af98c_f_3c, GT_LOAD_P(R5uB11HVt_002af98c, object->f_0)->f_3c)(object);
    if (GT_LOAD_P(R5uB11HArray_002af98c, target_slot->f_0) == 0)
    {
      r5u_callee_00257b7c(r5u_str_004afd04);
    }
    target_count = (s32)(GT_LOAD_P(GT_PTR32(R5uB11HObj_002af98c), GT_LOAD_P(R5uB11HArray_002af98c, target_slot->f_0)->f_18) - GT_LOAD_P(GT_PTR32(R5uB11HObj_002af98c), GT_LOAD_P(R5uB11HArray_002af98c, target_slot->f_0)->f_14));
    if (element_index < target_count)
    {
      object = GT_LOAD_P(R5uB11HObj_002af98c, GT_LOAD_P(GT_PTR32(R5uB11HObj_002af98c), GT_LOAD_P(R5uB11HArray_002af98c, target_slot->f_0)->f_14)[element_index]);
      if (object == 0)
      {
        r5u_callee_00257b7c(r5u_str_004afc64);
      }
      part = 0;
      GT_LOAD_FN(GtFn_R5uB11HVt_002af98c_f_c, GT_LOAD_P(R5uB11HVt_002af98c, object->f_0)->f_c)((GT_PTR32(u8) *) &part, object);
      r5u_callee_00385054(&result, &part);
      r5u_b10_release_string(part, alloc_tmp);
    }
    if ((s32)(GT_LOAD_P(GT_PTR32(R5uB11HObj_002af98c), inner->f_18) - GT_LOAD_P(GT_PTR32(R5uB11HObj_002af98c), inner->f_14)) > 1)
    {
      object = GT_LOAD_P(R5uB11HObj_002af98c, GT_LOAD_P(GT_PTR32(R5uB11HObj_002af98c), inner->f_14)[1]);
      if (object == 0)
      {
        r5u_callee_00257b7c(r5u_str_004afc64);
      }
      part = 0;
      GT_LOAD_FN(GtFn_R5uB11HVt_002af98c_f_c, GT_LOAD_P(R5uB11HVt_002af98c, object->f_0)->f_c)((GT_PTR32(u8) *) &part, object);
      r5u_callee_00385054(&result, &part);
      r5u_b10_release_string(part, alloc_tmp);
    }
    r5u_callee_002579ec(&inner);
    r5u_callee_002579ec(&element_value);
    index = index + 1;
  }
  r5u_callee_002692d4(out, &result);
  r5u_b10_release_string(result, alloc_tmp);
  r5u_callee_002579ec(&array);
  return out;
}
