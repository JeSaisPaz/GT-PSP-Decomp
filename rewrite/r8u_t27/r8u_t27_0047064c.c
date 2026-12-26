/* GT PSP EBOOT 0x0047064c - leaf helper */
#include "r8u_t27.h"

void r8u_t27_0047064c(GT_PTR32(u8) *object, GT_PTR32(u8) *object2)
{
  GenFrame_0047064c frame;
  u8 *cursor;
  cursor = GT_LOAD_P(u8, *object2);
  if ((*((s32 *) (void *) (cursor + (-4)))) < 0)
  {
    cursor = gen_callee2_00470458(cursor + (-0xc), frame.f_20, 0);
    GT_STORE_P(*object, cursor);
    return;
  }
  if ((cursor + (-0xc)) != gen_arru8_00573498)
  {
    gen_callee_0035c804(cursor + (-4), 1);
  }
  GT_STORE_P(*object, cursor);
  return;
}
