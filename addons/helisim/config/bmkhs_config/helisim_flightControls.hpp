/////////////////////////////////////////////////////////////////////////////////////////////
// Flight Controls //////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////
//TODO(OH6A): pidAutoPedalNtt is still the Bo 105's (the EC665 Tiger's). The pitch, roll and yaw rate command
//rows are the Bo 105's, scaled.
    inputLagValue     = 0.95;
    //Auto taxi pitch floor
    autoTaxiPitchFloor = -5.0;    //deg

/////////////////////////////////////////////////////////////////////////////////////////////
// Hydraulic boost //////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////
//The OH-6A has no SAS, no holds and no FMC - boosted controls only. While boost is on
//(bmkhs_hydBoostOn, default true) and the gate holds, every axis skips the inputLagValue lag.
//No systems (useSystems = 0), so nothing gates it.
    class HydraulicBoost {
        gate[] = {};
    };

    //A held key and full mouse travel ask the rotors' pitchRate, rollRate and yawRate, a tap a quarter of it: helisim_simpleRotor.hpp

    //Keyboard rate command, sized to this aircraft's control authority: control per deg/s of rate error
    //NOT YET SCALED for the rates in helisim_simpleRotor.hpp: these, and the auto pedal rows below, are the build flown 2026-12-28 18:23's.
    pidRateCommandPitch[] = {0.04489, 0.2244, 0.0004489, 1.0};
    pidRateCommandRoll[]  = {0.01657, 0.08282, 0.0001657, 1.0};
    pidRateCommandYaw[]   = {0.009447, 0.02362, 0.00009447, 1.0};

    //Auto-pedal
    //The foot moves with the collective: {pedal per unit of collective, against the main rotor's torque, kt it has faded out by}.
    //  The OGE hover's pedal over its collective at 2,200 lb. NOT YET SET for the hover's 0.67 left. 20 kt flown 2026-12-24.
    autoPedalCollective[] = {0.978, 20};
    pidAutoPedalHdg[]   = {0.01889, 0.004724, 0.01889, 1.0000};
    pidAutoPedalNtt[]   = {0.01417, 0.003779, 0.002362, 18.750};
    //loopbench.py, 2026-12-15: damps the yaw, does not center the ball. Flown 2026-12-15 21:11, before the scaling.
    //The limit covers level flight's most, 0.25 left at 130 kt.
    pidAutoPedalAero[]  = {0.1417, 0.02362, 0.01417, 0.4000};
