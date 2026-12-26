/* GT PSP EBOOT 0x002b6264 - merge roster into sorted list then sweep. */
#include "r5u_b6.h"

void r5u_b6_002b6264(void)
{
 R5uB6NodeA_00573180 *node;
 R5uB6EntryB_004fba24 *entry;
 for (node = GT_LOAD_P(R5uB6NodeA_00573180, r5u_ptr_00573180); node != 0; node = GT_LOAD_P(R5uB6NodeA_00573180, node->f_0))
 {
  R5uB6ObjA_00573180 *object;
  object = GT_LOAD_P(R5uB6ObjA_00573180, node->f_4);
  entry = GT_LOAD_P(R5uB6EntryB_004fba24, r5u_ptr_004fba24);
  while (entry != 0)
  {
   if (object->f_18 < GT_LOAD_P(R5uB6InnerB_004fba24, entry->f_0)->f_18)
   {
    break;
   }
   entry = GT_LOAD_P(R5uB6EntryB_004fba24, entry->f_8);
  }
  r5u_callee_0031bc10(r5u_data_004fba20, entry, &object->f_c);
 }
 for (entry = GT_LOAD_P(R5uB6EntryB_004fba24, r5u_ptr_004fba24); entry != 0; entry = GT_LOAD_P(R5uB6EntryB_004fba24, entry->f_8))
 {
  R5uB6InnerB_004fba24 *inner;
  inner = GT_LOAD_P(R5uB6InnerB_004fba24, entry->f_0);
  GT_LOAD_FN(GtFn_R5uB6VtB_004fba24_f_8, GT_LOAD_P(R5uB6VtB_004fba24, inner->f_0)->f_8)(inner);
 }
}
