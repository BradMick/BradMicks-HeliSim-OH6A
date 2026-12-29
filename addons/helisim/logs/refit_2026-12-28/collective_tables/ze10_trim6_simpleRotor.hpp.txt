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
    //The turn rates, deg/s at full control, the SAS off, at fitGrossMass: pitchRate and rollRate in the main rotor, yawRate, the hover
    //against the torque, in the tail. The tools tune to them, and a held key asks them, a tap a quarter. A new number needs a refit.
    //Core writes them to the RPT beside what is typical of the class, pitch / roll / yaw: cargo 10-20 / 20-40 / 20-40,
    //utility 20-35 / 40-65 / 40-60, light 30-45 / 50-80 / 50-80, attack 35-55+ / 70-110+ / 60-95+.
    rateClass = "light";
    nrLimits[] = {0.98, 1.02, 1.05, 1.10};
    class SimpleRotors {
        class SimpleRotor01 {
            type             = "main";
            pitchRate        = 75;        //deg/s
            rollRate         = 80;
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
            //Tuned to pitchRate and rollRate above, each side its own number: ratefit.py, then full forward at 70 to 120 kt and full aft at 120 put on the smooth curve through the rest, 2026-12-28. 140 takes 130's. NOT FLOWN.
            pitchLiftCoefTable[] =
            {
             {"A/S",               0,              20,              40,              60,              80,             100,             115,             125}
            ,{ 0.00, {0.0280,0.0050}, {0.0340,0.0050}, {0.0440,0.0050}, {0.0530,0.0100}, {0.0600,0.0171}, {0.0700,0.0289}, {0.0880,0.0393}, {0.1000,0.0467}}
            ,{ 0.25, {0.0320,0.0050}, {0.0380,0.0050}, {0.0500,0.0050}, {0.0565,0.0054}, {0.0600,0.0136}, {0.0650,0.0294}, {0.0740,0.0425}, {0.0800,0.0507}}
            ,{ 0.50, {0.0360,0.0050}, {0.0420,0.0050}, {0.0560,0.0050}, {0.0600,0.0050}, {0.0600,0.0072}, {0.0600,0.0269}, {0.0600,0.0447}, {0.0600,0.0555}}
            ,{ 0.70, {0.0360,0.0050}, {0.0420,0.0050}, {0.0560,0.0050}, {0.0600,0.0050}, {0.0600,0.0051}, {0.0600,0.0219}, {0.0600,0.0417}, {0.0600,0.0553}}
            ,{ 0.85, {0.0360,0.0050}, {0.0420,0.0050}, {0.0560,0.0050}, {0.0600,0.0050}, {0.0600,0.0130}, {0.0600,0.0257}, {0.0600,0.0380}, {0.0600,0.0509}}
            };
            rollLiftCoefTable[] =
            {
             {"A/S",               0,              20,              40,              60,              80,             100,             115,             125}
            ,{ 0.00, {0.0060,0.0265}, {0.0054,0.0293}, {0.0065,0.0315}, {0.0060,0.0325}, {0.0050,0.0323}, {0.0050,0.0324}, {0.0050,0.0330}, {0.0050,0.0374}}
            ,{ 0.25, {0.0069,0.0281}, {0.0072,0.0316}, {0.0082,0.0337}, {0.0084,0.0346}, {0.0071,0.0354}, {0.0050,0.0355}, {0.0050,0.0344}, {0.0050,0.0358}}
            ,{ 0.50, {0.0079,0.0301}, {0.0092,0.0334}, {0.0135,0.0375}, {0.0207,0.0446}, {0.0197,0.0480}, {0.0062,0.0408}, {0.0050,0.0377}, {0.0050,0.0368}}
            ,{ 0.70, {0.0073,0.0318}, {0.0139,0.0363}, {0.0259,0.0442}, {0.0371,0.0551}, {0.0389,0.0639}, {0.0277,0.0624}, {0.0116,0.0509}, {0.0050,0.0401}}
            ,{ 0.85, {0.0090,0.0362}, {0.0197,0.0399}, {0.0341,0.0469}, {0.0479,0.0587}, {0.0509,0.0701}, {0.0418,0.0742}, {0.0279,0.0680}, {0.0145,0.0574}}
            };

            //The tables flown 2026-12-26, for the -10's 2,200 lb torque to 130 kt; past it extrapolated. NOT YET RETUNED on the cyclic above.
            liftCoefTable[] =
            {
             {"A/S",      0,     10,     20,     30,     40,     50,     60,     70,     80,     90,    100,    110,    120,    130,    140,    150,    160,    180}
            ,{0.000, 0.0318, 0.0350, 0.0403, 0.0482, 0.0559, 0.0639, 0.0701, 0.0764, 0.0757, 0.0714, 0.0631, 0.0580, 0.0493, 0.0471, 0.0448, 0.0426, 0.0404, 0.0359}
            ,{0.850, 0.3000, 0.3306, 0.3801, 0.4546, 0.5272, 0.6024, 0.6610, 0.7209, 0.7145, 0.6735, 0.5953, 0.5474, 0.4652, 0.4441, 0.4230, 0.4019, 0.3809, 0.3387}
            ,{0.900, 0.2871, 0.3164, 0.3638, 0.4350, 0.5045, 0.5765, 0.6325, 0.6899, 0.6838, 0.6446, 0.5697, 0.5239, 0.4452, 0.4250, 0.4048, 0.3847, 0.3645, 0.3241}
            ,{0.950, 0.2649, 0.2919, 0.3357, 0.4014, 0.4655, 0.5319, 0.5836, 0.6366, 0.6309, 0.5947, 0.5257, 0.4834, 0.4108, 0.3922, 0.3735, 0.3549, 0.3363, 0.2991}
            ,{1.000, 0.2298, 0.2532, 0.2912, 0.3482, 0.4038, 0.4615, 0.5063, 0.5522, 0.5473, 0.5159, 0.4560, 0.4193, 0.3563, 0.3402, 0.3240, 0.3079, 0.2917, 0.2594}
            };
            dragCoefTable[] =
            {
             {"A/S",      0,     10,     20,     30,     40,     50,     60,     70,     80,     90,    100,    110,    120,    130,    140,    150,    160,    180}
            ,{0.000, 0.0037, 0.0019, 0.0009, 0.0006, 0.0003, 0.0002, 0.0001, 0.0001, 0.0001, 0.0001, 0.0001, 0.0001, 0.0001, 0.0001, 0.0001, 0.0001, 0.0001, 0.0001}
            ,{0.689, 0.0219, 0.0216, 0.0212, 0.0209, 0.0208, 0.0208, 0.0208, 0.0208, 0.0208, 0.0208, 0.0208, 0.0208, 0.0212, 0.0219, 0.0219, 0.0219, 0.0219, 0.0219}
            ,{0.815, 0.0273, 0.0270, 0.0265, 0.0261, 0.0260, 0.0260, 0.0260, 0.0260, 0.0260, 0.0260, 0.0260, 0.0260, 0.0264, 0.0273, 0.0273, 0.0273, 0.0273, 0.0273}
            ,{0.850, 0.0290, 0.0287, 0.0282, 0.0277, 0.0276, 0.0276, 0.0276, 0.0276, 0.0276, 0.0276, 0.0276, 0.0276, 0.0281, 0.0290, 0.0290, 0.0290, 0.0290, 0.0290}
            ,{0.900, 0.0377, 0.0373, 0.0366, 0.0360, 0.0359, 0.0359, 0.0359, 0.0359, 0.0359, 0.0359, 0.0359, 0.0359, 0.0365, 0.0377, 0.0377, 0.0377, 0.0377, 0.0377}
            ,{0.950, 0.0523, 0.0516, 0.0507, 0.0498, 0.0496, 0.0496, 0.0496, 0.0496, 0.0496, 0.0496, 0.0496, 0.0496, 0.0505, 0.0523, 0.0523, 0.0523, 0.0523, 0.0523}
            ,{1.000, 0.0755, 0.0745, 0.0732, 0.0719, 0.0717, 0.0717, 0.0717, 0.0717, 0.0717, 0.0717, 0.0717, 0.0717, 0.0730, 0.0755, 0.0755, 0.0755, 0.0755, 0.0755}
            };
            //sidefit.py, 2026-12-28: 2 deg of left bank at 0 sideslip to 100 kt, 2.7 at 120, 3 at 130, the author's 2 to 3. Positive pushes left. None in the hover, the author. NOT FLOWN.
            sideForceCorrection[] =
            {
             //{in-plane airspeed kt, share of the torque on the airframe over the radius}
             {  0, 0.00000}
            ,{ 40, -0.58480}
            ,{ 70, -0.82149}
            ,{ 90, -0.44611}
            ,{100, -0.24195}
            ,{120, -0.08468}
            ,{130, -0.00153}
            };
        };

        class SimpleRotor02 {
            type             = "tail";
            yawRate          = 45;        //deg/s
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
            //tailfit.py, 2026-12-28, tuned to yawRate above at 2,200 lb. The hover sits on 0.67 left. Zero cancels the torque on the ground. Level flight is on the
            //  targets file's pedalCurve, the user's: neutral at 80 kt, 0.25 left at 130. Full left's fall-off with speed is NOT DONE: weak at 20 kt and 80 to 100. NOT FLOWN.
            liftCoefTable[] =
            {
             {"A/S",       0,      10,      20,      30,      40,      50,      60,      70,      80,      90,     100,     110,     120,     130,     140}
            ,{-1.00, -0.2915, -0.2814, -0.2632, -0.2428, -0.2463, -0.2829, -0.3196, -0.3561, -0.4183, -0.4802, -0.5451, -0.6117, -0.6760, -0.7469, -0.7667}
            ,{ 0.00, -0.0354, -0.0833, -0.0999, -0.1052, -0.1081, -0.1102, -0.1113, -0.1041, -0.0947, -0.0777, -0.0578, -0.0268, -0.0061,  0.0266,  0.0170}
            ,{ 1.00,  0.2207,  0.1147,  0.0633,  0.0323,  0.0301,  0.0626,  0.0971,  0.1479,  0.2288,  0.3249,  0.4295,  0.5582,  0.6638,  0.8002,  0.8008}
            };
            dragCoefTable[] =
            {
             {"A/S",      0,     10,     20,     30,     40,     50,     60,     70,     80,     90,    100,    110,    120,    130,    140}
            ,{-1.00, 0.0375, 0.0354, 0.0332, 0.0334, 0.0336, 0.0344, 0.0352, 0.0360, 0.0370, 0.0379, 0.0397, 0.0406, 0.0415, 0.0418, 0.0426}
            ,{ 0.00, 0.0324, 0.0322, 0.0310, 0.0307, 0.0305, 0.0311, 0.0315, 0.0319, 0.0326, 0.0332, 0.0343, 0.0358, 0.0365, 0.0410, 0.0418}
            ,{ 1.00, 0.0295, 0.0310, 0.0306, 0.0296, 0.0285, 0.0293, 0.0300, 0.0306, 0.0312, 0.0313, 0.0320, 0.0319, 0.0328, 0.0403, 0.0412}
            };
        };
    };
