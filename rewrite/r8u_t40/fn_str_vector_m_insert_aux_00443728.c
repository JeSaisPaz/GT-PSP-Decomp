/* GT PSP EBOOT 0x00443728 - std::vector<three u16>::_M_insert_aux */
#include "r8u_t40.h"
#pragma GCC diagnostic ignored "-Wcast-align"

typedef struct { u16 part[3]; } Item_00443728;

void fn_str_vector_m_insert_aux_00443728(GenObj_rest19_arg0_e06b27 *object, GenObj_rest19_arg1_9bd7fa *object2, GenObj_rest19_arg2_6e3d3b *object3)
{
  GenFrame_00443728 frame;
  Item_00443728 *slot = (void *) object2;
  Item_00443728 *last = (void *) GT_LOAD_P(void, object->f_4_ptr2);
  Item_00443728 value;
  Item_00443728 *made;
  void *data;
  void *end;
  u32 count;
  u32 size;
  s32 left;
  if (R8U_A(last) != R8U_A(GT_LOAD_P(void, object->f_8)))
  {
    if (last != 0)
    {
      *last = last[-1];
      last = (void *) GT_LOAD_P(void, object->f_4_ptr2);
    }
    GT_STORE_P(object->f_4_ptr2 , (void *) (last + 1));
    value = *((Item_00443728 *) object3);
    last = last - 1;
    for (left = (s32) (R8U_A(last) - R8U_A(slot)) / 6; left > 0; left = left - 1)
    {
      *last = last[-1];
      last = last - 1;
    }
    *slot = value;
    return;
  }
  count = (u32) ((s32) (R8U_A(last) - (u32) object->f_0) / 6);
  if (count == 0x2aaaaaaa)
  {
    count = gen_callee_04a866_00356ddc(gen_str_004b0ad4);
  }
  size = count == 0 ? 1 : count * 2;
  data = 0;
  if (size < count)
  {
    size = 0xfffffffcu;
    data = gen_callee_453697_00331da0(size);
  }
  else
  {
    size = size * 6;
    if (size != 0)
    {
      data = gen_callee_453697_00331da0(size);
    }
  }
  made = gen_callee_fcb112_004430b4(object->f_0, object2, data, frame.f_2e);
  if (made != 0)
  {
    *made = *((Item_00443728 *) object3);
  }
  end = gen_callee_03f87f_fix054209_004430b4(object2, GT_LOAD_P(void, object->f_4_ptr2), R8U_A(made) + 6, &frame.f_2f);
  gen_callee_d9908b_fixfd49d4_004430a4((u32) object->f_0, GT_LOAD_P(void, object->f_4_ptr2), &frame.f_30);
  if (object->f_0 != 0)
  {
    gen_callee_8940b3_00331254((u32) object->f_0);
  }
  GT_STORE_P(object->f_8_ptr1 , R8U_P(R8U_A(data) + size));
  GT_STORE_P(object->f_4_ptr2 , end);
  GT_STORE_P(object->f_0_ptr2 , data);
}
