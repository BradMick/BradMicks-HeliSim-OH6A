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

    //Keyboard and mouse rates, deg/s: {tap, held}. Held is three quarters of the least full control gives, 44 / 69 from
    //the hover to 130 kt, and 60 on the pedals in the hover. NOT FLOWN.
    rateCommandPitch[] = {15, 33};
    rateCommandRoll[]  = {15, 52};
    rateCommandYaw[]   = {15, 45};    //auto pedal

    //Keyboard rate command, sized to this aircraft's control authority: control per deg/s of rate error
    //Pitch and roll sized to 75 deg/s at full stick, 2026-12-26; yaw as flown 2026-12-15 21:11. The keys NOT FLOWN.
    pidRateCommandPitch[] = {0.03409, 0.1704, 0.0003409, 1.0};
    pidRateCommandRoll[]  = {0.02021, 0.101, 0.0002021, 1.0};
    pidRateCommandYaw[]   = {0.009, 0.0225, 0.00009, 1.0};

    //Auto-pedal
    //The foot moves with the collective: {pedal per unit of collective, against the main rotor's torque, kt it has faded out by}.
    //  The OGE hover at 2,200 lb, 0.647 left on 0.688; 20 kt from loopbench.py on the 2026-12-24 09:16 approach. Flown 2026-12-24 10:53.
    autoPedalCollective[] = {0.94, 20};
    pidAutoPedalHdg[]   = {0.018, 0.0045, 0.018, 1.0000};
    pidAutoPedalNtt[]   = {0.0135, 0.0036, 0.00225, 18.750};
    //loopbench.py, 2026-12-15: damps the yaw, does not center the ball. Flown 2026-12-15 21:11.
    //The limit covers level flight's most, 0.25 left at 130 kt.
    pidAutoPedalAero[]  = {0.1500, 0.0250, 0.0150, 0.4000};
