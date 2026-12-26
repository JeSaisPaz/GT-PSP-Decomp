/* GT PSP EBOOT 0x003ed9d4 - r8_empty_container_003ed9d4 */
#include "r8_empty_container.h"

R8EcContainer *r8_empty_container_003ed9d4(void)
{
    if (r8_ec_flag_00572ba8 == 0u && r8_ec_acquire_0036041c(&r8_ec_flag_00572ba8) != 0) {
        GT_STORE_P(r8_ec_obj_00572bb4.next , (u8 *)&r8_ec_obj_00572bb4 + 4u);
        r8_ec_obj_00572bb4.extra = 0u;
        r8_ec_obj_00572bb4.header = 0u;
        r8_ec_obj_00572bb4.count = 0u;
        GT_STORE_P(r8_ec_obj_00572bb4.link , (u8 *)&r8_ec_obj_00572bb4 + 4u);
        r8_ec_release_00360494(&r8_ec_flag_00572ba8);
        (void)r8_ec_atexit_00373b1c(r8_ec_dtor_001938b8);
    }
    return &r8_ec_obj_00572bb4;
}
