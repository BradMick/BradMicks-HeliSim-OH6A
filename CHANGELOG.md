# Changelog

## 0.1.2.0

Needs BradMick's HeliSim 1.6.1.0.

### Flight model
- **Core's rigid body flies the aircraft.** `useCoreRigidBody = 1`. The inertia is NASA
  CR-3144's (Fig. II-3b) at 2,200 lb - Ix 415, Iy 1,186, Iz 934, Ixz 127 kg m2 about the fuselage
  reference line - turned the 1.5 deg the model sits nose up of that line: `inertia[]`
  {1186, 422, 927}, `inertiaProducts[]` {0, 0, 140}. Arma's own rate damping no longer acts, so
  the cyclic and the main rotor tables are refitted (Rotor).

### Flight controls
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
- **Main rotor on fm.p3d's position, shaft 3 deg forward.** fm.p3d's main rotor mast
  points turned 3 deg forward about the hub (NASA CR-3144 Fig. II-1), then placed: `pivot[]`
  {0, 0.860, -0.280} -> {-0.003, 0.886, -0.031}, `rotation[]` pitch 0 -> -4.50 (the 3 deg plus the
  1.5 deg the model sits nose up), `mastLength` 0.66 -> 0.35. fm.p3d's hub is at FS 103.1;
  CR-3144 gives FS 100.
- **Cyclic refitted for the rigid body.** `pitchLiftCoef` 0.451 -> 0.0287 and
  `rollLiftCoef` 0.238 -> 0.0458, for 120 deg/s at full stick in the hover: found with a scratch
  script running Core's `ratefit.py` solve from a lower start. `ratefit.py` as written, run on
  them, gives pitch 0.0287 (full throw -182.6 / +57.4 deg/s) and roll 0.0460 (-99.6 / +140.4).
- **Main rotor tables refitted on the rigid body.** Core's `rotortables.py` with the new
  cyclic, front drag 0.265 kept: every point within 0.5% of the torque curve; 130 kt trims 1.5 deg
  nose low in the rig.
- **Side force declared.** `sideForceCorrection[]` from Core's `sidefit.py`, for
  CR-3144's hover bank and its 100 kt bank and sideslip: -0.0375 at 0 kt, -0.0136 at 100. The
  130 kt row is 0.0000: that speed did not solve.
- Both rotors' table columns are in kt (were m/s); `autoTorque` 80.0 -> 0.4064 per fpm of descent.
- fm.p3d's 31 animation frames removed: stale copies of its points, the tail surfaces where they
  sat before the in-game nudge. Nothing else in the file changed.

### Engine
- **Compressor map regenerated** with Core 1.6.1.0's `compressor_map.py --smooth`: MCP 693 C at
  85.1% N1, TOP 749 C at 100.0% N1 (15 C). `fuelIdle` 0.533 -> 0.531.

### Fuselage
- **Fuselage on Core's aero-surface layout.** `fuselageAirfoil` removed; `numElements` 1 and
  `chordLinePos` 0.50 declared. The top and side surfaces take Padfield's Table 4B.4 rows as
  `coefTable[]`, in place of altitude `dragCoefTable` rows. Front drag 0.278 -> 0.265 at sea
  level, for 6 deg nose low at 115 kt; the main rotor tables refitted to match.
- **Slower at altitude.** The front fuselage drag was one value at every pressure altitude. Its
  rows above 0 ft now rise as the AH-64D's fitted rows do - 20.9% more at 2,000 ft, 28.3% at
  4,000, 38.7% at 6,000 and 54.9% at 8,000 (0.320 / 0.340 / 0.367 / 0.410) - so at the sea level
  max range torque the aircraft loses speed with height: 115.4 kt at sea level, 113.1 at 2,000 ft,
  111.8 at 4,000, 109.7 at 6,000 and 106.0 at 8,000 on a 20 C day (the flat rows gave 115.4 /
  115.8 / 115.0 / 113.9 / 112.2). A stand-in until the rows are solved against the OH-6A's own
  chart. Sea level is unchanged.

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
