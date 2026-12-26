/* GT PSP EBOOT 0x0028a85c - leaf helper */
#include "r5_up38.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"

void r5_up38_0028a85c(GenObj_up38_arg0_9df8a2 *source_object)
{
  GenFrame_0028a85c frame;
  GenObj_up38_0028a85c_ptr *node;
  GenObj_up38_0028a85c_tmp *next_node;
  u32 outcome;
  u32 *data_ptr;
  void *frame_ptr;
  u32 *object_ptr;
  data_ptr = &source_object->f_20;
  object_ptr = ((void *) source_object) + 0x24;
  frame_ptr = (void *) (&source_object->f_6c_ptr1);
  callee_00272acc(source_object);
  GT_STORE_P(source_object->f_0 , gen_tbl_004c9480);
  source_object->f_1c = 0;
  source_object->f_18 = 0;
  source_object->f_14 = 0;
  callee_8f236a_002aa204(data_ptr, gen_arrs32_004f2ed8);
  callee_8f236a_002aa204(object_ptr, gen_arrs32_004f2ed8);
  GT_STORE_P(source_object->f_2c , (void *) (&source_object->f_28));
  GT_STORE_P(source_object->f_28_ptr1 , (void *) (&source_object->f_28));
  callee_8f236a_002aa204(((void *) source_object) + 0x30, gen_arrs32_004f2ed8);
  GT_STORE_P(source_object->f_38_ptr1 , (void *) (((u8 *) source_object) + 52));
  GT_STORE_P(source_object->f_34_ptr1 , (void *) (((u8 *) source_object) + 52));
  GT_STORE_P(source_object->f_40_ptr1 , (void *) (((u8 *) source_object) + 60));
  GT_STORE_P(source_object->f_3c_ptr1 , (void *) (((u8 *) source_object) + 60));
  source_object->f_4c = 0;
  source_object->f_48 = 0;
  source_object->f_44 = 0;
  source_object->f_50 = 0;
  GT_STORE_P(source_object->f_54_ptr1 , (void *) (((u8 *) source_object) + 84));
  GT_STORE_P(source_object->f_58_ptr1 , (void *) (((u8 *) source_object) + 84));
  GT_STORE_P(source_object->f_5c_ptr1 , (void *) (((u8 *) source_object) + 92));
  GT_STORE_P(source_object->f_60_ptr1 , (void *) (((u8 *) source_object) + 92));
  GT_STORE_P(source_object->f_64_ptr1 , (void *) (((u8 *) source_object) + 100));
  GT_STORE_P(source_object->f_68_ptr1 , (void *) (((u8 *) source_object) + 100));
  GT_STORE_P(source_object->f_6c , frame_ptr);
  GT_STORE_P(source_object->f_70 , frame_ptr);
  source_object->f_78 = 1;
  GT_STORE_P(source_object->f_74 , gen_arru8_00570fdc);
  callee_8f236a_002aa204(frame.f_3c, gen_arrs32_004f2ed8);
  outcome = source_object->f_78;
  node = callee_583cf8_00257c20(0x48, 4);
  callee_002aabf0(node, frame.f_3c, gen_arru8_004f2f04, 5, (void *) (((u8 *) source_object) + 116), outcome);
  GT_STORE_P(node->f_0 , gen_tbl_004d1618);
  GT_STORE_P(node->f_34_ptr1 , (void *) (((u8 *) node) + 40));
  node->f_38 = 0;
  node->f_28 = 0;
  node->f_2c = 0;
  GT_STORE_P(node->f_30_ptr1 , ((void *) node) + 0x28);
  node->f_44 = 0;
  node->f_3c = 0;
  node->f_40 = 0;
  GT_STORE_P(frame.f_40 , node);
  callee_ffe9c2_002aa204(frame.f_38, &frame.f_40);
  if (data_ptr != frame.f_38)
  {
    callee_421647_00257ad8(data_ptr, frame.f_38[0]);
  }
  if (object_ptr != data_ptr)
  {
    callee_a4acde_00257ad8(object_ptr, source_object->f_20);
  }
  callee_3403e7_002579ec(frame.f_38);
  callee_3403e7_002579ec(frame.f_3c);
  next_node = callee_583cf8_00257c20(0xc, 4);
  if ((next_node != (void *)(__INTPTR_TYPE__)(-8)))
  {
    next_node->f_8 = 0;
  }
  callee_d07590_00358078(next_node, frame_ptr);
  return;
}
