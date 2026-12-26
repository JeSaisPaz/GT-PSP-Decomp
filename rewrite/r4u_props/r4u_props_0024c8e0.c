/* GT PSP EBOOT 0x0024c8e0 - leaf helper */
#include "r4u_props.h"

void r4u_props_0024c8e0(R4uObj_0024c8e0_value *value, void *value2)
{
  R4uFrame_0024c8e0 frame;
  void *handle;
  void *handle2;
  void *handle3;
  R4uObj_0024c8e0_ptr *entry;
  R4uObj_0024c8e0_tmp4 *entry2;
  if (value->f_28 != 0)
  {
    if (value2 == 0)
    {
      handle = ((void *) value) + 0x18;
      for (entry2 = GT_LOAD_P(R4uObj_0024c8e0_tmp4, value->f_20); entry2 != handle; entry2 = r4u_callee_0035b100(entry2))
      {
        handle3 = GT_LOAD_P(R4uObj_0024c8e0_ptr, entry2->f_10);
        if (handle3 != 0)
        {
          r4u_callee_0024bc60(handle3);
          r4u_callee2_00360654(handle3);
        }
      }

      r4u_callee_00418c2c(((void *) value) + 0x14, value->f_1c);
      GT_STORE_P(value->f_24 , handle);
      GT_STORE_P(frame.f_34 , frame.f_40 + 1);
      GT_STORE_P(value->f_20 , handle);
      value->f_1c = 0;
      value->f_28_u32 = 0;
      frame.f_2c = 0;
      GT_STORE_P(frame.f_40[1] , 0);
      GT_STORE_P(frame.f_40[2] , 0);
      GT_STORE_P(frame.f_30 , GT_LOAD_P(void, frame.f_34));
      r4u_callee_00418e44(((void *) value) + 0x14, frame.f_40);
      r4u_callee2_00418c2c(frame.f_40, GT_LOAD_P(void, frame.f_40[2]));
    }
    else
    {
      for (entry2 = GT_LOAD_P(R4uObj_0024c8e0_tmp4, value->f_20); ((void *) (((void *) value) + 0x18)) != entry2; entry2 = r4u_callee_0035b100(entry2))
      {
        entry = GT_LOAD_P(R4uObj_0024c8e0_ptr, entry2->f_10);
        handle = r4u_callee3_00331fd8(GT_LOAD_P(void, entry->f_0), value2);
        if (handle == 0)
        {
          if (entry != 0)
          {
            r4u_callee4_0024bc60(entry);
            r4u_callee2_00360654(entry);
          }
          GT_STORE_P(frame.f_40[0] , entry2);
          handle2 = r4u_callee_0035b444(entry2, ((void *) value) + 0x18);
          r4u_callee3_00331254(handle2);
          value->f_28 = value->f_28 + (-1);
          return;
        }
      }

    }
  }
  return;
}
