# OH-6A - status

Where the pack is, what is settled, and what is next. Updated after every task.

Started 2026-10-26 on HeliSim Core 1.4.0.0. Built from the Bo 105 pack (`E:\bmkhs_bo105`,
`f514bc9`), following Core's `docs/AIRCRAFT_GUIDE.md`. On GitHub, `BradMick/BradMicks-HeliSim-OH6A`; needs HeliSim Core 1.6.2.0, not released yet.

## Where it is

| # | Work | State |
|---|---|---|
| 1 | Pack scaffold from the Bo 105, renamed, Bo 105 values as `TODO(OH6A)` placeholders | **Done** - `hemtt check` clean |
| 2 | Fuselage and wings generated from the OH-6A's `fm.p3d` | **Done** - `hemtt check` clean; not yet seen in game |

## 10% of the left pedal left at 2,640 lb - NOT FLOWN, 2026-12-26

Rates are deg/s at the fit weight, out of ground effect, no SAS: full stick, and the hover against the torque with the pedal held at its stop. Rates in the entries under this one were read by methods since dropped and do not compare.

| | The build flown 15:46 | Now |
|---|---|---|
| Hover pedal, 2,200 / 2,640 lb, left | 0.72 / 0.99 | 0.65 / 0.90 |
| Against the torque, 2,200 lb | 60 | 84 |
| Left pedal at 60 / 100 kt, ball centered | 0.60 / 0.78 | 0.08 right / 0.12 |
| Full stick, pitch / roll | 75 / 75 | 75 / 75 |
| Torque off the chart at 120 kt, ball centered | 10 | 0.1 |

The stick at 75 flew on the old tail: "this feels good" (`Arma3_x64_2026-12-26_15-46-09.rpt`, 106 s, to 123 kt). Not flown: the new tail, the keys, auto pedal, the collective down, a climb. In the rig it wanders in pitch with the
controls held. Record: the end of Core's `oh6a.txt`.

## Auto pedal moves with the collective - FLOWN IN ARMA AND DCS, 2026-12-24

The user: "i think we've got it now, i'm happy with this" (`Arma3_x64_2026-12-24_10-53-17.rpt`, to 61 kt; DCS 10:49, no flight log). Slowing from 20
to 5 kt the nose stayed within 3.2 deg, 3.8 deg/s at the most, with the collective going 0.47 to 0.69.

Both flights of 2026-12-24 (the user): auto pedal lags slowing into the hover. The user's design: the pedal is fed forward with the
collective, fades out as the aircraft accelerates, and washes back in as it slows. `autoPedalCollective[] = {1.04, 20}`: the OGE hover at 998 kg,
0.715 left on 0.688 of collective, gone by 20 kt (the user's go; it was built at 40 first and not flown). `autoPedalLiftoff` is removed. No other row changed. Core and pack ship together. In
Arma's build and DCS's AH-6J. The bench's figures are at the end of Core's `oh6a.txt`.

- **The pedal keys and forward flight:** flown in DCS, no issues (the user, 2026-12-24), not logged. Settled for Arma too, the same code (the user). The forward row stays.
- **Not applied, not needed so far:** `pidAutoPedalNtt[]` {0.02, 0.004, 0.02, 1.0}, benched.

## The retune on the user's pedal curve - FLOWN IN ARMA, 2026-12-24

The user: "this is overall pretty solid....it's stable, and i'm pretty happy with it" (`Arma3_x64_2026-12-24_07-06-09.rpt`, to 114 kt). Pedal
0.15 left with under 1 deg of sideslip from 90 to 110 kt.

Record: the end of Core's `oh6a.txt`, the last two sections. The guide's table D, steps 1 to 12, twice in the day: first on the power curve's
pedal, then on the user's own curve, smooth from the hover, neutral at 80 kt and 0.25 left at 130 (it was 0.95). Full left's 60 deg/s in the
hover stays. In Arma's build and DCS's AH-6J.

| Rig, 998 kg | Flown 2026-12-23 | Now |
|---|---|---|
| Level flight pedal, 100 / 120 / 130 kt | 0.26 / 0.67 / 0.95 left | 0.12 / 0.21 / 0.25 left |
| A quarter of right pedal, 120 / 130 kt, deg/s | 67 / 153 | 38 / 41 |
| Torque, 0 to 130 kt, most off the chart, points | 1.2 | 0.1 |
| Full stick, 20 to 130 kt, pitch / roll, deg/s, for 80 / 100 | 80 to 84 / 97 to 101 | 77 to 81 / 99 to 102 |
| Full aft, collective down, 70 / 100 / 130 kt, deg/s | 82 / 65 / 32 | 83 / 66 / 33 |
| UNSTABLE in pitch, kt, awareness | 20, 120, 130, of the seven run | 0, 10, 20 |

- **`autoPedalLiftoff` -0.17 -> -0.58**, the pilot's own pedal at lift-off on that flight. Flown on auto pedal 2026-12-24 09:16. No other gain changed.
- **Misses:** forward stick in the hover 94 for 80; full right pedal in the hover 240 for full left's 60.
- **Open:** auto pedal's forward row is 1.2 to 1.6 times weaker on this tail, to be sized on the coming flight's log (turns, a climb, a collective
  drop); its nose-to-tail row is still the Bo 105's; the cruise sideslip.
- **Settled since, above:** turns, a climb and a collective drop for the forward row.
## The pedals neutral at 80 kt - FLOWN IN DCS, 2026-12-23

The user: "quite happy, she flies nice, needs a good tune". Pedal authority "way high", about 50% off to start; settled 2026-12-24: it stays. Halving `yawRate` moves the hover pedal further left, so settle how before the run. Flight in Core's `oh6a.txt`.

The user, after the 65 kt version below: "let's make the pedals neutral by 80 kts". The same `tailfit.py` run with that one number changed.

| Rig, 998 kg | 0 kt | 40 | 70 | 80 | 100 | 120 | 130 |
|---|---|---|---|---|---|---|---|
| Level flight pedal | 0.72 left | 0.03 left | 0.08 right | 0.03 left | 0.26 left | 0.67 left | 0.95 left |
| Full pedal, left / right, deg/s | 60 / 240 | 36 / 67 | 38 / 54 | 40 / 60 | 42 / 75 | 42 / 144 | 42 / 172 |

A quarter of right pedal gives 67 deg/s at 120 kt and 153 at 130; half gives 208 at 130. The lift cells there reach 20.7.
`autoPedalLiftoff` and the auto pedal and pedal key rows are still sized for older tails.

## The pedals neutral at 65 kt - FLOWN IN DCS, 2026-12-23

The user: "flies really nice in dcs". Not flown in Arma.

Record: the end of Core's `oh6a.txt`. `tailfit.py`, 60 deg/s and neutral at 65 kt, the user's. Only the tail tables changed: the cyclic,
main rotor, side force and gains were left alone, so it is not a whole guide fit. In Arma's build and DCS's AH-6J.

| Rig, 998 kg | 0 kt | 40 | 70 | 100 | 120 | 130 |
|---|---|---|---|---|---|---|
| Level flight pedal | 0.72 left | 0.09 left | 0 | 0.30 left | 0.67 left | 0.93 left |
| Full pedal, left / right, deg/s | 60 / 240 | 36 / 73 | 38 / 59 | 42 / 79 | 42 / 138 | 42 / 197 |

- **Little left pedal at speed**, 0.07 from the stop at 130 kt, and right pedal is quick past 110. The lift cells at 130 and 140 kt reach 14.4,
  where the tail before had 0.54.
- **`autoPedalLiftoff` -0.17 and the auto pedal and pedal key rows** are still sized for older tails.
- The 1.6.1 version is on `hotfix/pedal-tables`, flown and set aside: Core 1.6.1's rotor has no pitch authority with the collective down.

## The fuselage moment and the retune - FLOWN, 2026-12-18

Flown in Arma 18:31 (`Arma3_x64_2026-12-18_18-31-34.rpt`, 1,272 kg) and DCS 18:26: "okay, finally, we're good to go". Cruise
sideslip, wings level, ball centered: 5.0 / 7.1 / 7.2 deg at 50-70 / 70-90 / 90-110 kt, was 7.5 / 7.4 / 7.1. The author: "the sideslip is 100% not correct, but it flies". Still open. The fit trims to CR-3144's near zero sideslip at 2 to 3 deg left
bank; Arma shows neither that bank nor a trim ball, so a new flight panel comes first (the author: later).

Record: Core's `oh6a.txt`, "AFTER THE FLIGHT" 45. For the sideslip in cruise. The fuselage top and side carry a moment column (top
NASA TN D-1363; side slope from NASA CR-3144 Table II-4 at 100 kt, into Padfield Table 4B.4). Then the guide's D1 to D12 in full:
cyclic, main rotor, `sideForceCorrection[]`, tail rotor; gains left as they were (the author). Built in Arma and DCS 2026-12-18
(DLLs 18:22). Needs the local HeliSim 1.6.2 build of the same day.

| Rig, 998 kg | 100 kt | 130 kt |
|---|---|---|
| Bank, deg (target) | -2.08 (-2.1) | -3.12 (-3.0) |
| Nose, deg (target) | -3.29 (-2.9) | -5.12 (-6.0) |
| Yaw stiffness, kNm per deg (CR-3144) | -0.27 (-0.276) | -0.46 (-0.433) |

- **Misses in the rig:** full forward stick in the hover 94 deg/s for 80; full pedal at 10 kt 85 left and 240 right for 60; full
  right pedal at 30 kt 43 for 60; the rig's pitch and sideslip flown UNSTABLE at some speeds (`oh6a.txt` 45, D10).
- **The 100 kt slope was Claude's pick**, taken when the author said to go on; CR-3144's 130 kt would be 0.001852 per deg (433 Nm
  per deg). The author's to change.

## The tail on the hover pedal at 0.6 left - FLOWN, 2026-12-18

Record: Core's `oh6a.txt`, "AFTER THE FLIGHT" 44. The 40% pedal margin read as 0.4 of the left side's travel left, so the hover
trims at -0.6 (it was -0.2). `tailfit.py`: full left 60 deg/s hot and heavy, 60 each way from 20 to 130 kt, full right in the hover
on the straight line through the trim, reverse thrust. Flown in Arma 15:46 (`Arma3_x64_2026-12-18_15-46-26.rpt`): "it flies just
fine, better than fine, and it responds exactly as expected". Open: about 7 deg of sideslip in cruise, wings level, ball centered.
Not flown in DCS yet.

## Hot Start in the editor - FLOWN, 2026-12-17

A checkbox on `vn_air_oh6a_base`, from Core's `edenAttributes.hpp`. Ticked, on the ground, with a player aboard, the aircraft starts
running; otherwise cold. Core does the starting, flown on the AH-64D the same day. Needs the Core build of 2026-12-17 11:37 or later.

- **Flown** on `vn_b_air_oh6a_01` (`Arma3_x64_2026-12-17_13-24-46.rpt`): engine on, 99% rotor and 15% torque at the first row, 0.16 s.
- **Not checked:** that the checkbox shows on the other variants.
- **Bug to fix, in Core:** placed in the air with nobody aboard, the aircraft goes on the ground after a second, but running and not
  cold. What is known is in Core's `docs/AIRCRAFT_GUIDE.md`, "Spawned in the air with nobody aboard".
- It hides ACE's marking laser checkbox, which ACE puts on every aircraft. ACE's own log line says `vn_b_air_oh6a_01` has no camera or
  turret for that laser (`Arma3_x64_2026-12-17_13-08-36.rpt`). The other variants were not in that log.

## The tail's zero on the expected pedal - FLOWN, 2026-12-17

Record: `oh6a.txt`, "AFTER THE FLIGHT" 27. Three tail rows in place of five, solved by HeliSim Core's `tailfit.py`. The stops are the flown
ones. Zero puts level flight at the expected pedal. `autoPedalLiftoff` -0.15 -> -0.17, the same thrust. No gain changed.

| On the rig, deg/s | Flown table | Now |
|---|---|---|
| Hover, right pedal, quarter / half / full | 29 / 56 / 99 | 40 / 59 / 99 |
| Hover, left | 30 / 56 / 99 | 30 / 56 / 99 |
| 100 kt, left | 20 / 35 / 60 | 32 / 43 / 60 |
| 100 kt, right | 19 / 35 / 60 | 20 / 36 / 60 |
| Pedal key held 1.5 s in the hover, right / left, bench | 43 / 44 | 45 / 43 |

- **Flown** on real pedals, `Arma3_x64_2026-12-17_10-03-35.rpt`, accepted. Auto pedal, the pedal keys and the -0.17 at lift-off are NOT FLOWN.
- **As flown:** right pedal is weak at 20 to 40 kt, 9 at a quarter and 21 to 23 at half. Centered pedals on the ground push the nose left.

## The airstart's torque spike - FIXED in Core and FLOWN, 2026-12-17

Placed in the air with the engine on, the aircraft starts running and flies. The author, 2026-12-16: it works 90%, and the last 10% is
a big torque spike as it catches up. The fix is Core's, planned for 2026-12-17. From `Arma3_x64_2026-12-16_21-40-38.rpt`, placed at
97 ft and 0 kt, collective 0.722 throughout:

| Time, s | 0.12 | 0.27 | 0.49 | 0.71 | 0.95 | 1.18 | 1.30 | 1.87 |
|---|---|---|---|---|---|---|---|---|
| Torque, % | 3.4 | 2.2 | 17.2 | 52.7 | 81.5 | 99.8 | 67.8 | 63.7 |
| Rotor, % | 100.0 | 98.3 | 93.1 | 91.3 | 93.5 | 98.0 | 99.2 | 99.1 |

The engine starts making almost no torque, so the rotor sags and the engine overshoots bringing it back. From the code: the gas generator
started at idle speed, its governor held the fuel at idle for the first moments, and the fuel then went wide open once the rotor had sagged.

**Changed in Core 2026-12-17.** The engine now starts settled at the trim's torque, and the aircraft starts level. Flown the same day
(`Arma3_x64_2026-12-17_07-40-44.rpt`), placed at 128 ft and 0 kt, 1,089 kg: 66.9% torque and 99.0% rotor from the first row, no spike.
Too heavy to hover inside the continuous torque, it started level at 5 kt. Nothing in this pack changed.

## HeliSim Core 1.6.2.0, Core's rigid body (2026-12-15) - FLOWN, AND GOOD

**Changed since, the pack only, FLOWN, GOOD, COMMITTED:** the main rotor's `autoTorque` 0.0307 -> 0.0399, the user's 30% (record: `oh6a.txt`,
"AFTER THE FLIGHT" 26). Core stays as flown.
- **The author, 2026-12-16: the autorotations are fine, checked.** No rotor speed from that flight is recorded here; it reached 104.1% on 0.0307.

**Core and pack 2026-12-16 06:19: pedal taps, and the feet on the skids. FLOWN 06:24, GOOD, COMMITTED** (record: `oh6a.txt`,
"AFTER THE FLIGHT" 25). Fly both together: the old pack on this Core logs a missing `autoPedalLiftoff` and lifts off at neutral.

| With auto pedal on | 05:50 build | This build |
|---|---|---|
| On the skids | the heading hold wound the pedal over to the right | neutral, no heading held |
| Light, from 75% of the weight | nothing | left pedal feeds in, 0.15 at lift-off |
| Key tapped in the hover, 0.25 s or less | next to nothing | the heading moves 1 deg; on the bench 1.0 to 1.1, three taps 3.1 |
| Key held 1.5 s, right / left, bench | 42 / 43 deg/s | 43 / 44 |
| Quick reversal, bench | 47 then 54 | 47 then 47 |
| HOTAS to keys in the hover | from an old pedal and heading | from where they are |

- **Pack:** `autoPedalLiftoff = -0.15` (new), sized from flights at 1,088 kg, and `autoTorque` 0.0279 -> 0.0307, the user's 10%. No gain row
  changed: the heading row is the one flown at 05:50.
- **The flight** (`Arma3_x64_2026-12-16_06-24-08.rpt`, 236 s, 1,089 kg). The user: "everything else is perfect", and 30% more auto torque.
  Two minutes on the skids at neutral; off them the nose drifted 3 deg right, 2.9 deg/s at most. Each tap 1 deg. Keys held 1.4 s left
  and 2.2 s right: 42 and 55 deg/s. Collective down at 61 to 28 kt, power back on near 200 ft: the rotor 99 to 104%, to 3,970 fpm down.
- **Not flown:** the HOTAS to the keys in the hover.
- **Not cured:** a right key held 4 s reaches 56. Past the hover a held key gives 16 to 42 for 45, and on the bench a right key from the
  60 kt trim comes back 45 deg on release. Slowing into the hover Core takes the heading even if the nose is turning, and the
  nose-to-tail row is still the Bo 105's.

**The build before it, Core 05:48, the pack as at 05:34: the DLL branch's auto pedal. FLOWN 2026-12-16 05:50** (record 24 and 25). The user:
no tap authority on the pedals in the hover.
- **Core:** in the hover a held pedal key's rate builds at 30 deg/s2, a turn starts from the last settled pedal, and the heading is
  taken once the nose has stopped or the foot has arrived. All of it is the DLL branch's, flown on the AH-6J in DCS.
- **Pack, one row:** `pidAutoPedalHdg[]` {0.05, 0.0025, 0.0125, 30} -> {0.02, 0.005, 0.02, 1.0}. Not the AH-6J's.

  | On the bench | 04:48 build | 05:48 build | Wanted |
  |---|---|---|---|
  | Right / left key, 1.5 s, from a steady hover | 64 / no clean start | 42 / 43 deg/s | 45 |
  | The 04:48 flight's two presses, left / right | 58 / 92 (flown 59 / 98) | 47 / 51 | 45 |
  | Nose back after the release, right / left, from a steady hover | 66 deg / no clean start | 4 / 9 | 0 |
  | Key tapped 0.12 s | 2 to 3 deg/s | 0.3 to 0.5 | 15 |
  | The 21:11 flight's swing with no key, most yaw | 126 (flown 138) | 44, the rate it starts at | no swing |

- **Not cured by it, changed in the build above:** sitting on the skids with auto pedal on, the nose creeps left and the heading hold winds
  the foot over against it, to full right by three minutes. In this flight it was at 0.21 right when it lifted off, and the nose went
  to 14 deg/s right.

**The build before that, 05:30, FLOWN 2026-12-16 05:35, DOES NOT WORK** (`Arma3_x64_2026-12-16_05-35-37.rpt`; record 24). It waited for the
nose and the foot both to stop before holding a heading. One 0.12 s tap of right pedal spun the aircraft to 86 deg/s with no heading held.

**The build before that, 04:48, Core and pack, FLOWN 2026-12-16** (`Arma3_x64_2026-12-16_04-48-35.rpt`, 378 s, 1,088 kg; record: `oh6a.txt`,
"AFTER THE FLIGHT" 20 to 22). Fly both together: on an older Core the keys ask the old rates, and an older pack on this Core has
dead keys.

| | Flown | Wanted |
|---|---|---|
| Roll key held 0.23 s | 71.5 deg/s | 75 |
| Pitch key held 0.22 s | 34 | 60, not held long enough |
| Left pedal key held 1.6 s in the hover | 58.6 | 45 |
| Right pedal key held 1.4 s, straight after it | **98** | 45 |
| Torque at 114 kt, 240 fpm down | 57.4% | the rig's 57.2, level |
| Collective on the floor at 68 kt | nose up to +20, 27 deg/s at most, no snap | no snap |

- **Auto pedal's pedal keys in the hover**, changed in the builds above. Left alone it was steady in this flight, not in the 21:11
  one. A key pressed while the foot was still stopping the last turn took the foot's place then as the hover's pedal, 0.5 too far
  right here. After a release the heading was taken with the nose still turning, so it swung back.
- **Not tried:** full stick or pedal, a pitch key held, the pedal keys past the hover, the mouse. 80 / 100 / 60 are still the rig's.

Two things were new in it.

**1. The rates the keys and the mouse ask for are in the pack** (the user: "we need the ability to set the rates for the keyboard
auto pedal and rate command"). `helisim_flightControls.hpp`, {tap, held} in deg/s; they were Core's, the same for every aircraft.

| Row | Tap | Held | Held before | Full control gives |
|---|---|---|---|---|
| `rateCommandPitch[]` | 15 | 60 | 60 | 80 |
| `rateCommandRoll[]` | 15 | 75 | 120 | 100 |
| `rateCommandYaw[]`, auto pedal | 15 | 45 | 45 | 60 |

**2. The fit run start to finish, 2026-12-15.** The 21:10 build stopped after
the cyclic, on rotor and tail tables fitted to the one before it. This is the guide's whole order, "Refitting an aircraft, start
to finish", steps 1 to 12.
- **Changed, pack only:** the main rotor's lift, up to 25% more at 130 kt; both cyclic tables; the tail's. No gain row.

  | On the rig | 21:10 build | Now | Target |
  |---|---|---|---|
  | Torque at 100 / 120 / 130 kt, % | 46.3 / 68.3 / 87.3 | 43.2 / 59.1 / 70.4 | 44 / 60 / 71 |
  | Full stick, pitch and roll, 20 to 130 kt, deg/s | 80 and 100 | 80 and 100 | 80 and 100 |
  | Full aft with the collective down, 70 / 100 / 130 kt | 83 / 63 / 37 | 83 / 66 / 43 | no number |
  | Full pedal, in the hover / past it | 99 / 60 | 99 / 60 | left alone / 60 |

- **Not cured by it:** auto pedal swings the nose in the hover (changed since, above). Forward in the hover is 94. The trim stick sits short of NASA's, 0.11 forward at 100 kt for 0.39.
- **Still to fly:** full stick and full pedal held for a second, and level flight at 100 to 130 kt held for 5 s.

**The build before it, Core and pack, 21:10, FLOWN 21:11** (record: `oh6a.txt`, "AFTER THE FLIGHT" 18 and 19). The user: "i
think we're more or less there". Two autos from 101 and 83 kt with the collective on the floor, the nose up on the stick, no snap.
- **Found in it:** auto pedal swings the nose in the hover, stop to stop and to 139 deg/s, with no key pressed. Its hover row is
  still the Bo 105's.
- **Changed, pack only:** both cyclic tables, fitted by airspeed on the new damping. On the rig full stick gives 80 pitch and
  100 roll each way under power, 0 to 130 kt; forward in the hover gives 94.
- **Collective down, full aft on the rig:** 83 / 63 / 37 deg/s at 70 / 100 / 130 kt, where the 20:54 build gave 48 / 20 / 16.
- **Watch:** collective down, forward is 120 to 144 and roll 199 to 240. The 73 kt decel on its old stick peaks at 49 deg/s, 31
  on the 20:54 build. Torque runs high past 110 kt, 87 for 71 at 130.
- The main rotor, the tail and the cyclic again were left to do: done since (above).

**The build before that, Core and pack, 20:54, FLOWN 20:55** (record: `oh6a.txt`, "AFTER THE FLIGHT" 17 and 18). The user: "flies better, still no
authority, needs retuning for even respones". Collective down at 100 to 125 kt, full aft only balanced the stabilizer.
- **Changed, Core only:** the rotor's pitch and roll damping grows with the lift a descent gives it, so a decel with the
  collective down does not run away. The pack is the 20:14 one, 0.0429 / 0.0420 in every cell.
- **On the rig:** the 73 kt snap flown again peaks at 31 deg/s nose up, flown 81. The 17:05 descent brings the nose up at 19 to
  24 deg/s in the first second, where the flight had about -2; full aft held for 3 s still goes past the vertical.

**The build before it, Core and pack, 20:06, FLOWN 20:14** (record: `oh6a.txt`, "AFTER THE FLIGHT" 15 and 16). Fly both
together; either one with an older build of the other reads the cyclic wrong.
- **The flight's log:** collective down at 100 kt, three-quarter aft just held the nose. Collective on the floor at 73 kt, 0.76
  aft did little for a second, then the nose ran from -6 to +53 deg in 2 s. Pitch under power is quick at 43 to 70 kt.
- **Why:** the 16:36 build, flown 17:05, had no nose up with the collective down. The user: "everything is great, except i
  have zero control authority in an auto".
- **Changed:** Core's original cyclic formula is back (the stick times its coefficient, on top of whatever the collective
  gives), and `pitchLiftCoefTable[]` / `rollLiftCoefTable[]` hold the user's 0.0429 / 0.0420 at every stick and airspeed.
  The user proved those in autorotations on 2026-12-14, on the airframe of that day. The rotor's added damping is out.
- **On the rig:** the 17:05 descent flown again brings the nose up at 19 to 28 deg/s in the first 0.8 s, where the flight
  had about -2. Held full aft it flips after about 1.2 s. Full stick in the hover: 189 forward / 104 aft, 138 left / 185
  right, for 80 and 100.
- **Still to do:** the airspeed fit from those numbers, then every table after the cyclic. The keyboard rows are still sized
  for 80 and 100, so keyboard pitch and roll may be too strong.

**The flight, 15:24, on the pack's 15:19 build and Core's 15:21** (`Arma3_x64_2026-12-15_15-22-21.rpt`, 1,089 kg). The
user: "a perfectly, absolutely pleasant to fly helicopter", "auto pedal needs work sure, and the keyboard gains could use
some tweaking". 410 s, to 127.7 kt, 88 deg of bank, climbs and descents past 3,000 fpm, no script errors. On seven steady
stretches the rig's torque is 0.7 to 1.4 points over the flight's.

**Next, from that log** (record: `oh6a.txt`, "AFTER THE FLIGHT" 11):
- **Auto pedal fights the turn.** `pidAutoPedalAero[]`'s third value, 0.1, is the Bo 105's. On Core's rigid body it is pedal
  per deg/s of yaw rate, so a turn at 8 deg/s of yaw puts in 0.8 of pedal against it. 280 to 301 s: 0.97 right in a left
  turn, then the left stop for 4 s in a right one, with 5 to 9 deg of sideslip.
  **Row changed, never flown, and replaced since (the whole fit again, below):** `{0.3, 0.25, 0.1, 0.2}` ->
  `{0.3, 0.05, 0.03, 0.4}`, picked with Core's `loopbench.py` on this log's own turns, on the old tail (the user: "use the
  bench tool"; record 12). On the bench:

  | | Flown row | New row |
  |---|---|---|
  | Left turn: sideslip / most pedal | 10.1 deg / 0.87 | 6.8 deg / 0.35 |
  | Right turn: most left pedal | 1.00, the stop | 0.07 |
  | Level at 52 / 100 / 130 kt, sideslip after a minute | 4.7 / 1.9 / 1.0 deg | 0.5 / 0.3 / 0.4 deg |
  | Collective dropped at 112 kt: sideslip after 12 s | 7.4 deg | 9.7 deg, still rising |

  It holds the pedal and damps the yaw; it does not center the ball, which the pedal barely moves on this aircraft. After
  dropping the collective the pilot has to add right pedal. No row tried won everywhere; this one is for the turns.
- **Not enough pedal at speed** (found by the user, 2026-12-15). As flown, full left pedal at 100 kt makes 2.7 kNm, the real
  aircraft 6.3 to 7.6; right 1.75 against 3.1 to 3.7. From 60 kt no pedal centers the ball. `tailfit.py` gave every
  airspeed the hover's push, and the nose is nearly twice as stiff as NASA's (`oh6a.txt`, "AFTER THE FLIGHT" 13).
- **The whole fit again, BUILT 16:36, FLOWN 17:05: no nose up with the collective down. Its cyclic is replaced (above)** (the user: "re do the entire process, from step 1 again"; "100, 80, 60/30 /
  refit and rebuild, get me flying"; record 14). It flies on Core's 15:21 build.
  - Changed: the fins' lift for their short span, 0.840 -> 0.575 and 0.883 -> 0.505; every rotor table; the keyboard
    rows; auto pedal's forward row again, now `{0.15, 0.025, 0.015, 0.4}`.

  | Full control, 0 to 130 kt | Flown 15:24 | 16:36 build | Target |
  |---|---|---|---|
  | Pitch, deg/s | 120 | 78 to 84 | 80 |
  | Roll | 120 | 100 | 100 |
  | Pedals past the hover | about 20 left and 13 right at 100 kt, by hand | 60, at 30 kt right 53 | 60 |
  | Half pedal past the hover | not measured | 32 to 37, right 21 to 23 at 20 to 40 kt | 30 |
  | Pedals in the hover | 99 | 99 | left alone |

  - The ball can be centered from 20 to 110 kt (was 50), at 11 to 15 deg of crab from 50 kt up. Not at 120 or 130.
  - Auto pedal damps the yaw and keeps the crab small; it does not center the ball, and it does not catch a dropped
    collective. Which of the two it should do is the user's call.
  - The hover stick trims 0.245 aft (was 0.138). The nose is 1.2 deg higher at 130 kt.
  - 120 and 60 deg/s are kept for modern aircraft (the user; Core's `AIRCRAFT_GUIDE.md`, "Rates by type of aircraft").
- **Keyboard roll goes to the stick's stop.** Changed since: the held rate is the pack's, 75 (above). Core asked 15 deg/s only for a key press's first 0.15 s, then 120, and full stick
  now gives 100. Presses longer than that peaked at 78, 51 and 36 deg/s in the flight. The gains were not the cause. Pitch was close: 59 for the 60 a held key asks.
- The hover and nose-to-tail auto pedal rows were hardly flown: auto pedal was off in the hover.

**The flight before, 07:15 on the builds below.** The user: "i have control of the aircraft", with "some anomalies in yaw
and pitch". The yaw swings came from the canted stabilizer. A pushover at 65 kt in a climb tumbled, because the
rotor lost its damping with its lift. A hard pull-up at 135 s is still open.

**Changed after it, and flown at 15:24** (record: `oh6a.txt`, "AFTER THE FLIGHT"):
- Core: the rotor keeps its damping when it loses lift; swept panels have their true area (the fins were 12% and
  3% too big); every surface acts as one element, the wings, fins and stabilizer now too (the user: "every,
  single. one"); both halves of the split fin go when the fin or boom is lost.
- Pack: the stabilizer's `dynPressureRatio` 0.678 -> 0.444, its real area and a short span's lift (the user).
- Pack: a new fm.p3d, the file of record (the user, 2026-12-15 14:22). The fuselage and the mast are drawn square to
  each other: "this aligns with the in game model", after a first version 3 deg nose up was checked in game. Placed by
  the user with the in-game nudge: forward 0.050, down -2.470, no pitch. The game's 3D model is longer in the tail
  than the manuals' drawings; the flight model follows fm.p3d, not the 3D model ("the FM is what matters", the user).
  The stabilizer is 0.8 deg leading edge up (was level).

  | Area, m2 | Old | New |
  |---|---|---|
  | Front / top / side | 2.09 / 4.64 / 6.42 | 2.33 / 5.07 / 6.83 |
  | Stabilizer / upper fin / lower fin | 1.00 / 0.43 / 0.14 | 0.79 / 0.39 / 0.16 |

- Pack: what follows from the new model, from fm.p3d's reference points and CR-3144's table (the user, 2026-12-15:
  "yes, lean the mast 3 degrees forward and write it"). The old hubs were placed to the 3D model.

  | | Was | Is | CR-3144 |
  |---|---|---|---|
  | Tail rotor hub behind the main hub, m | 5.04 | 4.60 | 4.62 |
  | Main hub behind the CG at 998 kg, m | 0.12 | 0.02 | 0 |
  | Main hub above the CG, m | 1.07 | 0.96 | 0.85 |
  | Mast | upright | 3 deg forward | 3 deg forward |

  Datum 3.280, limits 0.820 / 0.640 and every mass arm 0.146 m aft, so each station and the balance are unchanged (FS
  99.1 at 998 kg). Center of mass z 1.674 -> 1.810, CR-3144's WL 49.6 in place of the game's: its effect on the ground
  is untested. Inertia CR-3144's own, no turn. Stabilizer 0.560, upper fin 0.840, lower fin 0.883: the same working
  sizes. Front drag 0.238, the same drag on the bigger panel. The targets' nose angles are CR-3144's as printed, 1.77 /
  -2.86 / -6.01. fm.p3d against the table, in: main hub 4.3 high, tail hub 4.3 low, stabilizer 2.0 high, upper fin 0,
  lower fin 6.0 low.
- Pack: the main rotor's `coneAngle` 12 -> 3.7 (the user). 12 was the Bo 105's; 3.7 gives this rotor's own 2.5 deg in
  the hover, from CR-3144's blade inertia. It was holding the nose up in cruise.

**The user, 2026-12-15, asked for it finished so it could be flown.** Every table is refitted on the new airframe and in the
pack, flown at 15:24. Record: `oh6a.txt`, "AFTER THE FLIGHT" 9 and 10. Built 2026-12-15 15:19, Core and pack, with Core's
changes above and the loop gains still the Bo 105's.
1. Top and side fuselage tables tuned for the OH-6A (`helisim_fuselage.hpp`). Near straight flight both push back less:
   the top about a tenth of before within 10 deg, the side about a fifth at 10 deg and 63% from 20 deg up.
2. The cyclic and the main rotor, three passes each. The main rotor settled from 0 to 130 kt. 130 kt is the red line on
   the -10's chart, so the top of the envelope.
3. The tail, for 60 deg/s and 40% margin as before. A second run printed the same rows.

**The rig's stability check, for awareness** (the user: "it's not a verdict, it's an awareness tool"; its pass mark has no
outside source). It prints UNSTABLE in pitch at 0, 10, 20, 100, 110 and 130 kt; the flight, to 127.7 kt, was pleasant. Most
off trim in 40 s with the controls frozen, deg:

| kt | 0 | 10 | 20 | 30 | 40-70 | 80 | 90 | 100 | 110 | 120 | 130 |
|---|---|---|---|---|---|---|---|---|---|---|---|
| Now | 5.3 | 5.4 | 2.9 | 0.9 | 0.3 | 0.5 | 0.1 | 9.8 | 4.7 | 0.0 | 3.8 |
| Old tables, new airframe | 6.8 | 3.4 | 2.4 | 0.6 | 0.3 | 5.3 | 3.6 | 0.0 | 32.5 | no trim | no trim |

30 and 80 kt are still growing, too little to be flagged. A real helicopter does not hold in the hover with the controls
held either (Core's `stability.py`). The build flown at 07:15 failed at 0, 10, 20 and 130 kt.

Full stick is 120 deg/s each way, 0 to 130 kt, but for aft at 120 kt (124) and 130 (118). **Aft part stick is late**, and
fitting again does not cure it. Forward / aft, deg/s (from before the rotor's last pass and the new tail):

| kt | Quarter (30 wanted) | Half (60) | Three-quarter (90) |
|---|---|---|---|
| 0 | 28 / 38 | 61 / 67 | 91 / 91 |
| 40 | 30 / 18 | 60 / 36 | 92 / 53 |
| 70 | 25 / 16 | 52 / 29 | 88 / 68 |
| 100 | 27 / 6 | 53 / 13 | 89 / 33 |
| 120 | 16 / 7 | 46 / 13 | 83 / 21 |
| 130 | 26 / 7 | 51 / 14 | 86 / 22 |

Roll is even at every stick. **Past the red line, at 140 kt, full aft reaches 187 deg/s.**

`trim6.py`, rig / CR-3144. Every speed from 0 to 130 kt trims, torque within 0.3 of the chart, each fitted pedal on target:
| | 0 kt | 100 kt | 130 kt |
|---|---|---|---|
| Pitch | 1.6 / 1.8 | -2.2 / -2.9 | -2.9 / -6.0 |
| Bank | -2.6 / -3.0 | -1.7 / -2.1 | -3.4 / -3.0 |
| Forward stick | -0.14 / -0.13 | 0.14 / 0.39 | 0.41 / 0.72 |
| Left stick | 0.10 / 0.04 | 0.16 / 0.17 | 0.20 / 0.34 |

Full pedal from the hover, 1 s:

| | Left | Right |
|---|---|---|
| Sea level, 15 C, 2,200 lb | 99.4 deg/s | 99.4 |
| 4,000 ft, 35 C, 2,139 lb, the heaviest hover | 60.0 (target 60) | 120.9 |

- Quarter pedal turns 3.9% slower right than left, three-quarters 2.8%.
- An inch of pedal from the hover: 0.92 kNm left, 0.51 right. The real aircraft's is about 0.99 both
  ways, so its full throws are not equal; ours are, by the user's choice.
- The pedal at 110 kt is 0.39 right for 0.32: the tail has no column there. The main rotor's lift falls 18% from 110 to
  120 kt; what that does in flight is untested.
- At 4,000 ft and 35 C the rig hovers at 2,139 lb at most, under the 2,200 lb the rotors are fitted at:
  the main rotor's lift table runs out at 65% torque, where the engine still holds 72%. No flight test
  figure found to check it against.

Fitted by Core's `docs/AIRCRAFT_GUIDE.md`, "Fitting the whole aircraft"; record in Core's
`python/dev/fits/oh6a.txt`, targets in `python/dev/fits/oh6a_targets.txt` (998 kg, NASA CR-3144; the
cruise pedals from the Army's flight test, AD0855043 fig. 68).

**Flies only on the local Core 1.6.2 build** (`D:\bmkhs_helisim\.hemttout\build`, 2026-12-15 15:19). Up to
2026-12-16 it called itself 1.6.1.0, as the Workshop one does, and the Workshop one does not read the cyclic's tables. Write down which
one a flight was on. The 07:15 flight was on Core's 07:12 build, with none of Core's changes above, and the pack's 07:14.

New in the 07:14 build. Its figures are its own; the tables have been refitted since (above):
- The cyclic's lift tables, `pitchLiftCoefTable[]` and `rollLiftCoefTable[]`, five rows by nine airspeeds, from
  `ratefit.py`: 120 deg/s at full stick each way, as flown on the rig, 0 to 130 kt (the user's target). **Part
  stick was not even in pitch**, and the user chose to fly it. Most
  reached in 1.5 s, forward / aft, deg/s:

  | kt | Half stick (60 wanted) | Three-quarter (90) | Full (120) |
  |---|---|---|---|
  | 0 | 51 / 50 | 86 / 80 | 120 / 120 |
  | 40 | 47 / 23 | 90 / 62 | 120 / 120 |
  | 70 | 33 / 25 | 81 / 38 | 120 / 120 |
  | 100 | 34 / 17 | 73 / 27 | 120 / 120 |
  | 120 | 1 / 12 | 26 / 16 | 120 / 120 |
  | 130 | 36 / 24 | 66 / 34 | 120 / 119 |
  | 140 | 28 / 40 | 45 / 74 | 101 / 240, Core's limit |

  Roll is close to even from 0 to 130 kt. Two possible causes in pitch, neither tested: the tail is far stiffer
  than CR-3144's, and Core multiplies the rotor's lift by the air coming up through the disc.
- The tail is NASA's size (CR-3144 Table II-1; the user, 2026-12-15): `dynPressureRatio` 0.678 on the
  stabilizer and 0.758 on the upper fin, now 0.560 and 0.840 (above). The fin is two surfaces so each scales alone. In
  that build both keep flying after the fin or boom is lost; fixed since (above).
- `reacTqScalar` 1.00 on both rotors (the user; was 0.50 / 0.25).
- Main rotor tables from `rotortables.py`.
- Tail rows from Core 1.6.2's `tailfit.py` for the user's two numbers, 60 deg/s and 40% pedal margin:
  five rows, no `controlMap[]`. Full pedal from the hover, 1 s:

  | | Left | Right |
  |---|---|---|
  | Sea level, 15 C, 2,200 lb | 95.8 deg/s | 95.8 |
  | 4,000 ft, 35 C, 2,135 lb, the heaviest hover | 60.0 (target 60) | 116.4 |

  These rows were fitted before the fin was resized, so its cruise pedal sat up to 0.053 off target (70 and 90 kt:
  0.327 for 0.380).

Open:
- No side force: `sidefit.py` gives a negative hover row (-0.0180) at the game's center of mass, from
  the door gunner and ammunition sitting 5.4 cm right. With the center of mass on the centerline the
  rows are 0 / 0.0196 / 0.0502. The user's choice, after the stability is settled.
- Guide step 9, the loop gains: `helisim_flightControls.hpp` the keyboard rows are scaled for the new tables and auto pedal's
  forward row is picked on the bench, both flown 21:11. Auto pedal's hover row is picked on the bench, flown 05:50; its nose-to-tail row
  is still the Bo 105's. The new tail makes the hover's pedal stronger: 3.4 kNm per
  unit of pedal left and 1.9 right, from 1.2 and 1.6.
- **fm.p3d and the pack's two files agree** (2026-12-15, the new model). Its quads are stored as triangles, which Core
  1.6.2's generator joins; an older generator refuses it.
- The two fins' scales are by area only; the stabilizer's also has the short span's lift. By the same estimate the fins'
  would be lower still.

Carried in from before:
- `useCoreRigidBody = 1`; inertia from NASA CR-3144 (CHANGELOG).
- Compressor map regenerated with `--smooth`; `fuelIdle` 0.531.
- Flown 2026-12-14, all the user's values: cyclic 0.0429 pitch / 0.0420 roll, `autoTorque` 0.0279,
  vertical fin NACA 0012, stabilizer cant 25 deg. That flight had tail columns from two fits: the
  tail's push reversed near 65 and 125 kt, and it spun and crashed.
- 274c9fe's: both rotors on the in-game nudge's hubs, front drag 0.265, fm.p3d with its animation
  frames.
- The 2026-12-14 whole-aircraft fit on the rigid body was undone the same day. The user: "undo all
  of this, except for the engine changes. undo 100% of everything".
- ca4ca10 (the rigid body with a refitted cyclic and rotor tables) was flown once 2026-12-14. The
  user: "the tail rotor is definitely overpowered and very, very broken".

## HeliSim Core 1.6.0.0 (2026-11-28)

Brought up to what Core 1.6.0.0 reads. `hemtt check` clean; not yet flown on 1.6.

- Added: `pidRateCommandPitch[]` / `Roll[]` / `Yaw[]`, the AH-64D's values (Core's keyboard and mouse
  rate command needs them in every pack); `fitGrossMass = 998` (2,200 lb, the fit record's weight).
- Removed, no longer read by Core: `autoAttRollLimit`, `pidAutoAttPitch[]`, `pidAutoAttRoll[]`,
  `casualModeCom[]`, and `flapBackRollMax` / `flapBackPitchMax` on both rotors (unread since Core
  1.4.0.0, which works flap back out from the rotor).
- The rotor tables were not refitted: on Core 1.6.0.0's rig they still give the fit record's
  torque at every speed from 20 to 160 kt (2,200 lb, sea level, 15 C).
- No `class Wheels` (skids), so none of the taxi rows or `cyclicFade[]` apply.

Open:
- The front fuselage drag's rows above 0 ft are a stand-in: 0.278 raised as the AH-64D's fitted rows
  rise over its own 0 ft row (+20.4, +27.4, +37.5, +53.3 % at 2,000 to 8,000 ft) = 0.335, 0.354,
  0.382, 0.426. On Core's rig at 2,200 lb and 20 C, speed at the sea level max range torque (55%)
  is 115.0 / 112.5 / 111.3 / 109.1 / 102.3 kt at 0 / 2,000 / 4,000 / 6,000 / 8,000 ft (flat it was
  115.0 / 114.5 / 113.8 / 111.6 / 110.2). They still want solving against the -10's max range
  chart with Core's `drag_trim.py`; the chart's speed and torque by FAT and altitude are needed.
- `pidAutoPedalNtt[]` still carries 18.75 as its fourth number, from before it meant the most the
  integral can push. Core's guide: the whole pedal, 1.0.

## Aerosurfaces (task 2)

A new fm.p3d replaced this section's on 2026-12-15 (top of this file). The counts below are its own; every hub, datum,
limit and model y below is the old one's, and each y is now 0.146 less at the same station.

Generated 2026-10-26 by Core's `fm_generateAeroSurfacePoints.py`, then placed from the in-game
nudge with `--add`: pitch -1.500, forward 0.200, down -2.700 (turn, roll, yaw, right 0). The same
nudge set the rotor hubs - main `pivot[]` {0, 0.860, -0.280}, tail {-0.850, -4.177, -0.675} -
and `comCorrection[]` {0, -1.550, 1.674}.

| Surface | Facing | Quads |
|---|---|---|
| `fuselageTop` | up | 8 |
| `fuselageSide` | right | 12 (01 is a triangle) |
| `fuselageFront` | forward | 8 |
| `horizontalStabilizer` | up | 1 - right side only, 25 deg dihedral, 0.8 deg leading edge up, NACA 0012 |
| `verticalFinUpper`, `verticalFinLower` | right | 1 each, NACA 0012 (the user, 2026-12-14) |

fm.p3d's stray point in `fuselageTop01` is fixed. The 2026-10-27 save added point-only references
(`refDatum`, CG limits, rotor masts and pivots), which the generator skips.

Datum and CG limits (2026-10-27) from fm.p3d's `refDatum`, `fwdCgLimit`, `aftCgLimit`, put through
the fm placement (midpoint of each line): `fsDatum` 3.426, `fwdCgLimit` 0.967 (FS 96.8 in),
`aftCgLimit` 0.787 (FS 103.9 in). `emptyMom` 1335.676 puts the empty CG at model y 0.877
(FS 100.4 in), midway between the limits, for the OH-6A's `emptyMass` 524 kg. If the mass
changes, set `emptyMom = emptyMass x 2.549` to keep the CG there.

Seats and loadout (2026-10-27) from `tools/seats.sqf` and `tools/dump.sqf`: 4 seats (the FFV
cargo seat could not be measured - door gunner mirrored), 7 internal magazines, rocket station
on pylon 1 with 4 FFAR stores, 5 equipment items. Round masses are real-world; launcher and
equipment masses and every non-seat arm are estimates (TODO in the file).

`comCorrection[]` y reset to 0 (2026-10-27). The nudge's -1.550 compensated the Bo 105's datum,
limits and seats; with the OH-6A's arms it put the CoM 1.55 m aft of the computed CG (first test
flight: overlay y -0.568 = model 0.908 before the offset). z 1.674 kept - the SOG CoM height.

Fuel (2026-10-27) from the fuel moment chart: JP-8, full 366 lb = 166.0 kg; moment/100 equals
weight in lb, so the arm is FS 100.0 in = model y 0.886.

**Empty CG (2026-10-27): model y 0.657, FS 109.0 in, `emptyMom` 1450.956** - aft of the aft
limit on purpose. With the pilots at y 1.68, no empty CG inside the limits works: even at the
aft limit, pilot and copilot alone give 1.034. Every loading checked (pilot alone to full, each
variant, fuel and ammo empty to full) stays in limits for an empty CG between y 0.616 and 0.697;
0.657 is the middle. Pilot alone 0.821, pilot + copilot no fuel 0.940 (the most forward), `_01`
full 0.899. Revisit if the seat arms, equipment or a real empty CG change.

Flight controls (2026-10-27): no SAS, no holds - `class FMC` removed, `class HydraulicBoost`
(no gate) declared, so the controls are boosted and skip `inputLagValue`. Casual-mode auto
PIDs kept.

Engine (2026-10-27): T63-A-5A. 100% torque = 317 shp (`powerKw` 236.4), so the -10's torque psi
reads as % (80 psi = 252.5 shp limit). PR 6.2, 3.0 lb/s. Limits from the -10 markings (TOT
693/749/843, N1 104/105, N2 104/110, torque 70/80, oil 50-130 psi); starter cutout N1 58%, idle
62%. Compressor map from `tools/oh6a_ratings.txt` (MCP 270 shp at 693 C, TOP 317 shp at 749 C;
N1 at each rating estimated 0.970 / 1.000) - both land in the rig; `fuelIdle` 0.392.
`airflowTable` flat 1.0 until the max torque available chart is fitted. Core's rig
(`python/dev/engine.py`, `airframe.py`, `tools/compressor_map.py`) now runs the engine count the
pack declares - it was hard-wired to two (Core working tree, uncommitted).

Main rotor tables (2026-10-27) fitted with `rotortables.py`, record in Core's
`python/dev/fits/oh6a.txt`: hovers 2200 lb 62%, 2550 lb 76%, peak 2640 lb 80%; the -10's
2200 lb cruise curve, max range 115 kt. Fit OK, every point within 0.5%. Hover collective 0.686.
Front drag 0.278 flat (0.330 before the tail surfaces moved aft, 2026-10-27; the wings then moved
a further 0.2 m aft, 0.1 m up from the in-game nudge, in fm.p3d; taken back 2026-12-15), fitted to 6 deg nose
low at max range (book: 5-7 deg); tables refitted with it - 100 kt 5.2,
115 kt 6.0, 130 kt 6.6 deg in the rig.

Rocket station measured in `_06` (2026-10-27): PylonRight1 {0.885, 1.175, 0.842}. Most forward
gunship loading (pilot + copilot, no fuel or ammo, M229 x4) 0.959 - inside 0.967. Still to
measure: the FFV seat (sit in it in `_01`, run seats.sqf); equipment and ammo arms are estimates.

Start (2026-10-27): Nr did not move until idle - the compressor map's rows below the first rating
held the compressor turbine's expansion, which outgrew the compressor's pressure ratio, so the
power turbine made nothing (0% torque even at idle). Core's `compressor_map.py` now holds the
turbine's share instead (Core working tree, uncommitted); map regenerated, `fuelIdle` 0.533 (idle
5.7% torque, TGT 436 C).

Core engine start rework (2026-10-27, Core working tree, uncommitted): `runawayNg` replaced by
`motoringNg` (dry crank speed; Core solves the starter curve from it); the spool balance now
takes the turbines' power surplus over Ng, so every term is a torque (steady states unchanged);
Core's T700 map corrected below idle. OH-6A `motoringNg` 0.25. Rig start (lever IDLE at 7 s):
dry crank 0.250, N1 58% at 19.9 s with Nr 0.20, peak TGT 674 C at 13 s, idle at 36 s, idle Nr
0.63. Not fitted - needs the OH-6A's own start data (time to 58%, peak TOT).

Start at altitude (2026-10-27): the engine overtemped off sea level. Core now meters fuel below FLY
on inlet pressure (Wf/P3 on corrected Ng), which held the peak under `startTgt`, but in Asia it still
sat over 749 C past the 6 s tier and took damage. `startFuelBase` 0.25 -> 0.06: rig peak with the
lever to IDLE at once 634 C standard day, 689 C Asia, 717 C Central Asia Summer (the worst); 52% at
23-26 s.

First flight tests (2026-10-27): flies well. Changed after them - cyclic `rollLiftCoef` /
`pitchLiftCoef` x 1.3 then x 1.1 (0.238 / 0.451); tail `liftCoefTable` x 1.5 then x 1.2, then x 0.7 and x 1.1 after later flights (x 1.386); tail drag at full left pedal
0.2519 -> 0.0760, from ~50% torque to ~15% (estimate, no OH-6A figure).

Blade masses (2026-10-27): main 7.5 kg, tail 0.5 kg (were the Bo 105's 25 / 1.49). Main rotor
inertia 525 -> 161 kg m2 - Nr decays and recovers about three times faster.

Drivetrain (2026-10-27): engine output 6000 rpm, main rotor 484 rpm, tail rotor 3120 rpm -
`gearRatio` 12.397 / 1.923 in `helisim_simpleRotor.hpp`, same in `rotorGearRatio[]`.

Every value is the generator's default; the Bo 105's tuned front drag (CD 0.358 flat) is gone,
front is now 0.800 rising to 3.000. Check the quads on the airframe with FM debugging, and move
them with `tools/fm_nudge.sqf` if they sit off it.

## The airframe in game

From the config viewer (`vn_b_air_oh6a_01`, 2026-10-26):

- Mod: S.O.G. Prairie Fire (CDLC), author Savage Game Design.
- Parents: `vn_air_oh6a_cargo_base` > `vn_air_oh6a_base` > `vn_helicopter_base` > `Helicopter_Base_H`.
- `bmkhsBaseClass = "vn_air_oh6a_base"` - every OH-6A variant inherits from it.
- Force coefficients seen on `vn_b_air_oh6a_01`: `backRotorForceCoef` 1.5, `bodyFrictionCoef` 0.17.
  The override sits on `vn_air_oh6a_base` only - not yet checked which class declares them.

## Scaffold notes (task 1)

- Not copied from the Bo 105: `fm.p3d`, `tools/`, `docs/BO105_FM.md`, `releases/`.
- Removed: the `BO105_VARIANT` overrides and the Swooper seat block, the HOT stations and store.
- One engine (`numEngines` 1, `Engine02` removed); one fuel tank, 181 kg (61.5 US gal JP-4), no
  transfer - `fn_setup` no longer sets an XFER mode.

## Placeholders still to replace

| File | Still a placeholder |
|---|---|
| `config.cpp` | `requiredAddons` - `loadorder_f_vietnam` until the SOG addon is read with `configSourceAddonList` |
| `cfgVehicles.hpp` | whether a class below `vn_air_oh6a_base` sets the force coefficients again |
| `helisim_engine.hpp` | the Bo 105's 250-C20B - the OH-6A has one T63-A-5A (250-C10), 317 shp, transmission-limited to 252.5 shp |
| `helisim_simpleRotor.hpp` | the Bo 105's rotors and tables - OH-6A 4-blade, 8.03 m, 483 rpm; hubs to place |
| `helisim_rotor.hpp` | the blade element rotors |
| `helisim_mass.hpp` | seat arms - measure with `tools/seats.sqf` |
| `helisim_fuel.hpp` | tank arm and `lowFuelKg` |
| `helisim_fuselage.hpp`, `helisim_wings.hpp` | geometry is the OH-6A's; drag tables, airfoils and `numElements` are generator defaults |
| `helisim_flightControls.hpp` | the gains |
