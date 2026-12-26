/* GT PSP EBOOT 0x004004bc - r8_empty_container_004004bc */
#include "r8_empty_container.h"

R8EcContainer *r8_empty_container_004004bc(void)
{
    if (r8_ec_flag_00572df8 == 0u && r8_ec_acquire_0036041c(&r8_ec_flag_00572df8) != 0) {
        GT_STORE_P(r8_ec_obj_00572e04.next , (u8 *)&r8_ec_obj_00572e04 + 4u);
        r8_ec_obj_00572e04.extra = 0u;
        r8_ec_obj_00572e04.header = 0u;
        r8_ec_obj_00572e04.count = 0u;
        GT_STORE_P(r8_ec_obj_00572e04.link , (u8 *)&r8_ec_obj_00572e04 + 4u);
        r8_ec_release_00360494(&r8_ec_flag_00572df8);
        (void)r8_ec_atexit_00373b1c(r8_ec_dtor_001d3d04);
    }
    return &r8_ec_obj_00572e04;
}
