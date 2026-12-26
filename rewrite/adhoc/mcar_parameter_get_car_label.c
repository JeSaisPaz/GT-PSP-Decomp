/* GT PSP EBOOT 0x000517b4 - MCarParameter.getCarLabel native. */
/* Adapted in part from amt911/gran-turismo-decomp, MIT by permission (see THIRD_PARTY.md) */
#include "adhoc.h"

void adhoc_mcar_parameter_get_car_label(GT_PTR32(GtAdhocObject) *result, GT_PTR32(GtAdhocObject) *self)
{
    char buffer[0x100];
    GtAdhocObject *holder GT_SLOT_INIT;
    GtAdhocObject *core;
    u64 code;

    holder = 0;
    adhoc_as_class_000507c4(&holder, self);
    if (holder == 0)
        gt_assert_fail(s_MCarParameter_0049a188);
    core = gt_car_parameter_core_00050678(holder);
    gt_holder_release(&holder);
    buffer[0] = 'n'; buffer[1] = 'o'; buffer[2] = ' '; buffer[3] = 's';
    buffer[4] = 'u'; buffer[5] = 'c'; buffer[6] = 'h'; buffer[7] = ' ';
    buffer[8] = 'c'; buffer[9] = 'a'; buffer[10] = 'r'; buffer[11] = '\0';
    gt_memzero(buffer + 12, 0, 0xf4);
    code = gt_car_parameter_car_code_000a1ee0(core);
    (void)gt_label_of_code_0012bfe0((u32) code, (u32) (code >> 32), buffer, 0x100);
    gt_adhoc_return_text(result, buffer);
}
