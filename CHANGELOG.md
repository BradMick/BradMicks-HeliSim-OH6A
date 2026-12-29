# Changelog

## 0.1.2.0

Needs BradMick's HeliSim 1.6.2.0. On an earlier one the cyclic only tilts the disc.

### Editor
- **Hot Start: a checkbox in the Eden editor.** Ticked, an aircraft placed on the ground with a player aboard starts with its engine
  running. With nobody aboard, or only AI, it starts cold. Off by default. It is HeliSim Core's `edenAttributes.hpp`. Flown 2026-12-17.
  ACE's "Enable IR marking lasers" checkbox no longer shows on the OH-6A, which has no turret or camera for that laser.
- **Placed in the air with nobody aboard, it goes on the ground**, from HeliSim 1.6.2. It fell. Known bug, HeliSim's to fix: it is
  on the ground with its engine running, not cold, seen 2026-12-17.

### Flight model
- **The turn rates, 2026-12-28.** 75 deg/s in pitch, 80 in roll and 45 on the pedals against the torque, one second after full control at 2,200 lb, the user's. Held keys ask the same rates, a tap a quarter. The cyclic's coefficient goes by collective and airspeed, HeliSim 1.6.2's. Flown 2026-12-29 and accepted: stable and even across the envelope.
- **2 to 3 deg of left bank at no sideslip in forward flight, 2026-12-28,** the user's: 2 to 100 kt, 3 at 130. The side force goes with the main rotor's torque, as HeliSim 1.6.2 takes it, and pushes right. None in the hover, which hangs 2.0 left on its own. NOT FLOWN.
- **Ground effect by the rotor hub's height, 2026-12-26,** HeliSim 1.6.2's: `gndEffValue` 1.338, the same 22.5% on the skids as before. Flown 2026-12-26.
- **Auto pedal moves with the collective, 2026-12-24.** The foot comes in with the lever at the pickup and as the aircraft slows into the hover, and has faded out by 20 kt. It replaces
  `autoPedalLiftoff`. Needs HeliSim 1.6.2's. Flown in Arma and DCS 2026-12-24. Its first number is set again with the tail.
- **The fuselage makes its own pitching and yawing moment, 2026-12-18.** Needs HeliSim 1.6.2's
  fourth `coefTable[]` number. The top's moment is NASA TN D-1363's (model B, fig 15(c)). The side's slope is set so the rig's yaw
  stiffness at 100 kt is the OH-6A's in NASA CR-3144 (Table II-4, case 20, 276 Nm per deg of sideslip), faired to 20 deg and into
  Padfield's Table 4B.4 past 70. Flown in Arma and DCS 2026-12-18.
- **Core's rigid body flies the aircraft.** `useCoreRigidBody = 1`. The inertia is NASA CR-3144's
  (Fig. II-3b) at 2,200 lb - Ix 415, Iy 1,186, Iz 934, Ixz 127 kg m2 about the fuselage reference
  line, which is the model's level: `inertia[]` {1186, 415, 934}, `inertiaProducts[]` {0, 0, 127}
  (flown 2026-12-15 turned 1.5 deg). Arma's own rate damping no longer acts. The cyclic and both
  rotors' tables are refitted for it (Rotor).
- **Flown on the new airframe and tables, 2026-12-15 15:24**, to 128 kt and 88 deg of bank. The user: "a totally flyable
  and enjoyable helicopter to fly now". With the controls frozen for 40 s the rig's nose still wanders up to 5 deg in
  the hover and 10 at 100 kt; nothing of it was reported in flight.
- **The cyclic keeps its authority with the collective down.** The stick's lift is its own again, on top of whatever
  the collective gives. Fitted tables flown 2026-12-15 17:05 left no nose up in an autorotation. Flown 2026-12-15 20:14.
- **A decel with the collective down no longer snaps the nose up.** At 73 kt it ran to 81 deg/s (flown 2026-12-15 20:14).
  HeliSim 1.6.2 now grows the rotor's damping with the lift a descent gives it: 31 deg/s in the rig on the same stick. Flown
  2026-12-15 20:55, "flies better".
- **The fins lift as the short wings they are.** `dynPressureRatio` 0.840 -> 0.575 upper, 0.883 -> 0.505 lower, from the aspect
  ratios in CR-3144's Table II-1. Flown 2026-12-15 17:05.
- **Auto pedal no longer fights a turn above 50 kt.** It ran to the pedal stop against a steep turn. `pidAutoPedalAero[]` holds the pedal and damps the yaw rather
  than centering the ball, so after dropping the collective the pilot adds right pedal. Flown 2026-12-15 21:11; scaled with the pedals since, NOT FLOWN.

### Flight controls
- **The keys and the mouse ask for the aircraft's own rates,** the rotors' `pitchRate`, `rollRate` and `yawRate`, from HeliSim 1.6.2.
- **Keyboard and mouse fly on HeliSim 1.6.** HeliSim 1.6 flies the cyclic and the pedals from a
  rate command and needs its gains from every aircraft: `pidRateCommandPitch[]`,
  `pidRateCommandRoll[]` and `pidRateCommandYaw[]` are declared. Without them the keyboard and
  mouse cyclic did nothing, and nor did a held pedal key with auto pedal on.
- Removed the rows HeliSim no longer reads: `autoAttRollLimit`, `pidAutoAttPitch[]`,
  `pidAutoAttRoll[]` and `casualModeCom[]`, and from both rotors `flapBackRollMax` and
  `flapBackPitchMax` - HeliSim has worked the disc's flap back out from the rotor itself since
  1.4.0.0.
- `autoAttLevelPitch` is now `autoTaxiPitchFloor`, the name HeliSim 1.6 reads it by.

### Rotor
- **Torque follows gross weight and the air's density.** `fitGrossMass` is declared, 998 kg, the
  2,200 lb the main rotor tables were fitted at. A heavier aircraft takes more torque in forward
  flight, and thin air counts as weight. Sea level at 15 C and 2,200 lb is unchanged, and so is
  the hover at every weight.
- Both rotors' table columns are in kt (were m/s); `autoTorque` 80.0 -> 0.4064 per fpm of descent.
- `autoTorque` 0.4064 -> 0.0279 per fpm (the user, 2026-12-14). Flown 2026-12-14. Then 0.0307, 10% more (the user), flown
  2026-12-16 06:24. Then 0.0399, 30% more (the user, 2026-12-16): the rotor runs faster in a descent. Flown, good.
- **The cyclic's lift is a table by stick and airspeed.** `pitchLiftCoefTable[]` and `rollLiftCoefTable[]` take the place of
  `pitchLiftCoef` and `rollLiftCoef`. Tables flown 2026-12-15 21:11 with two autorotations; today's NOT FLOWN.
- **Auto pedal holds the nose in the hover.** Under 15 kt it could run the pedal stop to stop and the nose to 139 deg/s with no key
  pressed, and a held pedal key asking 45 deg/s reached 98 on the second of two turns, the nose swinging after the release.
  `pidAutoPedalHdg[]` is retuned, and HeliSim 1.6.2 eases a pedal turn in and holds the heading it stops on. Flown 2026-12-16 05:50; scaled with the pedals since, NOT FLOWN.
- **A tapped pedal key moves the heading 1 degree in the hover**, three taps three, with auto pedal on. It did almost nothing. Held past a
  quarter second it is a turn, as before. HeliSim 1.6.2. Flown 2026-12-16 06:24.
- **Known problem: past the hover a held pedal key is uneven** with auto pedal on. Of the 45 deg/s it asks it gives 16 to 42, by speed and by
  the key before it, and the nose comes back as much as 45 deg on release. Bench figures.
- **Known problem: with the collective down, forward stick and roll are quick.** In the rig full forward gives 120 to 144 deg/s
  past the hover and full roll 199 to 240.
- **The blades cone as the OH-6A's do.** The main rotor's `coneAngle` 12 -> 3.7 (the user, 2026-12-15). 12 was the
  Bo 105's; 3.7 gives 2.5 deg in the hover, from NASA CR-3144's blade inertia (Table II-1). With the new airframe
  and tables the rig's nose sits 2.2 deg low at 100 kt and 2.9 at 130; CR-3144 gives 2.9 and 6.0. Flown 2026-12-15 15:24.
- **Known problem: full aft stick held at speed takes the nose past the vertical.** In the rig at 107 kt with the collective at
  0.28, after 3 s of it.
- **The rotors turn the airframe with their full torque.** `reacTqScalar` 0.50 -> 1.00 on the main
  rotor and 0.25 -> 1.00 on the tail rotor, as the AH-64D and EC665 have it (the user, 2026-12-14).
  Flown 2026-12-15.
- The tail rotor's `controlMap[]` is gone: its tables carry the shape.

### Engine
- **Compressor map regenerated** with Core 1.6.1.0's `compressor_map.py --smooth`: MCP 693 C at
  85.1% N1, TOP 749 C at 100.0% N1 (15 C). `fuelIdle` 0.533 -> 0.531.

### Fuselage
- **Fuselage on Core's aero-surface layout.** `fuselageAirfoil` removed; `numElements` 1 and
  `chordLinePos` 0.50 declared. The top and side surfaces take Padfield's Table 4B.4 rows as
  `coefTable[]`, in place of altitude `dragCoefTable` rows. Front drag 0.278 -> 0.265 at sea
  level, for 6 deg nose low at 115 kt; the main rotor tables refitted to match.
- **Top and side tables tuned for the OH-6A.** The top makes almost no lift within 10 deg (NASA
  TN D-1363). The side's drag broadside on is 1.220 -> 0.770, from the Army's sideward flight
  (AD0855043 fig 144), the rows from 20 to 160 deg by the same ratio, and its side force at 10 deg
  is what CR-3144's leaves for the fuselage. Flown 2026-12-15 15:24.
- **Slower at altitude.** The front fuselage drag was one value at every pressure altitude. Its
  rows above 0 ft now rise as the AH-64D's fitted rows do - 20.9% more at 2,000 ft, 28.3% at
  4,000, 38.7% at 6,000 and 54.9% at 8,000 (0.320 / 0.340 / 0.367 / 0.410) - so at the sea level
  max range torque the aircraft loses speed with height: 115.4 kt at sea level, 113.1 at 2,000 ft,
  111.8 at 4,000, 109.7 at 6,000 and 106.0 at 8,000 on a 20 C day (the flat rows gave 115.4 /
  115.8 / 115.0 / 113.9 / 112.2). A stand-in until the rows are solved against the OH-6A's own
  chart. Sea level is unchanged. These speeds are from before the new airframe's refit and have not been rerun.
- Vertical fin airfoil NACA 4418 -> NACA 0012 (the user, 2026-12-14). Flown 2026-12-14.
- Stabilizer canted 25 deg (CR-3144 Table II-1), edges level (the user, 2026-12-14). Flown 2026-12-14.
- **The tail is the real one's size.** The stabilizer works as 0.678 m2 (was 1.00) and the upper fin as
  0.328 (was 0.433), by `dynPressureRatio`; the lower fin was right at 0.139. The fin is now two surfaces,
  `verticalFinUpper` and `verticalFinLower` (CR-3144 Table II-1; the user, 2026-12-15). Flown 2026-12-15.
- **The stabilizer lifts as a short one does.** Its `dynPressureRatio` goes from 0.678 to 0.444: the airfoil
  table's 0.110 per deg is an endless wing's, and a span this short makes about 0.072, an estimate. It holds
  the nose about a third less firmly at 100 kt, and its drag and top lift fall as much (the user,
  2026-12-15). Flown 2026-12-15 15:24.
- **New aerosurface model.** fm.p3d is drawn new, level, to line up with the aircraft in game (the user,
  2026-12-15). The top fuselage is one level plane from nose to boom end; the cabin and the boom sat at two heights and
  two angles. Front, top and side are 12%, 9% and 6% larger. The stabilizer is 0.79 m2 (was 1.00) and sits 0.8 deg
  leading edge up, CR-3144's angle, in place of level. The tail's scales are redone for its areas and keep the same
  working sizes: stabilizer 0.560, upper fin 0.840, lower fin 0.883. Front drag 0.265 -> 0.238, the same drag on the
  bigger panel. Flown 2026-12-15 15:24.
- **The rotors and the center of mass sit where the real ones do.** They were placed to the game's 3D model, whose tail
  is longer than the aircraft's. From fm.p3d and CR-3144 (the user, 2026-12-15): the tail rotor is 4.60 m behind the
  main hub (was 5.04; CR-3144 4.62), the main hub 0.02 m behind the center of mass at 2,200 lb (was 0.12) and 0.96 m
  above it (was 1.07; 0.85), and the mast leans 3 deg forward (was upright). The datum, limits and every load moved
  together, so the balance is unchanged. The rotor you see does not move. The rotor and cyclic tables are refitted for
  it. Flown 2026-12-15 15:24.

## 0.1.1.0

Needs BradMick's HeliSim 1.4.3.0.

### Engine
- **Starts stay inside the TOT limits in every environment.** Start fuel is lower, so the
  start peaks under 749 C even with the power lever brought to IDLE straight after START -
  about 634 C on a standard day, 717 C in Central Asia summer. Before, a start at altitude
  sat over 749 C past its 6 s allowance and damaged the engine. A start takes about 3 s longer.

### Flight controls
- **Tail rotor authority** down about 23% from 0.1.0.0 (30% less, then 10% back), after
  flight tests.

## 0.1.0.0

- First release: the OH-6A's own flight model - T63-A-5A engine, rotors fitted to the hover
  and cruise data, mass and balance, fuel, boost-only flight controls. Needs BradMick's
  HeliSim 1.4.2.0.
