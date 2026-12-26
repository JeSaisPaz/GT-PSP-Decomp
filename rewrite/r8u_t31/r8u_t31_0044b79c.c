/* GT PSP EBOOT 0x0044b79c - leaf helper */
#include "r8u_t31.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

GenObj_t31_arg0_7ffe04 *r8u_t31_0044b79c(GenObj_t31_arg0_7ffe04 *object, GenObj_t31_arg1_c23688 *object2)
{
  GenFrame_0044b79c frame;
  u32 offset;
  u32 word;
  s32 offset2;
  GenObj_t31_0044b79c_ptr2 *entry;
  u32 offset3;
  s32 offset4;
  u32 state;
  GenObj_t31_0044b79c_ptr2 *entry2;
  s32 offset5;
  if (R8U_A(object2) != R8U_A(object))
  {
    offset5 = object2->f_4;
    entry2 = GT_LOAD_P(GenObj_t31_0044b79c_ptr2, object2->f_0);
    entry = (void *) GT_LOAD_P(void, object->f_0_ptr);
    state = (offset5 - ((s32) R8U_A(entry2))) >> 3;
    if (((u32) ((object->f_8 - ((s32) R8U_A(entry))) >> 3)) < state)
    {
      offset2 = 0;
      offset4 = 0;
      if (state != 0)
      {
        offset2 = state << 3;
        offset4 = gen_callee3_00331da0(offset2);
      }
      gen_callee_0044b134(entry2, offset5, offset4, &frame.f_30);
      gen_callee_0044b124(object->f_0, object->f_4, frame.f_2d);
      if (object->f_0 != 0)
      {
        gen_callee_00331254(*((u32 *) (((void *) object) + 0x0)));
      }
      object->f_8 = offset4 + offset2;
      object->f_0 = offset4;
    }
    else
    {
      offset4 = object->f_4;
      offset = (offset4 - ((s32) R8U_A(entry))) >> 3;
      if (offset < state)
      {
        if (0 < ((s32) offset))
        {
          offset3 = 0;
          do
          {
            word = entry2->f_4;
            offset3 = offset3 + 1;
            entry->f_0 = entry2->f_0;
            entry2 = R8U_P(R8U_A((void *) entry2) + 8);
            entry->f_4 = word;
            entry = R8U_P(R8U_A((void *) entry) + 8);
          }
          while (offset != offset3);
          entry2 = GT_LOAD_P(GenObj_t31_0044b79c_ptr2, object2->f_0);
          offset5 = object2->f_4;
          entry = (void *) GT_LOAD_P(void, object->f_0_ptr);
          offset4 = object->f_4;
        }
        gen_callee2_0044b134(((s32) R8U_A(entry2)) + ((offset4 - ((s32) R8U_A(entry))) & 0xfffffff8U), offset5, offset4, &frame.f_2f);
        offset2 = state << 3;
      }
      else
      {
        if (0 < ((s32) state))
        {
          offset = 0;
          do
          {
            word = entry2->f_4;
            offset = offset + 1;
            entry->f_0 = entry2->f_0;
            entry2 = R8U_P(R8U_A((void *) entry2) + 8);
            entry->f_4 = word;
            entry = R8U_P(R8U_A((void *) entry) + 8);
          }
          while (state != offset);
          offset4 = object->f_4;
        }
        gen_callee2_0044b16c(entry, offset4, &frame.f_2e);
        offset2 = state << 3;
      }
    }
    object->f_4 = object->f_0 + offset2;
  }
  return object;
}
