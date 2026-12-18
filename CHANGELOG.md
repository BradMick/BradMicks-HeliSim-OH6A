# Changelog

## Not released: branch `surface-moment`

Needs HeliSim Core's branch of the same name.

### Flight model
- **The fuselage top carries a pitching moment.** Its `coefTable[]` takes a fourth number, CM, from NASA TN D-1363 fig 15(c). The
  pitch stiffness at speed is about half the flown build's in the rig. NOT FLOWN.
- **The cyclic, the main rotor and the tail refitted on it**, the guide's fit order steps 1 to 12 (Core's `oh6a.txt` 43): 80 pitch and 100 roll at full
  stick, torque within 0.5% of the chart, the pedal stops as flown. No side force: sidefit's rows swing sign. Gains unchanged.
  NOT FLOWN.

### The AH-6J on the pack - flown in Arma 2026-12-18
The pack flies as the AH-6J, a stand-in for RHS's MELB AH-6M until that has a pack of its own. Record: Core's `ah6j.txt`.
- **Its fuselage and tail:** `ah6j.p3d`, through the wind tunnel; the stabilizer halves and the end plates split, each scaled
  from its aspect ratio.
- **Its rotor:** five blades, 8.34 m, 477 rpm (MD 530F Plus RFM). The tail rotor stays at the OH-6A's 3,120 rpm. Cone 4.88.
- **Its mass:** empty 722 kg, 3,950 lb maximum, fitted at 3,000 lb. Inertia from the AH-6J DCS mod's `entry.lua`.
- **Its engine, the 250-C30:** 650 shp; 80 psi on the torquemeter is 575 shp. The limits are from the TM's Fig 5-1. The
  compressor map is built from one rating, TOP. It swings at a held collective at 15 and 20 fps.
- **Fitted by the guide's order, steps 1 to 12:** 80 pitch and 100 roll at full stick, torque on the TM's chart within 0.3%
  from 0 to 130 kt, a side force row, and the tail at 60 deg/s each way from 20 to 130 kt. Gains unchanged.
- **Its tail rotor from the NACA 0012:** five pedal rows from the airfoil on +23 / -13 deg of blade pitch, scaled and shifted per
  airspeed so the trim sits on the expected pedal (-0.6 in the hover) and full left gives 60 deg/s. `autoPedalLiftoff` -0.55.
  Flown 2026-12-18 09:00: flyable, but no right pedal comes in with forward speed.
- **The fit order again from step 2 on that tail,** from the flown cyclic, main rotor and side force, steps 2 to 10 run. The
  cyclic unchanged. The main rotor refitted with every trim at the expected pedal. No side force: sidefit's rows swing sign
  (-0.0032 / +0.0202 / +0.0570). The tail rows refitted on it. Gains unchanged: the forces are functionally the same. NOT FLOWN.

## 0.1.2.0

Needs BradMick's HeliSim 1.6.2.0. On an earlier one the cyclic only tilts the disc.

### Editor
- **Hot Start: a checkbox in the Eden editor.** Ticked, an aircraft placed on the ground with a player aboard starts with its engine
  running. With nobody aboard, or only AI, it starts cold. Off by default. It is HeliSim Core's `edenAttributes.hpp`. Flown 2026-12-17.
  ACE's "Enable IR marking lasers" checkbox no longer shows on the OH-6A, which has no turret or camera for that laser.
- **Placed in the air with nobody aboard, it goes on the ground**, from HeliSim 1.6.2. It fell. Known bug, HeliSim's to fix: it is
  on the ground with its engine running, not cold, seen 2026-12-17.

### Flight model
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
- **Full pedal turns 60 deg/s past the hover, the same each way, 20 to 130 kt** (the user, 2026-12-15, beside the Army's flight
  test, AD0855043). Both rotors' tables are refitted. The pedals used to run out at speed: full left at 100 kt makes 9.6 kNm,
  was 2.7, and the ball can be centered to 110 kt, was 50. Half pedal gives 32 to 37 deg/s, but 21 to 23 to the right at 20 to
  40 kt. Flown 2026-12-15 17:05.
- **Right pedal in the hover answers sooner, and the pedals sit where the real ones do.** The tail rotor's table is three rows, full left,
  0 and full right. 0 puts level flight at the pedal expected: 0.20 left in the hover, 0.37 right at 100 kt, from the Army's flight test
  (AD0855043) but for the hover's, the author's. In the rig a quarter of right pedal from the hover gives 40 deg/s, was 29, and a quarter
  of left at 100 kt 32, was 20. Full pedal is as it was. Flown 2026-12-17, on real pedals.
- **The fins lift as the short wings they are.** `dynPressureRatio` 0.840 -> 0.575 upper, 0.883 -> 0.505 lower, from the aspect
  ratios in CR-3144's Table II-1. Flown 2026-12-15 17:05.
- **Auto pedal no longer fights a turn above 50 kt** (`pidAutoPedalAero[]` {0.3, 0.25, 0.1, 0.2} -> {0.15, 0.025, 0.015, 0.4}).
  It ran to the pedal stop against a steep turn. Picked on the bench; flown 2026-12-15 21:11. It holds the pedal and damps the yaw rather
  than centering the ball, so after dropping the collective the pilot adds right pedal.
- The keyboard's rate command rows are scaled for the new tables: pitch and roll x 1.15, pedals x 0.5. Flown 2026-12-15 21:11.

### Flight controls
- **The keys and the mouse ask for the OH-6A's own rates.** `rateCommandPitch[]` {15, 60}, `rateCommandRoll[]` {15, 75} and
  `rateCommandYaw[]` {15, 45}, auto pedal's: deg/s for a tap and for a held key, three quarters of what full control gives.
  HeliSim 1.6.2 reads them from the aircraft. A held roll key asked 120, more than the 100 full stick gives, and put the
  stick on its stop. Flown 2026-12-16: a held roll key reached 71.5.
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
  `pitchLiftCoef` and `rollLiftCoef`. Fitted from the user's 0.0429 pitch and 0.0420 roll: full stick gives 80 deg/s of pitch
  and 100 of roll each way, 0 to 130 kt, in the rig, but for 94 forward in the hover. With the collective down full aft gave
  63 deg/s at 100 kt, 20 before the fit. Flown 2026-12-15 21:11, two autorotations in it. Fitted again with the rotor and the
  tail since: 66 at 100 kt. Flown 2026-12-16, an autorotation from 68 kt with no snap; full aft not used.
- **Auto pedal holds the nose in the hover.** Under 15 kt it could run the pedal stop to stop and the nose to 139 deg/s with no key
  pressed, and a held pedal key asking 45 deg/s reached 98 on the second of two turns, the nose swinging after the release.
  `pidAutoPedalHdg[]` {0.05, 0.0025, 0.0125, 30} -> {0.02, 0.005, 0.02, 1.0}, and HeliSim 1.6.2 eases a pedal turn in and
  holds the heading it stops on. On the bench a held key reaches 43 to 44, 47 on a quick reversal, and the nose comes back 4 to 9 deg.
  The row flown 2026-12-16 05:50.
- **A tapped pedal key moves the heading 1 degree in the hover**, three taps three, with auto pedal on. It did almost nothing. Held past a
  quarter second it is a turn, as before. HeliSim 1.6.2. Flown 2026-12-16 06:24.
- **Auto pedal rests at neutral on the skids and feeds in left pedal for lift-off**, 0.15 of it as the rotor takes the last quarter of
  the weight: `autoPedalLiftoff = -0.15`, which HeliSim 1.6.2 asks of every aircraft with skids. It used to wind over to full right in
  about three minutes, and the nose swung right at lift-off. Sized from flights at 1,088 kg. Flown 2026-12-16 06:24: the nose drifted 3 deg.
  Now -0.17, the same thrust on the tail's new rows. NOT FLOWN.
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
- **Main rotor tables refitted** with `rotortables.py`. Flown 2026-12-15, then refitted three times on the new
  airframe to the -10's 2,200 lb torque chart: within 0.3% torque from 0 to 130 kt. The refit flown 2026-12-15 15:24.
- **Every rotor table fitted once more, in the guide's order, on the cyclic that keeps its authority.** The 21:11 build's
  rotors were fitted on the cyclic before it, and torque ran high past 100 kt: 87% at 130 for the chart's 71. Now within 0.9%
  from 0 to 130 kt. Full pedal 60 deg/s each way past the hover, 99 in it, as before. No gain changed. Flown 2026-12-16: 57% torque
  at 114 kt, the rig's number at that weight. Full stick and full pedal were not tried.
- **Full pedal turns the aircraft the same left and right.** The tail rotor is refitted with Core
  1.6.2's `tailfit.py` from two numbers, the user's (2026-12-15): 60 deg/s 1 s after full left pedal
  at 4,000 ft and 35 C in the heaviest hover, and 40% of the pedal travel left in the hover. In the
  rig at sea level, 15 C and 2,200 lb, full pedal gives 99.4 deg/s each way (18 left and 102 right
  before) and half pedal 56.3. Right is 4% weaker than left at a quarter pedal and 3% at
  three-quarters. Flown 2026-12-15 at 95.8 each way, then refitted on the new airframe. The refit flown 2026-12-15 15:24.
- The hover holds 0.20 left pedal (was 0.50), and the cruise pedals are the Army's flight test's
  (AD0855043, fig. 68): 0.37 right at 40 kt, 0.38 from 70 to 90, 0.18 at 130.
- The tail rotor's `controlMap[]` is gone: its tables have five rows and carry the shape.
- The rows flown on 2026-12-14 came from two fits, and the tail's push reversed near 65 and 125 kt. The
  18 left and 102 right are a later single fit's, never flown.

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
