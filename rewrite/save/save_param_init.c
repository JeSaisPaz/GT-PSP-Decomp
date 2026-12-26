/* GT PSP EBOOT 0x00218DBC - initialise SceUtilitySavedataParam dialog common. */
#include "save.h"

void save_param_init(SceUtilitySavedataParam *param)
{
    /* Match the original 0x10 frame: callees can observe caller stack addresses. */
    volatile u32 pad[2] __attribute__((unused));
    u32 lang;
    u32 value;

    pad[0] = (param != 0);
    pad[1] = 0;
    FUN_00332018(param, 0, 0x600);
    lang = gt_save_language_code_00565524;
    /* Original maps 1,2 -> 1, 3..12 -> lang-1, others -> 0; no own rodata table. */
    if (lang >= 1 && lang <= 12)
        value = (lang <= 2) ? 1u : lang - 1u;
    else
        value = 0;
    param->base.language = (s32)value;
    sceUtilityGetSystemParamInt(9, &param->base.button_swap);
    param->base.size = 0x600;
    param->base.graphics_thread = FUN_0032a314(5, 0xFFFFFFFFu);
    param->base.access_thread = FUN_0032a314(3, 2);
    param->base.font_thread = FUN_0032a314(3, 0);
    param->base.sound_thread = FUN_0032a314(6, 0xFFFFFFFFu);
}
