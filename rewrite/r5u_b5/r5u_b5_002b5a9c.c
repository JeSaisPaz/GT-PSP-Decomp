/* GT PSP EBOOT 0x002b5a9c - locked 0x004fb98c callback list sweep. */
#include "r5u_b5.h"

void r5u_b5_002b5a9c(void)
{
 R5uB5CbNode_004fb98c *node;
 r5u_callee_003304e0(r5u_data_004fb994);
 node = GT_LOAD_P(R5uB5CbNode_004fb98c, r5u_ptr_004fb98c);
 while (node != 0)
 {
  R5uB5CbEntry_004fb98c *entry;
  R5uB5CbNode_004fb98c *next;
  entry = GT_LOAD_P(R5uB5CbEntry_004fb98c, node->f_0);
  next = GT_LOAD_P(R5uB5CbNode_004fb98c, node->f_8);
  if (GT_LOAD_FN(GtFn_R5uB5CbEntry_004fb98c_f_0, entry->f_0) != 0)
  {
   GT_LOAD_FN(GtFn_R5uB5CbEntry_004fb98c_f_0, entry->f_0)(entry->f_4);
  }
  node = next;
 }
 r5u_callee_0033057c(r5u_data_004fb994);
}
