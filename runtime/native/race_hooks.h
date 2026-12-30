/* Where the race asks the host what a mod changed (runtime/mod/api/race_hooks.hpp): gtts:physics, gtts:camera and
 * gtts:scene. The game's side is race_hooks.c. */
#ifndef GT_RACE_HOOKS_H
#define GT_RACE_HOOKS_H

#include "gt_guest_abi.h"

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

enum {
    GT_RACE_FRAME,        /* a = organizer: a frame of the race screen begins */
    GT_RACE_GRID,         /* a = the cars' world, b = place: the game puts a car on the grid, for a race or its replay */
    GT_RACE_STEP,         /* a = session, b = the frame's step, c = gt_race_clock_part: how often to run the race now */
    GT_RACE_STEP_DONE,    /* a = session, b = the frame's step */
    GT_RACE_WORLD,        /* a = the cars' world: they are about to move */
    GT_RACE_WORLD_DONE,   /* a = the cars' world */
    GT_RACE_FALL,         /* a = car: its springs are worked out, its fall is next */
    GT_RACE_CAMERA,       /* a = camera, b = its controller: it has been moved */
    GT_RACE_LIGHT,        /* a = the light, fog and clear colour of the course, about to be used for a picture */
    GT_RACE_SKY,          /* a = something the depth is cleared behind, the sky: the list word for its colour, or 0 */
    GT_CAR_LOADED,        /* a = a car's model, b = the name of its files, c = 0 for a race, else for a menu: just made. 1: a mod's */
    GT_CAR_GONE,          /* a = the model of a mod's car: the game is about to free it */
    GT_CAR_SHADOW,        /* a = the files of a car's model, b = as in the next, flat on the road, c = 1 the sun's, 2 below
                             the car: its shadow is next. The list word, or 0 */
    GT_CAR_BEGIN,         /* a = a car's model, b = view times body, 4x4, c = 1 seen by its driver: its body and wheels, or
                             its inside, are next. The list word, or 0 */
    GT_CAR_END,           /* they are done: the list word */
    GT_CAR_SOUND,         /* a = a car's CarSound, b = its gear: it has been worked out for this picture */
};
uint32_t GT_GUEST_ABI gt_native_race_hook(uint32_t point, uint32_t a, uint32_t b, uint32_t c);

#ifdef __cplusplus
}
#endif
#endif
