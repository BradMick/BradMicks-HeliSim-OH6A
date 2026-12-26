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
//  gndEffValue  - thrust multiplier with the hub at the ground, fading to 1.0 with the hub one rotor diameter up.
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
    //Gross mass the main rotor tables were fitted at - 2,200 lb. Core adjusts lift for weight from it.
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
            bladeMass        = 7.500;     //kg, 16.5 lb

            pitchFlapMin     = -10.0;     //deg
            pitchFlapMid     =   0.0;
            pitchFlapMax     =  20.0;
            rollFlapMin      = -10.5;
            rollFlapMid      =   0.0;
            rollFlapMax      =   7.0;

            coneAngle        = 3.7;   //deg at full collective: 2.5 in the hover, CR-3144 Table II-1 (PDF p34) blade inertia 63.49 kg m2
            gndEffValue      = 1.338; //1.225 on the skids, the hub 2.68 m up
            reacTqScalar     = 1.00;
            autoTorque       = 0.0399;    //per fpm of descent - the user's value, 2026-12-16. Not flown.

            //Rows are the stick, + forward and + left; the blades' lift changes by the stick times the cell.
            //ratefit.py --targets python/dev/fits/oh6a_targets.txt --wings-level-from 200, 2026-12-26: the same small move gives the same
            //  response at every speed, 7.5 deg/s for 0.1 of the control in pitch and roll, 0 to 130 kt; 140 takes 130's. Settled with
            //  the rotor and tail tables below. Flown in Arma 2026-12-26, to 123 kt. Needs Core's damping of 2026-12-15 20:54.
            pitchLiftCoefTable[] =
            {
             {"A/S",      0,     20,     40,     70,     90,    100,    120,    130,    140}
            ,{-1.00, 0.0455, 0.0505, 0.0574, 0.0728, 0.0736, 0.0664, 0.0673, 0.0690, 0.0690}
            ,{ 0.00, 0.0455, 0.0505, 0.0574, 0.0728, 0.0736, 0.0664, 0.0673, 0.0690, 0.0690}
            ,{ 1.00, 0.0455, 0.0505, 0.0574, 0.0728, 0.0736, 0.0664, 0.0673, 0.0690, 0.0690}
            };
            rollLiftCoefTable[] =
            {
             {"A/S",      0,     20,     40,     70,     90,    100,    120,    130,    140}
            ,{-1.00, 0.0258, 0.0262, 0.0279, 0.0362, 0.0436, 0.0451, 0.0464, 0.0482, 0.0482}
            ,{ 0.00, 0.0258, 0.0262, 0.0279, 0.0362, 0.0436, 0.0451, 0.0464, 0.0482, 0.0482}
            ,{ 1.00, 0.0258, 0.0262, 0.0279, 0.0362, 0.0436, 0.0451, 0.0464, 0.0482, 0.0482}
            };

            //rotortables.py --targets python/dev/fits/oh6a_targets.txt --wings-level-from 200 --extra-cols 140 150 160 180, 2026-12-26, on the
            //  cyclic above: the -10's 2,200 lb torque, 0 to 130 kt; past it the columns are extrapolated, not fitted. Flown in Arma 2026-12-26, to 123 kt.
            liftCoefTable[] =
            {
             {"A/S",      0,     10,     20,     30,     40,     50,     60,     70,     80,     90,    100,    110,    120,    130,    140,    150,    160,    180}
            ,{0.000, 0.0318, 0.0350, 0.0403, 0.0482, 0.0559, 0.0637, 0.0699, 0.0762, 0.0757, 0.0729, 0.0657, 0.0608, 0.0513, 0.0490, 0.0467, 0.0443, 0.0420, 0.0374}
            ,{0.850, 0.3000, 0.3306, 0.3799, 0.4543, 0.5271, 0.6012, 0.6593, 0.7186, 0.7145, 0.6880, 0.6198, 0.5740, 0.4839, 0.4620, 0.4401, 0.4183, 0.3964, 0.3527}
            ,{0.900, 0.2871, 0.3164, 0.3636, 0.4347, 0.5044, 0.5754, 0.6309, 0.6877, 0.6838, 0.6584, 0.5931, 0.5493, 0.4631, 0.4421, 0.4212, 0.4003, 0.3794, 0.3375}
            ,{0.950, 0.2649, 0.2919, 0.3355, 0.4011, 0.4654, 0.5309, 0.5821, 0.6346, 0.6309, 0.6075, 0.5473, 0.5068, 0.4273, 0.4080, 0.3886, 0.3693, 0.3500, 0.3114}
            ,{1.000, 0.2298, 0.2532, 0.2910, 0.3480, 0.4037, 0.4605, 0.5050, 0.5505, 0.5473, 0.5270, 0.4747, 0.4397, 0.3706, 0.3539, 0.3371, 0.3204, 0.3036, 0.2701}
            };
            dragCoefTable[] =
            {
             {"A/S",      0,     10,     20,     30,     40,     50,     60,     70,     80,     90,    100,    110,    120,    130,    140,    150,    160,    180}
            ,{0.000, 0.0037, 0.0019, 0.0009, 0.0006, 0.0003, 0.0002, 0.0001, 0.0001, 0.0001, 0.0001, 0.0001, 0.0001, 0.0001, 0.0001, 0.0001, 0.0001, 0.0001, 0.0001}
            ,{0.688, 0.0219, 0.0216, 0.0212, 0.0208, 0.0208, 0.0208, 0.0208, 0.0208, 0.0208, 0.0208, 0.0208, 0.0208, 0.0211, 0.0219, 0.0219, 0.0219, 0.0219, 0.0219}
            ,{0.814, 0.0273, 0.0270, 0.0265, 0.0260, 0.0260, 0.0260, 0.0260, 0.0260, 0.0260, 0.0260, 0.0260, 0.0260, 0.0264, 0.0273, 0.0273, 0.0273, 0.0273, 0.0273}
            ,{0.850, 0.0291, 0.0287, 0.0282, 0.0277, 0.0276, 0.0276, 0.0276, 0.0276, 0.0276, 0.0276, 0.0276, 0.0276, 0.0281, 0.0291, 0.0291, 0.0291, 0.0291, 0.0291}
            ,{0.900, 0.0378, 0.0373, 0.0367, 0.0360, 0.0359, 0.0359, 0.0359, 0.0359, 0.0359, 0.0359, 0.0359, 0.0359, 0.0365, 0.0378, 0.0378, 0.0378, 0.0378, 0.0378}
            ,{0.950, 0.0523, 0.0516, 0.0508, 0.0499, 0.0497, 0.0497, 0.0497, 0.0497, 0.0497, 0.0497, 0.0497, 0.0497, 0.0506, 0.0523, 0.0523, 0.0523, 0.0523, 0.0523}
            ,{1.000, 0.0756, 0.0746, 0.0733, 0.0720, 0.0718, 0.0718, 0.0718, 0.0718, 0.0718, 0.0718, 0.0718, 0.0718, 0.0731, 0.0756, 0.0756, 0.0756, 0.0756, 0.0756}
            };
            //sidefit.py --targets python/dev/fits/oh6a_targets.txt --wings-level-from 200, 2026-12-26. Negative: pushes right. Flown in Arma 2026-12-26, to 123 kt.
            sideForceCorrection[] =
            {
             //{in-plane airspeed kt, fraction of thrust}
             {  0, -0.01486}
            ,{100, -0.01189}
            ,{130, -0.00323}
            };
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
            //tailfit.py --targets python/dev/fits/oh6a_targets.txt --wings-level-from 200, 2026-12-26: full left 60 deg/s in the
            //  hover, zero cancels the torque on the ground, level flight on the targets file's pedalCurve, the user's: neutral at
            //  80 kt, 0.25 left at 130. Flown in Arma 2026-12-26, to 123 kt.
            liftCoefTable[] =
            {
             {"A/S",       0,      10,      20,      30,      40,      70,      80,      90,     100,     110,     120,     130,     140}
            ,{-1.00, -0.2773, -0.2410, -0.2046, -0.2204, -0.2360, -0.3378, -0.3968, -0.4556, -0.5171, -0.5802, -0.6432, -0.7106, -0.7293}
            ,{ 0.00, -0.0354, -0.1240, -0.1332, -0.1101, -0.1085, -0.1036, -0.0949, -0.0772, -0.0561, -0.0249, -0.0039,  0.0260,  0.0166}
            ,{ 1.00,  0.2066, -0.0069, -0.0618,  0.0002,  0.0189,  0.1307,  0.2070,  0.3011,  0.4049,  0.5305,  0.6353,  0.7626,  0.7625}
            };
            dragCoefTable[] =
            {
             {"A/S",      0,     10,     20,     30,     40,     70,     80,     90,    100,    110,    120,    130,    140}
            ,{-1.00, 0.0372, 0.0351, 0.0329, 0.0331, 0.0333, 0.0357, 0.0367, 0.0376, 0.0394, 0.0403, 0.0412, 0.0418, 0.0426}
            ,{ 0.00, 0.0324, 0.0326, 0.0311, 0.0307, 0.0305, 0.0320, 0.0326, 0.0329, 0.0339, 0.0357, 0.0366, 0.0410, 0.0418}
            ,{ 1.00, 0.0295, 0.0310, 0.0306, 0.0296, 0.0285, 0.0292, 0.0295, 0.0297, 0.0308, 0.0317, 0.0322, 0.0402, 0.0411}
            };
        };
    };
