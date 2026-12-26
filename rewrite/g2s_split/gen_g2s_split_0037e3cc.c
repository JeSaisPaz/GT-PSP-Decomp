/* GT PSP EBOOT 0x0037e3cc - leaf helper */
#include "g2s_split.h"
void gen_g2s_split_0037e3cc(void)
{
  void *aux_ptr;
  GT_PTR32(u8) *temp_ptr;
  temp_ptr = (void *) gen_tbl_00478264;
  aux_ptr = GT_LOAD_P(void, gen_ptr_00478264);
  while (aux_ptr != ((void *) ((GenCode ) ((__INTPTR_TYPE__) 0xffffffff))))
  {
    temp_ptr = (GT_PTR32(u8) *) (((u8 *) temp_ptr) + (-4));
    ((FnPtr_0037e3cc_ptr_0) aux_ptr)();
    aux_ptr = GT_LOAD_P(u8, *temp_ptr);
  }

  return;
}
