/* GT PSP EBOOT 0x00019450 - MCarCollection.getRidingCar. */
#include "gtgarage.h"

void mcar_collection_get_riding_car(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv)
{
    GtCarCollectionData *c;
    GtCarParameterHandle temp;
    GtHValue result;

    (void)argc;
    (void)argv;
    GT_CAR_COLLECTION_CORE(c, ctx);
    car_parameter_handle_new(&temp, 0);
    if (c->riding_code_low != 0xffffffffu || c->riding_code_high != 0xffffffffu) {
        car_parameter_sync_blocks(&temp, 0xffffffffu, c->riding_code_low, c->riding_code_high);
        car_parameter_set_colour(&temp, c->riding_colour);
    }
    car_parameter_wrap_handle(&result, &temp, 0);
    gt_hvalue_assign(out, GT_LOAD_P(GtHObject, result.object));
    gt_hvalue_release(&result);
    car_parameter_handle_free(&temp);
}
