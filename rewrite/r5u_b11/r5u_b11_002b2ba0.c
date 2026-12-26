/* GT PSP EBOOT 0x002b2ba0 - encode an object dump into six byte values and wrap them in an HArray. */
#include "r5u_b11.h"

void r5u_b11_002b2ba0(R5uB11ValueSlot_002b2ba0 *output, s32 count, R5uB11HObjSlot_002b2ba0 *object_slot)
{
  R5uB11HObj_002b2ba0 *object;
  R5uB11HArray_002b2ba0 *array GT_SLOT_INIT;
  u8 *string GT_SLOT_INIT;
  u32 parsed[16];
  s32 values[6];
  u8 alloc_tmp[4];
  u32 index;

  if (count <= 0)
  {
    return;
  }
  object = GT_LOAD_P(R5uB11HObj_002b2ba0, object_slot->f_0);
  if (object == 0)
  {
    r5u_callee_00257b7c(r5u_str_004b019c);
  }
  GT_LOAD_FN(GtFn_R5uB11HVt_002b2ba0_f_c, GT_LOAD_P(R5uB11HVt_002b2ba0, object->f_0)->f_c)((GT_PTR32(u8) *) &string, object);
  r5u_callee_0030ac60(parsed, string);
  values[0] = (s32)(s16)(parsed[13] & 0xffffu);
  values[1] = (s32)((parsed[13] >> 16) & 0xffu);
  values[2] = (s32)((parsed[13] >> 24) & 0xffu);
  values[3] = (s32)(parsed[14] & 0xffu);
  values[4] = (s32)((parsed[14] >> 8) & 0xffu);
  values[5] = (s32)((parsed[14] >> 16) & 0xffu);
  array = 0;
  r5u_callee_00294c1c(&array, 6);
  for (index = 0; index < 6; index++)
  {
    void *temp GT_SLOT_INIT;
    temp = 0;
    r5u_callee_00281b1c(&temp, values[index]);
    if ((void *)(GT_LOAD_P(GT_PTR32(void), array->f_14) + index) != (void *)&temp)
    {
      r5u_callee_00257ad8(GT_LOAD_P(GT_PTR32(void), array->f_14) + index, temp);
    }
    r5u_callee_002579ec(&temp);
  }
  if ((void *)output != (void *)&array)
  {
    r5u_callee_00257ad8(output, array);
  }
  r5u_callee_002579ec(&array);
  r5u_b10_release_string(string, alloc_tmp);
}
