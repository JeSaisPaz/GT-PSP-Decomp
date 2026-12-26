/* GT PSP EBOOT 0x004486a4 - release a render/resource owner's pointers. */
#include "r8u_t39.h"

void r8u_t39_004486a4(u32 value, struct R8uT39Target *target, u32 value3, float fvalue4)
{
  (void)value;
  if (target == 0)
    return;
  if (GT_LOAD_P(struct R8uT39Owner, target->f_b8) != 0)
  {
    GT_LOAD_FN(GtFn_R8uT39Vt_f_4, GT_LOAD_P(struct R8uT39Vt, GT_LOAD_P(struct R8uT39Owner, target->f_b8)->f_0)->f_4)((struct R8uT39Vt *)GT_LOAD_P(struct R8uT39Owner, target->f_b8), target, gt_ptr_from_u32(value3), fvalue4);
    GT_STORE_P(target->f_b8 , 0);
  }
  if (GT_LOAD_P(struct R8uT39Owner, target->f_bc) != 0)
  {
    GT_LOAD_FN(GtFn_R8uT39Vt_f_4, GT_LOAD_P(struct R8uT39Vt, GT_LOAD_P(struct R8uT39Owner, target->f_bc)->f_0)->f_4)((struct R8uT39Vt *)GT_LOAD_P(struct R8uT39Owner, target->f_bc), 0, 0, 0.0f);
    GT_STORE_P(target->f_bc , 0);
  }
  if (GT_LOAD_P(struct R8uT39Owner, target->f_c0) != 0)
  {
    GT_LOAD_FN(GtFn_R8uT39Vt_f_4, GT_LOAD_P(struct R8uT39Vt, GT_LOAD_P(struct R8uT39Owner, target->f_c0)->f_0)->f_4)((struct R8uT39Vt *)GT_LOAD_P(struct R8uT39Owner, target->f_c0), 0, 0, 0.0f);
    GT_STORE_P(target->f_c0 , 0);
  }
  if (GT_LOAD_P(struct R8uT39Owner, target->f_b4) != 0)
  {
    GT_LOAD_FN(GtFn_R8uT39Vt_f_4, GT_LOAD_P(struct R8uT39Vt, GT_LOAD_P(struct R8uT39Owner, target->f_b4)->f_0)->f_4)((struct R8uT39Vt *)GT_LOAD_P(struct R8uT39Owner, target->f_b4), 0, 0, 0.0f);
    GT_STORE_P(target->f_b4 , 0);
  }
  if (GT_LOAD_P(void, target->f_104) != 0)
  {
    r8u_t39_h_00360654(GT_LOAD_P(void, target->f_104));
    GT_STORE_P(target->f_104 , 0);
  }
  if (GT_LOAD_P(void, target->f_108) != 0)
  {
    r8u_t39_h_00360654(GT_LOAD_P(void, target->f_108));
    GT_STORE_P(target->f_108 , 0);
  }
  if (GT_LOAD_P(void, target->f_10c) != 0)
  {
    r8u_t39_h_00360654(GT_LOAD_P(void, target->f_10c));
    GT_STORE_P(target->f_10c , 0);
  }
  r8u_t39_h_00340818((u8 *)target + 0x9770);
  r8u_t39_h_0032bf20((u8 *)target + 0x120);
  r8u_t39_h_003048ac((u8 *)target + 0x100);
  r8u_t39_h_00360654(target);
}
