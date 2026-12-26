/* GT PSP EBOOT 0x00289e58 - leaf helper */
#include "r5_up37.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"

void *r5_up37_00289e58(void *source, GenObj_up37_arg1_5ff412 *input)
{
  GenFrame_00289e58 frame;
  void *data_ptr;
  void *frame_ptr;
  GenObj_up37_00289e58_tmp3 *node;
  u8 *object_ptr;
  void *dest_ptr;
  void *source_ptr;
  void *buffer_ptr;
  dest_ptr = GT_LOAD_P(void, input->f_68);
  callee_cc9125_00358094(dest_ptr);
  callee_5f5d22_00257c54(dest_ptr, 0xc, 4);
  source_ptr = GT_LOAD_P(void, input->f_60);
  callee_cc9125_00358094(source_ptr);
  callee_5f5d22_00257c54(source_ptr, 0xc, 4);
  data_ptr = (void *) (((u8 *) GT_LOAD_P(void, input->f_48)) + (-4));
  GT_STORE_P(input->f_48_ptr1 , data_ptr);
  node = (void *) GT_LOAD_P(void, input->f_50_ptr);
  if (node == 0)
  {
    node = GT_LOAD_P(GenObj_up37_00289e58_tmp3, input->f_44);
  }
  else
  {
    callee_00427a70(node, node->f_8);
    callee_00360654(node);
    data_ptr = GT_LOAD_P(void, input->f_48);
    node = GT_LOAD_P(GenObj_up37_00289e58_tmp3, input->f_44);
  }
  if (node == data_ptr)
  {
    input->f_50 = 0;
  }
  else
  {
    input->f_50 = *((u32 *) ((void *) (((u8 *) data_ptr) + (-4))));
  }
  buffer_ptr = GT_LOAD_P(void, input->f_58);
  object_ptr = ((void *) input) + 0x30;
  callee_cc9125_00358094(buffer_ptr);
  callee_5f5d22_00257c54(buffer_ptr, 0xc, 4);
  callee_0028c480(source, object_ptr);
  data_ptr = GT_LOAD_P(GenObj_up37_00289e58_tmp3, input->f_2c);
  callee_cc9125_00358094(data_ptr);
  callee_5725f3_002579ec((void *) (((u8 *) data_ptr) + 8));
  callee_5f5d22_00257c54(data_ptr, 0xc, 4);
  if (((void *) GT_LOAD_P(void, input->f_28_ptr)) == (&input->f_28))
  {
    callee_0028c470(frame.f_30, gen_arrs32_004f2ed8);
    if (((void *) object_ptr) != frame.f_30)
    {
      callee_421647_00257ad8(object_ptr, frame.f_30[0]);
    }
    callee_3403e7_002579ec(frame.f_30);
  }
  else
    if (object_ptr != ((void *) (((u8 *) GT_LOAD_P(GenObj_up37_00289e58_tmp3, input->f_2c)) + 8)))
  {
    callee_a4acde_00257ad8(object_ptr, GT_LOAD_P(GenObj_up37_00289e58_tmp3, input->f_2c)->f_8);
  }
  return source;
}
