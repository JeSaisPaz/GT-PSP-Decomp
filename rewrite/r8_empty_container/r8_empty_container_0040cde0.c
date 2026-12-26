/* GT PSP EBOOT 0x0040cde0 - r8_empty_container_0040cde0 */
#include "r8_empty_container.h"

R8EcContainer *r8_empty_container_0040cde0(void)
{
    if (r8_ec_flag_00573020 == 0u && r8_ec_acquire_0036041c(&r8_ec_flag_00573020) != 0) {
        GT_STORE_P(r8_ec_obj_00573038.next , (u8 *)&r8_ec_obj_00573038 + 4u);
        r8_ec_obj_00573038.extra = 0u;
        r8_ec_obj_00573038.header = 0u;
        r8_ec_obj_00573038.count = 0u;
        GT_STORE_P(r8_ec_obj_00573038.link , (u8 *)&r8_ec_obj_00573038 + 4u);
        r8_ec_release_00360494(&r8_ec_flag_00573020);
        (void)r8_ec_atexit_00373b1c(r8_ec_dtor_00201bd4);
    }
    return &r8_ec_obj_00573038;
}
