/* GT PSP EBOOT 0x001b755c - leaf helper */
#include "p2r8_b06_00.h"
void p2r8_p2r8_b06_00_001b755c(Arg0Object_3a2282 *value, Arg1Object_1fddca *object2)
{
  Frame_001b755c frame;
  LocalView_p2r8_b06_00_001b755c_tmp *object_ptr;
  LocalView_p2r8_b06_00_001b755c_tmp2 *item_ptr;
  FnPtr_001b755c_ptr word;
  LocalView_p2r8_b06_00_001b755c_tmp3 *node_ptr;
  LocalView_p2r8_b06_00_001b755c_tmp4 *record_ptr;
  Vtable_001b755c_tmp3 *owner_ptr;
  FUN_001b6708(value, object2);
  record_ptr = GT_LOAD_P(LocalView_p2r8_b06_00_001b755c_tmp4, object2->ptr_44);
  for (node_ptr = GT_LOAD_P(LocalView_p2r8_b06_00_001b755c_tmp3, value->ptr_44); node_ptr != 0; node_ptr = GT_LOAD_P(LocalView_p2r8_b06_00_001b755c_tmp3, node_ptr->ptr_18))
  {
    item_ptr = GT_LOAD_P(LocalView_p2r8_b06_00_001b755c_tmp2, record_ptr->ptr_c);
    for (object_ptr = GT_LOAD_P(LocalView_p2r8_b06_00_001b755c_tmp, node_ptr->ptr_c); object_ptr != 0; object_ptr = GT_LOAD_P(LocalView_p2r8_b06_00_001b755c_tmp, object_ptr->ptr_54))
    {
      p2r8_p2r8_b06_00_001b755c((void *) object_ptr, (void *) item_ptr);
      item_ptr = GT_LOAD_P(LocalView_p2r8_b06_00_001b755c_tmp2, item_ptr->ptr_54);
    }

    record_ptr = GT_LOAD_P(LocalView_p2r8_b06_00_001b755c_tmp4, record_ptr->ptr_18);
  }

  FUN_00272aa0(&frame.slot_38);
  FUN_00259438(&frame.slot_34);
  GT_LOAD_FN(Vcall_001b755c_2, GT_LOAD_P(Vtable_001b755c_object2, object2->ptr_0)->ptr_10c)(object2, &frame.slot_34, gen_arru8_004f2f30);
  if (GT_LOAD_P(LocalView_p2r8_b06_00_001b755c_obj1, frame.slot_34) != 0)
  {
    word = GT_LOAD_FN(FnPtr_001b755c_ptr, GT_LOAD_P(Vtable_001b755c_obj1, GT_LOAD_P(LocalView_p2r8_b06_00_001b755c_obj1, frame.slot_34)->ptr_0)->ptr_1c);
    GT_STORE_P(frame.slot_40 , value);
    thunk_FUN_00257ab8(frame.slot_3c, &frame.slot_40);
    (*word)(GT_LOAD_P(LocalView_p2r8_b06_00_001b755c_obj1, frame.slot_34), &frame.slot_38, frame.slot_3c);
    FUN_002579ec(frame.slot_3c);
  }
  if (GT_LOAD_P(LocalView_p2r8_b06_00_001b755c_obj2, frame.slot_38) != 0)
  {
    FUN_00272aa0(frame.slot_30);
    if (GT_LOAD_P(LocalView_p2r8_b06_00_001b755c_obj2, frame.slot_38) == 0)
    {
      FUN_00257b7c(gen_str_004a1ca8);
      node_ptr = 0;
    }
    else
    {
      owner_ptr = GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r8_b06_00_001b755c_obj2, frame.slot_38)->voidptr_0);
    }
    GT_LOAD_FN(Vcall_001b755c_1, owner_ptr->ptr_cc)(GT_LOAD_P(LocalView_p2r8_b06_00_001b755c_obj2, frame.slot_38), frame.slot_30, 0, 0);
    FUN_002579ec(frame.slot_30);
  }
  FUN_002579ec(&frame.slot_34);
  FUN_002579ec(&frame.slot_38);
  return;
}
