/* GT PSP EBOOT 0x000a2068 - initialise the selected block record */
#include "r2_car_parameter.h"

void car_parameter_setup_selected_record(GtCarParameterHandle *h, void *spec)
{
    GtCarParameterData *d = GT_LOAD_P(CarParameterData, h->data);

    r2_record_init_0012a51c(&d->blocks[d->selected_block], spec);
}
