# The numbers a car drives with

What `telemetry()`, `carSetup()` and `setPhysics()` of `gtts:physics` read and change, where the game keeps it, and how
that is known. How to use them stands in [Writing mods](modding.md#physics-gttsphysics); every field with its range in
[`api/gtts-docs.md`](../api/gtts-docs.md).

How a line is known: **code** - read in the game's own functions (named by their address in the EBOOT, UCES01245 2.00);
**measured** - also compared in a running race with what follows from it; **likely** - fits all that was seen, not proven.

Every car has two blocks of memory. Its **specification** (0x14a0 bytes) is worked out by `0x0013e6c4` from the tables
and the set-up when the car is put on the course, and stays as it is; it is what `carSetup` reads and `setPhysics`
changes. Its **state** (0x790 bytes, 0x118 for each wheel from 0x70 on) is what each step works out; it is what
`telemetry` reads.

## The step

A race takes 59.94 steps a second, one for each frame, all of the same length: 0.016683 s (`0x0015145c`; +0x4f4 of the
state is that length, +0x4f8 one over it). Each car has a factor on its own length (+0x4f0), the game's help for slow
opponents. The game never makes a step longer: when a PC is slow the race runs slower, not coarser.

`gameSpeed` below 1 makes the steps shorter, above 1 it takes more of them in a frame. `stepsPerFrame` takes more steps
in a frame, each that much shorter: with 8 the race has 480 steps a second.

One step of a car, in this order:

| Function | Does |
| --- | --- |
| `0x0014eb68` | pedals and steering, with the driving aids |
| `0x0014a9c0`, `0x0014615c` | slip angle and slip ratio of each wheel, from the speeds the last step left |
| `0x00142ec0` | what each tyre can hold: load x surface x `loadGrip` x `camberGrip` x `grip` |
| `0x00147310` | the forces of the tyres: the curves, then a circle. **A magic tyre and `setTyreForces` act at its end** |
| `0x00146c4c`, `0x00146e54` | speed and turning of the car from the forces |
| `0x00158394`, `0x001597cc` | engine, centre and axle differentials, the spin of the wheels |
| `0x00149d9c` | all cars: collisions, then each is moved by speed x time |
| `0x001399ac`, `0x0013a0fc` | the road below each wheel, springs and dampers, roll, pitch and fall of the body |

The tyres have no memory: a force follows from the slip of this step alone. Only a magic tyre with a relaxation length
builds its force up over the way it rolls.

## Tyres

A car has six sets of tyre numbers in its specification, from 0x4a8, 0x268 bytes each: `road`, `loose` and `water` of
the front axle, then of the rear one. The table at 0x1318 (24 bytes for each axle) says which set a surface uses.

| Field | Unit | Where | Known by |
| --- | --- | --- | --- |
| `grip` | factor | 0x1350, 0x1354 | code |
| `surfaces` | N for each N of load | set + 0x08 + 4 x surface | code; measured on tarmac |
| `slipLat` | degrees -> share | set + 0x6c | code, measured |
| `slipLong` | ratio -> share; the game counts braking above 0, the library drive | set + 0xf8 | code, measured |
| `limit` | slide -> share; the friction circle | set + 0x1ac | code |
| `slide` | slide -> share | set + 0xbc | code |
| `loadGrip` | N -> share; the game counts N for each metre of width | set + 0x224 | code |
| `camberGrip` | degrees -> share | 0x448, 0x454 | code |

A curve is a count and two lists of up to 32 numbers. Between two points the game takes the straight line, outside them
the last point. The slide of the road tyres is `hypot(slip angle / 90 degrees, slip ratio)`; on loose ground and in
water it is the slip speed in units of 13.9 m/s (50 km/h).

The forces of a road tyre: `slipLat` and `slipLong` give a share for each way, times what the tyre can hold. When both
together are more than `limit`, both are cut down alike. So the "cliff" after the top is the fall of `limit` (and of
`slipLat`); a flat `limit` has none.

## Suspension

Two rows of 0x74 bytes from 0x360. All numbers act at the wheel: the game has no leverage ratio left at this point.

| Field | Unit | Where in the row | Known by |
| --- | --- | --- | --- |
| `spring` | N/m | 0x14 | code, measured |
| `frequency` | 1/s | worked out: sqrt(spring / mass on it) / 2 pi | |
| `damperBump`, `damperRebound` | N at 0.1 and 1 m/s | 0x18, 0x28: F = a + b sqrt(v - c) (`0x0013d784`) | code |
| `dampingRatio` | 1 = no swinging | worked out at 0.1 m/s | |
| `antiRoll` | N/m between left and right | 0x38 | code |
| `rideHeight` | m | 0x60 of the specification, 0x0c | code |
| `travelBump`, `travelRebound` | m from the rest | 0x04, 0x08 | code |
| `bumpStop`, `bumpStopStart`, `bumpStopDamper` | N/m2, m, N s/m | 0x3c, 0x00, 0x48 | code |
| `camber`, `camberGain`, `toe` | degrees, degrees/m, degrees | 0x136c, 0x1374, 0x1398 of the specification | code |

A new spring or height moves the wheel's rest as the game itself does it, so the car stands as high as told. The game
reckons no damper faster than 1 m/s and holds roll and pitch within 35 degrees.

## Differentials

| Field | Unit | Where | Known by |
| --- | --- | --- | --- |
| kind of an axle | 0 not driven, 1 locked, 2 open, 3 and 4 limited slip, 5 viscous, 6 and 7 active yaw | 0x284, a byte each | code |
| `preload`, `accel`, `decel` | Nm, share, share | 0x28c, 0x294, 0x29c | code, measured |
| kind of the centre | 0 rear drive, 1 front drive, 2 and 3 couplings, 4, 8 and 9 fixed split, others active | 0x270 | code |
| `torqueSplit`, `coupling` | share at the front, Nm for each rad/s | 0x278 | code |

What it can pass from one wheel to the other is the larger of `preload` and the axle's torque times `accel` (or `decel`
below 0) (`0x001597cc`). Viscous and active differentials keep their own ways: they have no such numbers to set.

## State

| Field of `telemetry` | Where in the state | Known by |
| --- | --- | --- |
| `velocity`, `speed` | 0x6cc, three floats, z up | code, measured |
| `gLong`, `gLat`, `gUp` | 0x6b4, 0x6b8, 0x6bc | code; measured: the tyres' forces give `gLat` within 0.2 m/s2 |
| `yawRate`, `roll`, `pitch` | 0x6f8, 0x700, 0x6fc | code, measured |
| `throttle`, `brake`, `handBrake`, `steering` | 0x534, 0x538, 0x53c, 0x520 | code |
| `gear`, `clutch`, `rpm`, `engineTorque` | 0x5f8, 0x5f9, 0x590, 0x5a8 | code, measured |
| `fuel`, `mass` | 0x5d4, 0x5d8 | code, measured |

| Field of a wheel | Where in the wheel | Known by |
| --- | --- | --- |
| `slipAngle`, `slipRatio` | 0x24, 0x3c | code; below 30 km/h the game makes the ratio smaller |
| `wheelLoad` | 0x54 | measured: a standing car's four are its weight |
| `forceLong`, `forceLat` | 0x88 + 0x8c, 0x74, and 0x44, 0x48 while it slides | measured, as `gLat` |
| `grip`, `used` | 0x58 x 0x68; what the curves asked for over it | code |
| `spin`, `driveTorque`, `brakeTorque` | 0x34 over the radius, from 0x604, 0x90 | code |
| `compression`, `compressionSpeed`, `springForce`, `damperForce` | 0xcc, 0xd4, 0xdc, 0xe0 | code, measured |
| `camber`, `steering`, `surface`, `dirt` | 0x1c, 0x10, 0xe9, 0xa4 | code |

## Cost

Measured in a race with four cars, on the PC used for the tests, against the 2 ms a mod may take in a frame:
`telemetry` for all four cars costs about 0.1 ms; a mod that also reads the numbers of each wheel (seven fields of
each of the four wheels of each car) about 0.4 ms. `carSetup` for all four cars, with a few fields read, is also about
0.4 ms. The answers are written into the objects of the last call when the mod no longer holds them, so a mod that
calls `telemetry` for every car in every frame is well inside the budget.

## Not in the game

- **Temperature and wear of tyres:** the code is there, but the game's data switch both off for every course. The values
  stand still, so they are not offered.
- **Pressure and contact patch** of a tyre, damage, wind: nothing in the step uses such a number.
- **Toe over the way of the spring**, leverage ratios, damper curves above 1 m/s.
- The meaning of 0x67c (0 to 1, likely the slipstream) is not proven, so it is not offered.
