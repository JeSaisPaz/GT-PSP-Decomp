/* GT PSP EBOOT 0x00340948 - leaf helper */
#include "gen_bulk2_33_a_nt.h"

void gen_33_a_nt_00340948(GenObj_33_a_nt_arg0_0b416a *object, u32 value2, u32 value3, s32 value4)
{
  GenFrame_00340948 frame;
  s32 state;
  GenObj_33_a_nt_00340948_ptr *entry;
  u32 word;
  u32 offset;
  GenObj_33_a_nt_00340948_ptr2 *entry2;
  u32 offset2;
  u32 state2;
  GenObj_33_a_nt_00340948_ptr3 *entry3;
  (void) value2;
  state = GT_LOAD_FN(GenVfn_00340948_1, GT_LOAD_P(GenVt_00340948_object, object->f_0)->f_a4)(object, gt_ptr_from_u32(value2), gt_ptr_from_u32(value3), value4);
  if (state != 0)
  {
    state = GT_LOAD_FN(GenVfn_00340948_2, GT_LOAD_P(GenVt_00340948_object, object->f_0)->f_a0)(object);
    if (state == 0)
    {
      gen_callee_0034085c(object, 0);
      gen_callee_0033e710(object, 0);
    }
    else
    {
      entry = gen_callee2_0033b3c8(((void *) object) + 0x8dc);
      if (entry != 0)
      {
        entry3 = GT_LOAD_P(GenObj_33_a_nt_00340948_ptr3, entry->f_0);
        do
        {
          if (entry3->f_4 == '\0')
          {
            offset2 = value3 - entry3->f_30;
            if (((((u32) ((offset2 + 12999) < offset2)) + ((value4 - entry3->f_34) - ((u32) (value3 < offset2)))) != 0) || (0x658e < (offset2 + 12999)))
            {
              offset2 = value3 - entry3->f_40;
              if ((entry3->f_40 == 0) && (entry3->f_44 == 0))
              {
                gen_callee_0033ca40(object, entry3, 0);
                entry3->f_40_u32 = value3;
                entry3->f_44 = value4;
                return;
              }
              word = (value4 - entry3->f_44) - ((u32) (value3 < offset2));
              offset = ((s32) word) >> 0x1f;
              offset2 = offset ^ offset2;
              state2 = offset2 - offset;
              offset2 = (u32) (offset2 < state2);
              offset = (offset ^ word) - offset;
              if (((s32) (offset - offset2)) < 1)
              {
                if (offset != offset2)
                {
                  return;
                }
                if (state2 < 0xbb9)
                {
                  return;
                }
                entry2 = GT_LOAD_P(GenObj_33_a_nt_00340948_ptr2, object->f_b0);
              }
              else
              {
                entry2 = GT_LOAD_P(GenObj_33_a_nt_00340948_ptr2, object->f_b0);
              }
              GT_LOAD_FN(GenVfn_00340948_3, GT_LOAD_P(GenVt_00340948_ptr2, entry2->f_0)->f_50)(entry2, ((void *) entry3) + 0x12);
              gen_callee_0033b478(frame.f_78);
              gen_callee2_00332018(frame.f_80, 0, 0x58);
              gen_callee_0033a7fc(frame.f_78, entry3);
              gen_callee2_0033df70(object, entry3->f_0);
              gen_callee3_0033ea90(object, 0x4e25, frame.f_80, 0x58, 0, 1, 0, 0);
              return;
            }
            entry = GT_LOAD_P(GenObj_33_a_nt_00340948_ptr, entry->f_8);
          }
          else
          {
            entry = GT_LOAD_P(GenObj_33_a_nt_00340948_ptr, entry->f_8);
          }
          if (entry == 0)
          {
            return;
          }
          entry3 = GT_LOAD_P(GenObj_33_a_nt_00340948_ptr3, entry->f_0);
        }
        while (1);
      }
    }
  }
  return;
}
