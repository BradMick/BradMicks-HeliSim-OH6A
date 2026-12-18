/////////////////////////////////////////////////////////////////////////////////////////////
// Rotors - Simple //////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////
//The OH-6A: 4-blade main, 8.03 m diameter, 484 rpm; 2-blade tail rotor on the left, 3120 rpm.
//Hubs from fm.p3d's rotor points, not the game's 3D model; gear ratios set from 6000 rpm engine output.
//A rotor is a hub at a position turning blades of a given size, so its geometry, its blade
//and what it does with the controls are defined together here. Core reads numSimpleRotors
//and loops; nothing downstream indexes by rotor NUMBER.
//
//The simple model works four fixed blade positions and scales by blade count, so the lift
//and drag tables carry what the rotor does rather than deriving it per blade element.
//
//  type         - "main" or "tail". What the rotor IS, so Core never assumes rotor 0 is
//                 the main one.
//  direction    - "ccw" or "cw", seen from above.
//  numBlades    - the four modelled positions are scaled to this.
//  pivot[]      - hub position, {lateral, longitudinal, vertical} in m,
//                 right-positive / nose-positive / up-positive
//  rotation[]   - disc orientation, {pitch, roll, yaw} in deg
//  mastLength   - m along the disc's own up axis, from pivot to hub
//  gearRatio    - rotor to engine shaft; shared with the transmission model
//  torqueTau    - s, torque filter time constant
//  damageRole   - the hitpoint role that destroys this rotor. A rotor that declares none
//                 cannot be destroyed.
//
//  BLADE
//  bladeRadius  - m
//  bladeChord   - m
//  bladeMass    - kg, one blade. Core takes it as an even bar for the rotor's inertia about the mast.
//  hingeOffsetRatio - main rotor: the flap hinge's distance from the mast over bladeRadius. Read by Core's branch dynamic-flapping only.
//
//  DISC
//  lonCyclic / latCyclic - main rotor: min / mid / max blade pitch in deg, from the centred stick, + forward and
//                 + left. Read by Core's branch dynamic-flapping only.
//  gndEffValue  - thrust multiplier on the deck, fading to 1.0 by one rotor diameter up.
//                 A rotor that does not sit in ground effect declares 1.0.
//  reacTqScalar - scales the tangential blade drag that produces the yaw reaction. The same
//                 drag drives the transmission, which this does not touch.
//
//  airfoil      - main rotor: the blade's section, by name from helisim_airfoils.hpp. Core's branch dynamic-flapping.
//  collectivePitchMin / Max - main rotor: blade pitch at 75% radius in deg at the collective's bottom and top. Core's branch
//                 dynamic-flapping: the blades' lift and drag come from their angle of attack through the airfoil.
//
//  liftCoefTable / dragCoefTable - tail rotor: rows are the pedal, columns are the airspeeds in the header row,
//  kt. The drag table carries induced and profile together, and its airspeed columns carry
//  how they vary with speed - that is what the transmission feels.

    numSimpleRotors = 2;
    //Rotor limits, Nr - {normal low, normal high, high rotor, maximum}; below and above normal is transient.
    //Gross mass the fits are run at - 2,200 lb. The rig's default weight; the main rotor takes no weight adjustment from it.
    fitGrossMass = 998; //kg
    nrLimits[] = {0.98, 1.02, 1.05, 1.10};
    class SimpleRotors {
        class SimpleRotor01 {
            type             = "main";
            direction        = "ccw";
            damageRole       = "mainRotor";
            numBlades        = 4;
            //Hub on fm.p3d's, {-0.003, 0.814, 0.403}. The pivot sits 0.019 aft of fm.p3d's so the leaned mast reaches it.
            pivot[]          = {-0.003, 0.795, 0.046};
            rotation[]       = {-3.00, 0.00, 0.00};   //mast 3 deg forward, CR-3144 Table II-1 (PDF p34); upright in the 3D model
            mastLength       = 0.358;     //m
            gearRatio        = 12.397;    //6000 / 484 rpm
            torqueTau        = 0.10;      //s

            bladeRadius      = 4.015;     //m, 26.33 ft diameter
            bladeChord       = 0.1715;    //m, 6.75 in
            //AIAA 41018 p. 1045 gives the blade 1.16 slugs, 16.9 kg, heavier at the root. 13.2 is the even bar that gives the four blades
            //  283 kg m2 about the mast, worked out, hub left out (Core's fits/oh6a.txt, AFTER THE FLIGHT 28). Was 7.5. Flown 2026-12-17 17:00, not retuned
            bladeMass        = 13.200;    //kg
            hingeOffsetRatio = 0.0349;    //0.46 ft / 13.17 ft, AIAA 41018 p. 1045. Flown 2026-12-17 17:00, not retuned

            gndEffValue      = 1.225;
            reacTqScalar     = 1.00;

            //NACA 0015 on the aircraft (AD0855043 App. III, p221); the pack's NACA 0012 for now, the user 2026-12-17.
            airfoil          = "NACA 0012";
            //13.6 deg of travel: CR-3144 Fig. II-2 (PDF p36), 0.155 deg per % x 0.88 flex. Placed so the rig's hover pitch at
            //  2,390 lb sits at 0.53 of the travel, AD0855043 Fig 68 (p107): 4.8 of 9.10 in at 12 kt, sea level. trim6.py --kt 0
            //  --gwt 1084: 7.56 deg. NOT FLOWN
            collectivePitchMin = 0.39;    //deg at 75% radius
            collectivePitchMax = 13.99;

            //Cyclic blade pitch in deg at the stick's stops and center, + forward and + left: CR-3144 Fig. II-2 (PDF p36), half the travel
            //  each way, taking the blade angle as zero at the stick's center, which the report does not say. Core's branch dynamic-flapping reads these.
            //  What the released Core reads, the cyclic tables, pitchFlap*, rollFlap* and coneAngle, is at 54e5854.
            //Stops tuned at the hover for 80 pitch and 100 roll each way, ratefit.py --check --kt 0 (Core's fits/oh6a.txt, 39): 82 / 76, 103 / 102.
            //  Was +-9.0 and +-5.0625, flown 2026-12-17 17:00. No trim at 130 kt on these in the rig. NOT FLOWN
            lonCyclicMin     = -6.038;    //deg
            lonCyclicMid     =  0.0;
            lonCyclicMax     =  4.096;
            latCyclicMin     = -4.441;
            latCyclicMid     =  0.0;
            latCyclicMax     =  6.099;
        };

        class SimpleRotor02 {
            type             = "tail";
            direction        = "ccw";
            damageRole       = "tailRotor";
            numBlades        = 2;
            pivot[]          = {-0.003, -3.786, -0.546};   //fm.p3d's tailRotorPivot and tailRotorMast
            rotation[]       = {0.00, -90.00,  0.000};
            mastLength       = 0.260;     //m, left
            gearRatio        = 1.923;     //6000 / 3120 rpm
            torqueTau        = 0.10;      //s

            bladeRadius      = 0.648;     //m, 4.25 ft diameter
            bladeChord       = 0.1346;    //m, 5.3 in
            bladeMass        = 0.500;     //kg, 1.1 lb

            gndEffValue      = 1.0;
            reacTqScalar     = 1.00;

            //Rows are the pedal, -1 full left to 1 full right; left carries the main rotor's torque.
            //tailfit.py --targets python/dev/fits/oh6a_targets.txt --wings-level-from 200, 2026-12-17. The stops are the rows flown
            //  2026-12-16: 60 deg/s in the rig hot and heavy in the hover and from 20 to 130 kt, 53 right at 30. Zero puts level
            //  flight at the expected pedal, 0.20 left in the hover (the author's) and 0.37 right at 100 kt. Flown 2026-12-17.
            //  Half pedal right is weak at 20 to 40 kt. Paste all or none.
            liftCoefTable[] = {
                         {"A/S",      0,     20,     40,     70,     90,    100,    120,    130,    140}
                        ,{-1.00,-0.4255,-0.3145,-0.3940,-0.5995,-0.7923,-0.8809,-1.0900,-1.2034,-1.2197}
                        ,{ 0.00,-0.1558,-0.1784,-0.1876,-0.3213,-0.4385,-0.4746,-0.4256,-0.3460,-0.3623}
                        ,{ 1.00,-0.0688,-0.0723, 0.0204, 0.2832, 0.4391, 0.4977, 0.5930, 0.6292, 0.6129}
                        };
            dragCoefTable[] = {
                         {"A/S",      0,     20,     40,     70,     90,    100,    120,    130,    140}
                        ,{-1.00, 0.0402, 0.0358, 0.0373, 0.0415, 0.0440, 0.0467, 0.0499, 0.0507, 0.0523}
                        ,{ 0.00, 0.0320, 0.0322, 0.0321, 0.0348, 0.0365, 0.0377, 0.0362, 0.0345, 0.0349}
                        ,{ 1.00, 0.0294, 0.0297, 0.0278, 0.0271, 0.0276, 0.0282, 0.0294, 0.0301, 0.0307}
                        };
        };
    };
