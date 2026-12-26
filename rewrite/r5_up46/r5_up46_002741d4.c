/* GT PSP EBOOT 0x002741d4 - leaf helper */
#include "r5_up46.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"

GenObj_up46_arg0_e38594 *r5_up46_002741d4(GenObj_up46_arg0_e38594 *source, GenObj_up46_arg0_e38594 *input)
{
  GenObj_up46_002741d4_tmp *node;
  GenObj_up46_002741d4_tmp2 *next_node;
  GenObj_up46_002741d4_tmp3 *list_node;
  if (source != input)
  {
    callee_002578b0(source);
    next_node = (void *) GT_LOAD_P(void, source->f_10_ptr3);
    GT_STORE_P(source->f_c_ptr1 , (void *) GT_LOAD_P(void, input->f_c));
    if (next_node != 0)
    {
      callee_00421bfc(next_node, next_node->f_8_u32);
      callee_00257c54(next_node, 0x240, 4);
    }
    if (input->f_10_s32 == 0)
    {
      source->f_10_u32 = 0;
    }
    else
    {
      next_node = callee_00257c20(0x240, 4);
      list_node = (void *) GT_LOAD_P(void, input->f_10_ptr3);
      next_node->f_8_u32 = 0;
      node = GT_LOAD_P(GenObj_up46_002741d4_tmp, list_node->f_8);
      next_node->f_14 = 0;
      next_node->f_4 = 0;
      GT_STORE_P(next_node->f_c_ptr3 , (void *) (&next_node->f_4));
      GT_STORE_P(next_node->f_10_ptr3 , (void *) (&next_node->f_4));
      if (node != 0)
      {
        node = callee_0042205c(next_node, (void *) node, gt_u32_from_ptr(&next_node->f_4));
        GT_STORE_P(next_node->f_8_ptr3 , (void *) node);
        while (node->f_8 != 0)
        {
          node = (void *) GT_LOAD_P(void, node->f_8_ptr);
        }

        GT_STORE_P(next_node->f_c_ptr1 , node);
        node = (void *) GT_LOAD_P(void, next_node->f_8_ptr2);
        while (node->f_c != 0)
        {
          node = (void *) GT_LOAD_P(void, node->f_c_ptr);
        }

        GT_STORE_P(next_node->f_10_ptr1 , node);
        next_node->f_14 = list_node->f_14;
      }
      GT_STORE_P(source->f_10_ptr4 , (void *) next_node);
    }
  }
  return source;
}
