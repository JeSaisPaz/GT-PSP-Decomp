/* GT PSP EBOOT 0x003fb624 - r8_empty_container_003fb624 */
#include "r8_empty_container.h"

R8EcContainer *r8_empty_container_003fb624(void)
{
    if (r8_ec_flag_00572d30 == 0u && r8_ec_acquire_0036041c(&r8_ec_flag_00572d30) != 0) {
        GT_STORE_P(r8_ec_obj_00572d3c.next , (u8 *)&r8_ec_obj_00572d3c + 4u);
        r8_ec_obj_00572d3c.extra = 0u;
        r8_ec_obj_00572d3c.header = 0u;
        r8_ec_obj_00572d3c.count = 0u;
        GT_STORE_P(r8_ec_obj_00572d3c.link , (u8 *)&r8_ec_obj_00572d3c + 4u);
        r8_ec_release_00360494(&r8_ec_flag_00572d30);
        (void)r8_ec_atexit_00373b1c(r8_ec_dtor_001b8c48);
    }
    return &r8_ec_obj_00572d3c;
}
