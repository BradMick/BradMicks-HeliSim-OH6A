/////////////////////////////////////////////////////////////////////////////////////////////
// Rotors - Simple //////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////
//The AH-6J on the OH-6A pack (2026-12-17, flown 2026-12-18): 5-blade main, 8.34 m diameter, 477 rpm; 2-blade tail rotor
//on the left, 1.45 m, 3120 rpm (the OH-6A's).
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
//  bladeMass    - kg, one blade
//
//  DISC TILT - min / mid / max in deg, interpolated from the centred stick. A rotor whose
//  disc does not tilt declares zeroes.
//
//  coneAngle    - deg at full collective. Coning lifts the tips, so the thrust position
//                 moves inboard and the disc carries a vertical arm.
//  pitchLiftCoefTable / rollLiftCoefTable - main rotors only: the cyclic's lift coefficient by
//                 stick (rows) and airspeed (columns, kt). The stick times it is added to the
//                 blades' lift, whatever the collective. This is what makes
//                 the fore/aft and left/right blades carry different lift, so the pitch and
//                 roll moments come out of real forces at real positions.
//  gndEffValue  - thrust multiplier on the deck, fading to 1.0 by one rotor diameter up.
//                 A rotor that does not sit in ground effect declares 1.0.
//  reacTqScalar - scales the tangential blade drag that produces the yaw reaction. The same
//                 drag drives the transmission, which this does not touch.
//
//  liftCoefTable / dragCoefTable - rows are the control axis that loads this rotor
//  (collective for a main, pedal for a tail), columns are the airspeeds in the header row,
//  kt. The drag table carries induced and profile together, and its airspeed columns carry
//  how they vary with speed - that is what the transmission feels.

    numSimpleRotors = 2;
    //Rotor limits, Nr - {normal low, normal high, high rotor, maximum}; below and above normal is transient.
    //Gross mass the main rotor tables are fitted at - 3,000 lb, the user's for the AH-6J 2026-12-17. Core adjusts lift for weight
    //from it. The tables below are fitted at it.
    fitGrossMass = 1361; //kg
    //AH-6J Fig 5-1: low at the 95% engine-out audio, 99-100% continuous, 106.5% maximum; high rotor the OH-6A's.
    nrLimits[] = {0.95, 1.00, 1.05, 1.065};
    class SimpleRotors {
        class SimpleRotor01 {
            type             = "main";
            direction        = "ccw";
            damageRole       = "mainRotor";
            numBlades        = 5;         //MD 530F Technical Description; AH-6J
            //Hub on fm.p3d's, {-0.003, 0.814, 0.403}. The pivot sits 0.019 aft of fm.p3d's so the leaned mast reaches it.
            pivot[]          = {-0.003, 0.795, 0.046};
            rotation[]       = {-3.00, 0.00, 0.00};   //mast 3 deg forward, CR-3144 Table II-1 (PDF p34); upright in the 3D model
            mastLength       = 0.358;     //m
            gearRatio        = 12.579;    //6000 / 477 rpm, 100% N2, MD 530F Plus RFM CSP-FF-1 2-6 (OH-6A 484)
            torqueTau        = 0.10;      //s

            bladeRadius      = 4.168;     //m, 27.35 ft diameter, MD 530F Plus RFM CSP-FF-1 fig 1-1 (p1-14)
            bladeChord       = 0.1715;    //m, 6.75 in, the OH-6A's: the 530F's not found
            bladeMass        = 7.500;     //kg, 16.5 lb, the OH-6A's: the 530F's not found

            pitchFlapMin     = -10.0;     //deg
            pitchFlapMid     =   0.0;
            pitchFlapMax     =  20.0;
            rollFlapMin      = -10.5;
            rollFlapMid      =   0.0;
            rollFlapMax      =   7.0;

            coneAngle        = 4.88;  //deg at full collective: 2.75 in the hover (1,361 kg, 477 rpm, CR-3144's blade inertia x R^2, 68.42 kg m2) over the 0.564 hover collective; flown 2026-12-18
            gndEffValue      = 1.225;
            reacTqScalar     = 1.00;
            autoTorque       = 0.0399;    //per fpm of descent - the user's value, 2026-12-16. Not flown.

            //Rows are the stick, + forward and + left; the blades' lift changes by the stick times the cell.
            //ratefit.py --targets python/dev/fits/ah6j_targets.txt --wings-level-from 200, the AH-6J, 2026-12-17: 80 deg/s pitch
            //  and 100 roll at full stick each way, 0 to 130 kt. Settled with the rotor tables in four rounds, unchanged after the
            //  tail. Flown 2026-12-18. Forward in the hover is at the least a cell may be and reaches 94. 140 kt is 130's.
            pitchLiftCoefTable[] = {
                         {"A/S",      0,     20,     40,     70,     90,    100,    120,    130,    140}
                        ,{-1.00, 0.0541, 0.0020, 0.0681, 0.0660, 0.0779, 0.0642, 0.0550, 0.0322, 0.0322}
                        ,{ 0.00, 0.0020, 0.0020, 0.0434, 0.0660, 0.0779, 0.0642, 0.0550, 0.0322, 0.0322}
                        ,{ 1.00, 0.0020, 0.0116, 0.0434, 0.0702, 0.1086, 0.1260, 0.1670, 0.1950, 0.1950}
                        };
            rollLiftCoefTable[] = {
                         {"A/S",      0,     20,     40,     70,     90,    100,    120,    130,    140}
                        ,{-1.00, 0.0274, 0.0269, 0.0285, 0.0407, 0.0505, 0.0517, 0.0652, 0.0726, 0.0726}
                        ,{ 0.00, 0.0274, 0.0269, 0.0285, 0.0407, 0.0505, 0.0517, 0.0652, 0.0726, 0.0726}
                        ,{ 1.00, 0.0492, 0.0500, 0.0528, 0.0668, 0.0780, 0.0797, 0.0952, 0.1038, 0.1038}
                        };

            //rotortables.py --bc 0.003 -0.074 2.365 --cg 0.054 0.837 -0.555 --hover 3000lb:47 3500lb:58 3950lb:70 4277lb:80
            //  --curve 0:47 10:44 20:38 30:32 40:27 50:26 60:26 70:26 80:29 90:33 100:41 110:47 120:59 130:74
            //  140:89 150:104 160:119 --mr 94 --cruise-pitch -6.01 --cruise-kt 130: the AH-6J, ah6j_targets.txt, 2026-12-17. Flown 2026-12-18.
            //140-160 kt extended along the chart's last slope. 4,277 lb is past the chart (ah6j.txt).
            liftCoefTable[] = {
                        {"A/S",     0,     10,     20,     30,     40,     50,     60,     70,     80,     90,    100,    110,    120,    130,    140,    150,    160,    180}
                        ,{0.000, 0.0380, 0.0407, 0.0467, 0.0547, 0.0661, 0.0723, 0.0772, 0.0850, 0.0829, 0.0793, 0.0692, 0.0731, 0.0680, 0.0663, 0.0709, 0.0787, 0.0912, 0.1163}
                        ,{0.850, 0.3582, 0.3839, 0.4404, 0.5163, 0.6240, 0.6817, 0.7285, 0.8015, 0.7817, 0.7479, 0.6529, 0.6895, 0.6412, 0.6252, 0.6690, 0.7423, 0.8605, 1.0971}
                        ,{0.900, 0.3428, 0.3674, 0.4214, 0.4941, 0.5972, 0.6524, 0.6971, 0.7670, 0.7480, 0.7158, 0.6248, 0.6598, 0.6136, 0.5983, 0.6402, 0.7104, 0.8235, 1.0500}
                        ,{0.950, 0.3163, 0.3390, 0.3889, 0.4559, 0.5510, 0.6020, 0.6432, 0.7077, 0.6902, 0.6604, 0.5765, 0.6088, 0.5661, 0.5520, 0.5907, 0.6555, 0.7599, 0.9688}
                        ,{1.000, 0.2744, 0.2941, 0.3373, 0.3955, 0.4780, 0.5222, 0.5580, 0.6139, 0.5988, 0.5729, 0.5001, 0.5281, 0.4911, 0.4789, 0.5124, 0.5686, 0.6592, 0.8404}
                        };
            dragCoefTable[] = {
                        {"A/S",     0,     10,     20,     30,     40,     50,     60,     70,     80,     90,    100,    110,    120,    130,    140,    150,    160,    180}
                        ,{0.000, 0.0037, 0.0019, 0.0009, 0.0006, 0.0003, 0.0002, 0.0001, 0.0001, 0.0001, 0.0001, 0.0001, 0.0001, 0.0001, 0.0001, 0.0001, 0.0001, 0.0001, 0.0001}
                        ,{0.564, 0.0277, 0.0274, 0.0267, 0.0263, 0.0263, 0.0263, 0.0263, 0.0263, 0.0263, 0.0263, 0.0278, 0.0302, 0.0327, 0.0351, 0.0375, 0.0400, 0.0424, 0.0424}
                        ,{0.675, 0.0348, 0.0344, 0.0336, 0.0330, 0.0330, 0.0330, 0.0330, 0.0330, 0.0330, 0.0330, 0.0349, 0.0379, 0.0410, 0.0441, 0.0471, 0.0502, 0.0533, 0.0533}
                        ,{0.775, 0.0425, 0.0420, 0.0410, 0.0403, 0.0403, 0.0403, 0.0403, 0.0403, 0.0403, 0.0403, 0.0426, 0.0463, 0.0501, 0.0538, 0.0576, 0.0613, 0.0651, 0.0651}
                        ,{0.850, 0.0491, 0.0485, 0.0474, 0.0466, 0.0466, 0.0466, 0.0466, 0.0466, 0.0466, 0.0466, 0.0492, 0.0536, 0.0579, 0.0622, 0.0665, 0.0709, 0.0752, 0.0752}
                        ,{0.900, 0.0638, 0.0631, 0.0616, 0.0606, 0.0606, 0.0606, 0.0606, 0.0606, 0.0606, 0.0606, 0.0640, 0.0696, 0.0752, 0.0809, 0.0865, 0.0921, 0.0978, 0.0978}
                        ,{0.950, 0.0883, 0.0873, 0.0853, 0.0839, 0.0839, 0.0839, 0.0839, 0.0839, 0.0839, 0.0839, 0.0886, 0.0964, 0.1042, 0.1120, 0.1198, 0.1276, 0.1353, 0.1353}
                        ,{1.000, 0.1276, 0.1261, 0.1232, 0.1212, 0.1212, 0.1212, 0.1212, 0.1212, 0.1212, 0.1212, 0.1280, 0.1392, 0.1505, 0.1617, 0.1730, 0.1842, 0.1955, 0.1955}
                        };

            //sidefit.py --targets python/dev/fits/ah6j_targets.txt --wings-level-from 200, 2026-12-17: one sign. Flown 2026-12-18.
            sideForceCorrection[] = {
                 {  0, 0.0003}
                ,{100, 0.0177}
                ,{130, 0.0612}
            };
        };

        class SimpleRotor02 {
            type             = "tail";
            direction        = "ccw";
            damageRole       = "tailRotor";
            numBlades        = 2;
            pivot[]          = {-0.003, -4.086, -0.496};   //ah6j.p3d's tailRotorPivot and tailRotorMast: 0.300 aft, 0.050 up of fm.p3d's
            rotation[]       = {0.00, -90.00,  0.000};
            mastLength       = 0.260;     //m, left
            gearRatio        = 1.923;     //6000 / 3120 rpm, the OH-6A's; the AH-6J's not found, the user's 2026-12-17
            torqueTau        = 0.10;      //s

            bladeRadius      = 0.724;     //m, 4.75 ft diameter, MD 530F Plus RFM CSP-FF-1 fig 1-1 (p1-14)
            bladeChord       = 0.1346;    //m, 5.3 in, the OH-6A's: the 530F's not found
            bladeMass        = 0.500;     //kg, 1.1 lb, the OH-6A's: the 530F's not found

            //The tail disc does not tilt - pedal changes its pitch, not its plane.
            pitchFlapMin     = 0.0;
            pitchFlapMid     = 0.0;
            pitchFlapMax     = 0.0;
            rollFlapMin      = 0.0;
            rollFlapMid      = 0.0;
            rollFlapMax      = 0.0;

            coneAngle        = 0.0;
            gndEffValue      = 1.0;
            reacTqScalar     = 1.00;
            autoTorque       = 0.0;

            //Rows are the pedal, -1 full left to 1 full right; left carries the main rotor's torque.
            //tailfit.py --targets python/dev/fits/ah6j_targets.txt --wings-level-from 200, the AH-6J, 2026-12-17: 60 deg/s hot and
            //  heavy (1,473 kg) and from 20 to 130 kt; zero puts level flight at the OH-6A's expected pedal. Flown 2026-12-18.
            //  Paste all or none.
            liftCoefTable[] = {
                         {"A/S",      0,     20,     40,     70,     90,    100,    120,    130,    140}
                        ,{-1.00,-0.5384,-0.3423,-0.3560,-0.5112,-0.6903,-0.8256,-1.0944,-1.3132,-1.3977}
                        ,{ 0.00,-0.1769,-0.2174,-0.1961,-0.2151,-0.3306,-0.3748,-0.4252,-0.4750,-0.5595}
                        ,{ 1.00,-0.1030,-0.1100,-0.0230, 0.0272, 0.1171, 0.0876, 0.0068,-0.0259,-0.1104}
                        };
            dragCoefTable[] = {
                         {"A/S",      0,     20,     40,     70,     90,    100,    120,    130,    140}
                        ,{-1.00, 0.0436, 0.0365, 0.0363, 0.0394, 0.0419, 0.0455, 0.0500, 0.0527, 0.0558}
                        ,{ 0.00, 0.0326, 0.0332, 0.0323, 0.0334, 0.0354, 0.0367, 0.0365, 0.0372, 0.0392}
                        ,{ 1.00, 0.0304, 0.0306, 0.0287, 0.0303, 0.0309, 0.0322, 0.0333, 0.0331, 0.0338}
                        };
        };
    };
