# Changelog

## 0.1.2.0

Needs BradMick's HeliSim 1.6.0.0.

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

### Fuselage
- **Slower at altitude.** The front fuselage drag was one value at every pressure altitude. Its
  rows above 0 ft now rise as the AH-64D's fitted rows do - 20% more at 2,000 ft, 27% at 4,000,
  38% at 6,000 and 53% at 8,000 - so at max range torque the aircraft loses speed with height:
  115 kt at sea level, 111 kt at 4,000 ft and 102 kt at 8,000 ft on a 20 C day (it held 110 kt at
  8,000 ft before). A stand-in until the rows are solved against the OH-6A's own chart. Sea
  level is unchanged.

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
