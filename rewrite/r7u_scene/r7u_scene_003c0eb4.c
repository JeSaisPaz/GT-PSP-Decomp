/* GT PSP EBOOT 0x003c0eb4 - leaf helper */
#include "r7u_scene.h"

GT_PTR32(void) *r7u_scene_003c0eb4(void)
{
  s32 tmp;
  if ((r7u_data_005721c8 == '\0') && ((tmp = r7u_callee_0036041c(&r7u_data_005721c8), tmp != 0)))
  {
    GT_STORE_P(r7u_ptr_005726ac , &r7u_data_0048647c);
    r7u_data_005726a8 = 0;
    r7u_data_005726b0 = 0;
    r7u_data_005726b8 = 0;
    r7u_data_005726c8 = 0;
    r7u_data_005726b4 = 0;
    r7u_data_005726c4 = 0;
    r7u_data_005726c0 = 0;
    r7u_data_005726d0 = 0;
    GT_STORE_P(r7u_ptr_005726a4 , &r7u_ptr_004c0ea8);
    r7u_data_005726d4 = 0;
    r7u_callee_00360494(&r7u_data_005721c8);
  }
  return &r7u_ptr_005726a4;
}
