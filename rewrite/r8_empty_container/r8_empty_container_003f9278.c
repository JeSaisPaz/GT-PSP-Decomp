/* GT PSP EBOOT 0x003f9278 - r8_empty_container_003f9278 */
#include "r8_empty_container.h"

R8EcContainer *r8_empty_container_003f9278(void)
{
    if (r8_ec_flag_00572cb8 == 0u && r8_ec_acquire_0036041c(&r8_ec_flag_00572cb8) != 0) {
        GT_STORE_P(r8_ec_obj_00572cc4.next , (u8 *)&r8_ec_obj_00572cc4 + 4u);
        r8_ec_obj_00572cc4.extra = 0u;
        r8_ec_obj_00572cc4.header = 0u;
        r8_ec_obj_00572cc4.count = 0u;
        GT_STORE_P(r8_ec_obj_00572cc4.link , (u8 *)&r8_ec_obj_00572cc4 + 4u);
        r8_ec_release_00360494(&r8_ec_flag_00572cb8);
        (void)r8_ec_atexit_00373b1c(r8_ec_dtor_001afa08);
    }
    return &r8_ec_obj_00572cc4;
}
