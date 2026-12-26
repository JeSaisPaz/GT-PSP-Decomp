/* GT PSP EBOOT 0x00257b2c - leaf helper */
#include "r4u_st.h"

u32 *r4u_st_00257b2c(u32 *object, u32 *object2)
{
  if (object != object2)
  {
    r4u_callee_00257ad8(object, *object2);
  }
  return object;
}
