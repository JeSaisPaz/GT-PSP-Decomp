/* GT PSP EBOOT 0x004109ac - r8_empty_container_004109ac */
#include "r8_empty_container.h"

R8EcContainer *r8_empty_container_004109ac(void)
{
    if (r8_ec_flag_005730b8 == 0u && r8_ec_acquire_0036041c(&r8_ec_flag_005730b8) != 0) {
        GT_STORE_P(r8_ec_obj_005730c4.next , (u8 *)&r8_ec_obj_005730c4 + 4u);
        r8_ec_obj_005730c4.extra = 0u;
        r8_ec_obj_005730c4.header = 0u;
        r8_ec_obj_005730c4.count = 0u;
        GT_STORE_P(r8_ec_obj_005730c4.link , (u8 *)&r8_ec_obj_005730c4 + 4u);
        r8_ec_release_00360494(&r8_ec_flag_005730b8);
        (void)r8_ec_atexit_00373b1c(r8_ec_dtor_0020c144);
    }
    return &r8_ec_obj_005730c4;
}
