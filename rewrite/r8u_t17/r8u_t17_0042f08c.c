/* GT PSP EBOOT 0x0042f08c - leaf helper */
#include "r8u_t17.h"

u32 r8u_t17_0042f08c(u32 value, GenObj_t17_arg1_2111a3 *value2, GT_PTR32(s32) *object3)
{
  GenFrame_0042f08c frame;
  GenObj_t17_0042f08c_ptr *entry;
  GenObj_t17_0042f08c_ptr2 *entry2;
  void *handle;
  GenFp_0042f08c_ptr3 word;
  u32 offset;
  (void) value;
  GT_STORE_P(frame.f_40 , object3);
  gen_callee_0042d9d8(value2, &frame.f_50);
  gen_callee_0027d3f4(&frame.f_4c);
  if (frame.f_50 != 0)
  {
    offset = 0;
    handle = GT_LOAD_P(void, value2->f_4);
    while (1)
    {
      offset = offset + 1;
      GT_STORE_P(frame.f_48 , (void *) gen_arru8_00570fdc);
      if (handle == 0)
      {
        gen_callee_00257b7c(gen_str_004af0b0);
      }
      gen_callee_0029df40(handle, &frame.f_48);
      gen_callee_00272aa0(frame.f_44);
      gen_callee2_0042ead4(value2, frame.f_44);
      entry = GT_LOAD_P(GenObj_t17_0042f08c_ptr, frame.f_4c);
      if (GT_LOAD_P(GenObj_t17_0042f08c_ptr, frame.f_4c) == 0)
      {
        gen_callee_00257b7c(gen_arru8_004af148);
      }
      word = GT_LOAD_FN(GenFp_0042f08c_ptr3, GT_LOAD_P(GenVt_0042f08c_ptr, entry->f_0)->f_a0);
      gen_callee_00265654(frame.f_5c, &frame.f_48);
      entry2 = gen_callee_00257c20(0x18, 4);
      gen_callee_00272acc(entry2);
      GT_STORE_P(entry2->f_0 , gen_tbl_004b2b88);
      gen_callee_0026572c(((void *) entry2) + 0x14, frame.f_5c);
      GT_STORE_P(frame.f_58 , entry2);
      gen_callee_00257ab8(frame.f_54, &frame.f_58);
      gen_callee_00265d68(frame.f_5c);
      (*word)(entry, frame.f_54, frame.f_44);
      gen_callee_002579ec(frame.f_54);
      gen_callee_002579ec(frame.f_44);
      entry2 = ((GenObj_t17_0042f08c_ptr2 *) ((void *) GT_LOAD_P(GenObj_t17_0042f08c_ptr2, frame.f_48) + (-0xc)));
      if ((((void *) entry2) != gen_arru32_00570fd0) && ((handle = gen_callee_0035c804(((GenObj_t17_0042f08c_ptr2 *) ((void *) GT_LOAD_P(GenObj_t17_0042f08c_ptr2, frame.f_48) + (-4))), 0xffffffff), handle < ((void *) 1))))
      {
        gen_callee_0038142c(entry2, frame.f_60);
      }
      if (frame.f_50 <= offset)
        break;
      handle = GT_LOAD_P(void, value2->f_4);
    }

  }
  if (GT_LOAD_P(void, frame.f_40) != (&frame.f_4c))
  {
    gen_callee3_00257ad8(GT_LOAD_P(void, frame.f_40), GT_LOAD_P(GenObj_t17_0042f08c_ptr, frame.f_4c));
  }
  return gen_callee_002579ec(&frame.f_4c);
}
