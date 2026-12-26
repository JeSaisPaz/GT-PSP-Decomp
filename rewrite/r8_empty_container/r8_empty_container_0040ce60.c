/* GT PSP EBOOT 0x0040ce60 - r8_empty_container_0040ce60 */
#include "r8_empty_container.h"

R8EcContainer *r8_empty_container_0040ce60(void)
{
    if (r8_ec_flag_00573028 == 0u && r8_ec_acquire_0036041c(&r8_ec_flag_00573028) != 0) {
        GT_STORE_P(r8_ec_obj_00573050.next , (u8 *)&r8_ec_obj_00573050 + 4u);
        r8_ec_obj_00573050.extra = 0u;
        r8_ec_obj_00573050.header = 0u;
        r8_ec_obj_00573050.count = 0u;
        GT_STORE_P(r8_ec_obj_00573050.link , (u8 *)&r8_ec_obj_00573050 + 4u);
        r8_ec_release_00360494(&r8_ec_flag_00573028);
        (void)r8_ec_atexit_00373b1c(r8_ec_dtor_00201be4);
    }
    return &r8_ec_obj_00573050;
}
