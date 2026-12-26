/* GT PSP EBOOT 0x00288924 - leaf helper */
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

void *r5_up37_00288924(GenObj_up37_arg0_173972 *source, void *input)
{
  GenFrame_00288924 frame;
  u32 byte_position;
  GenObj_up37_00288924_tmp2 *node;
  void *scan_ptr;
  void *data_ptr;
  callee_002656e4(frame.f_3c);
  frame.f_38 = 0;
  frame.f_34 = 0;
  frame.f_30 = 0;
  node = callee_00257c20(0x18, 4);
  if ((((void *) node) + 8) != 0)
  {
    callee_0026572c(((void *) node) + 8, frame.f_3c);
    node->f_10 = 0;
    byte_position = (frame.f_34 - frame.f_38) & 0xfffffffc;
    node->f_c = 0;
    node->f_14 = 0;
    scan_ptr = callee_00257c20(byte_position, 4);
    GT_STORE_P(node->f_c_ptr2 , scan_ptr);
    GT_STORE_P(node->f_10_ptr2 , scan_ptr);
    GT_STORE_P(node->f_14_ptr2 , scan_ptr + byte_position);
    data_ptr = callee_00426a50(frame.f_38, frame.f_34, scan_ptr, frame.f_3f);
    GT_STORE_P(node->f_10_ptr2 , data_ptr);
  }
  callee_00358078(node, ((void *) source) + 0x34);
  callee_00426a40(frame.f_38, frame.f_34, &frame.f_40);
  if (frame.f_38 != 0)
  {
    callee_8d52c2_00257c54(gt_ptr_from_u32((u32) frame.f_38), ((frame.f_30 - frame.f_38) >> 2) << 2, 4);
  }
  callee_00265d68(frame.f_3c);
  return callee_0026623c((void *) (((u8 *) GT_LOAD_P(void, source->f_38)) + 8), input);
}
