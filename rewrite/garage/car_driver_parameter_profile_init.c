/* GT PSP EBOOT 0x00092d94 - initialise CarDriverParameter profile record */
#include "gtparams.h"

u32 car_driver_parameter_profile_init(CarDriverParameterProfile *profile)
{
    u32 i;

    for (i = 0; i < 0x18u; ++i)
        profile->text_08[i] = 0;
    profile->text_08[4] = 0x64;
    profile->text_08[5] = 0x30;
    profile->text_08[6] = 0x30;
    profile->text_08[7] = 0x31;
    profile->text_08[8] = 0x6d;
    profile->text_08[9] = 0x30;
    profile->text_08[10] = 0x30;
    profile->text_08[11] = 0x31;
    profile->text_08[12] = 0x62;
    profile->text_08[13] = 0x30;
    profile->text_08[14] = 0x30;
    profile->text_08[15] = 0x31;
    profile->text_08[16] = 0x62;
    profile->text_08[17] = 0x30;
    profile->text_08[18] = 0x30;
    profile->text_08[19] = 0x32;
    profile->f_00 = 0;
    profile->f_04 = 0;
    return FUN_00092d7c(&profile->tail);
}
