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
    //2026-12-15, for the 80 / 100 / 60 deg/s tables: pitch and roll x 1.15, old over new power; yaw x 0.5, between
    //the hover and cruise. Flown 2026-12-15 21:11.
    //2026-12-26, for the small move of 7.5: pitch x 0.988, roll x 1.171, yaw as it was. The keys NOT FLOWN.
    pidRateCommandPitch[] = {0.03409, 0.1704, 0.0003409, 1.0};
    pidRateCommandRoll[]  = {0.02021, 0.101, 0.0002021, 1.0};
    pidRateCommandYaw[]   = {0.0100, 0.0250, 0.00010, 1.0};

    //Auto-pedal
    //The foot moves with the collective: {pedal per unit of collective, against the main rotor's torque, kt it has faded out by}.
    //  The OGE hover at 2,200 lb, 0.715 left on 0.688; 20 kt from loopbench.py on the 2026-12-24 09:16 approach. Flown 2026-12-24 10:53.
    autoPedalCollective[] = {1.04, 20};
    pidAutoPedalHdg[]   = {0.0200, 0.0050, 0.0200, 1.0000};
    pidAutoPedalNtt[]   = {0.0150, 0.0040, 0.0025, 18.750};
    //loopbench.py on the 60 deg/s tail, 2026-12-15: damps the yaw, does not center the ball. Flown 2026-12-15 21:11.
    //The limit covers level flight's most, 0.25 left at 130 kt.
    pidAutoPedalAero[]  = {0.1500, 0.0250, 0.0150, 0.4000};
