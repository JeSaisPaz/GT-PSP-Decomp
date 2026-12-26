/* GT PSP EBOOT 0x00414ecc - r8_empty_container_00414ecc */
#include "r8_empty_container.h"

R8EcContainer *r8_empty_container_00414ecc(void)
{
    if (r8_ec_flag_005730e0 == 0u && r8_ec_acquire_0036041c(&r8_ec_flag_005730e0) != 0) {
        GT_STORE_P(r8_ec_obj_005730ec.next , (u8 *)&r8_ec_obj_005730ec + 4u);
        r8_ec_obj_005730ec.extra = 0u;
        r8_ec_obj_005730ec.header = 0u;
        r8_ec_obj_005730ec.count = 0u;
        GT_STORE_P(r8_ec_obj_005730ec.link , (u8 *)&r8_ec_obj_005730ec + 4u);
        r8_ec_release_00360494(&r8_ec_flag_005730e0);
        (void)r8_ec_atexit_00373b1c(r8_ec_dtor_00215ed4);
    }
    return &r8_ec_obj_005730ec;
}
