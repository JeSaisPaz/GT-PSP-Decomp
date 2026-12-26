/* GT PSP EBOOT 0x0025f714 - leaf helper */
#include "r4u_rest.h"

void r4u_rest_0025f714(R4uObj_0025f714_value *value, R4uObj_0025f714_value2 *value2)
{
  R4uFrame_0025f714 frame;
  void *handle;
  s32 offset;
  u32 word;
  R4uObj_0025f714_tmp4 *entry;
  u32 result;
  r4u_callee_0025e17c(gt_u32_from_ptr(value), gt_u32_from_ptr(value2));
  result = value2->f_28;
  handle = r4u_callee2_00257c20(0x34, 4);
  r4u_callee_0028cfe4(handle, result);
  GT_STORE_P(frame.f_30 , handle);
  r4u_callee3_00257ab8(frame.f_2c, &frame.f_30);
  if (((void *) (&value->f_c)) != frame.f_2c)
  {
    r4u_callee_00257ad8(&value->f_c, frame.f_2c[0]);
  }
  r4u_callee_002579ec(frame.f_2c);
  entry = GT_LOAD_P(R4uObj_0025f714_tmp4, value->f_c);
  if (entry == 0)
  {
    r4u_callee_00257b7c(r4u_str_004ac2f0);
  }
  r4u_callee_0028d09c(entry, value2);
  entry = GT_LOAD_P(R4uObj_0025f714_tmp4, value->f_c);
  if (entry == 0)
  {
    r4u_callee_00257b7c(r4u_str_004ac2f0);
    offset = value->f_8;
  }
  else
  {
    offset = value->f_8;
  }
  entry = (void *) GT_LOAD_P(void, entry->f_30_ptr);
  if (entry == 0)
  {
    r4u_callee_00257b7c(r4u_str_004ac2a4);
  }
  r4u_callee2_003815e0(((void *) entry) + 0x2c, offset + 4);
  entry = GT_LOAD_P(R4uObj_0025f714_tmp4, value->f_c);
  if (entry == 0)
  {
    r4u_callee_00257b7c(r4u_str_004ac2f0);
    word = value->f_4;
  }
  else
  {
    word = value->f_4;
  }
  entry = (void *) GT_LOAD_P(void, entry->f_30_ptr);
  if (entry == 0)
  {
    r4u_callee_00257b7c(r4u_str_004ac2a4);
  }
  entry->f_30 = word >> 8;
  return;
}
