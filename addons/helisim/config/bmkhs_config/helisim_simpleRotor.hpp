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
            //ratefit.py, --wings-level-from 40, 2026-12-26: full stick turns it 75 deg/s in pitch and roll, no SAS, the same at every speed, 0 to 130 kt;
            //  140 takes 130's. NOT FLOWN on these tables. Needs Core's damping of 2026-12-15 20:54.
            pitchLiftCoefTable[] =
            {
             {"A/S",      0,     20,     40,     70,     90,    100,    120,    130,    140}
            ,{-1.00, 0.0460, 0.0504, 0.0546, 0.0790, 0.0922, 0.0908, 0.0682, 0.0734, 0.0734}
            ,{ 0.00, 0.0460, 0.0504, 0.0546, 0.0790, 0.0922, 0.0908, 0.0682, 0.0734, 0.0734}
            ,{ 1.00, 0.0460, 0.0504, 0.0546, 0.0790, 0.0922, 0.0908, 0.0682, 0.0734, 0.0734}
            };
            rollLiftCoefTable[] =
            {
             {"A/S",      0,     20,     40,     70,     90,    100,    120,    130,    140}
            ,{-1.00, 0.0264, 0.0267, 0.0290, 0.0382, 0.0490, 0.0553, 0.0610, 0.0636, 0.0636}
            ,{ 0.00, 0.0264, 0.0267, 0.0290, 0.0382, 0.0490, 0.0553, 0.0610, 0.0636, 0.0636}
            ,{ 1.00, 0.0264, 0.0267, 0.0290, 0.0382, 0.0490, 0.0553, 0.0610, 0.0636, 0.0636}
            };

            //rotortables.py, --wings-level-from 40 --extra-cols 140 150 160 180, 2026-12-26: the -10's 2,200 lb torque, 0 to 130 kt; past it the columns are
            //  extrapolated, not fitted. NOT FLOWN.
            liftCoefTable[] =
            {
             {"A/S",      0,     10,     20,     30,     40,     50,     60,     70,     80,     90,    100,    110,    120,    130,    140,    150,    160,    180}
            ,{0.000, 0.0318, 0.0351, 0.0404, 0.0482, 0.0567, 0.0653, 0.0727, 0.0808, 0.0819, 0.0820, 0.0785, 0.0769, 0.0637, 0.0629, 0.0621, 0.0613, 0.0604, 0.0588}
            ,{0.850, 0.3000, 0.3309, 0.3812, 0.4550, 0.5351, 0.6162, 0.6862, 0.7626, 0.7728, 0.7733, 0.7403, 0.7254, 0.6010, 0.5933, 0.5856, 0.5779, 0.5702, 0.5547}
            ,{0.900, 0.2871, 0.3167, 0.3648, 0.4355, 0.5121, 0.5897, 0.6567, 0.7298, 0.7396, 0.7401, 0.7084, 0.6942, 0.5752, 0.5678, 0.5604, 0.5530, 0.5457, 0.5309}
            ,{0.950, 0.2649, 0.2922, 0.3366, 0.4018, 0.4725, 0.5441, 0.6059, 0.6734, 0.6824, 0.6828, 0.6537, 0.6405, 0.5307, 0.5239, 0.5171, 0.5103, 0.5035, 0.4898}
            ,{1.000, 0.2298, 0.2535, 0.2920, 0.3485, 0.4099, 0.4720, 0.5256, 0.5842, 0.5920, 0.5924, 0.5670, 0.5556, 0.4604, 0.4545, 0.4486, 0.4427, 0.4368, 0.4249}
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
            ,{1.000, 0.0756, 0.0746, 0.0733, 0.0720, 0.0718, 0.0718, 0.0718, 0.0718, 0.0718, 0.0718, 0.0718, 0.0718, 0.0730, 0.0756, 0.0756, 0.0756, 0.0756, 0.0756}
            };
            //sidefit.py, --wings-level-from 40, 2026-12-26. Negative: pushes right. NOT FLOWN.
            sideForceCorrection[] =
            {
             //{in-plane airspeed kt, fraction of thrust}
             {  0, -0.01461}
            ,{100, -0.01458}
            ,{130, -0.01182}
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
            //tailfit.py, --wings-level-from 40, 2026-12-26, at 2,200 lb: an OGE hover at 2,640 lb sits on 0.90 left, 10% remaining, the user's; at 2,200 lb 0.65 left
            //  holds it, and the stop turns it 84 deg/s against the torque. Zero cancels the torque on the ground. Level flight, ball centered from 40 kt, on the targets file's pedalCurve, the user's: neutral at
            //  80 kt, 0.25 left at 130. NOT FLOWN.
            liftCoefTable[] =
            {
             {"A/S",       0,      10,      20,      30,      40,      50,      60,      70,      80,      90,     100,     110,     120,     130,     140}
            ,{-1.00, -0.3027, -0.3065, -0.2944, -0.2682, -0.4463, -0.3292, -0.4337, -0.4647, -0.5671, -0.6611, -0.7590, -0.7937, -0.9728, -1.1479, -1.2779}
            ,{ 0.00, -0.0354, -0.0612, -0.0818, -0.0984, -0.2329, -0.2093, -0.2351, -0.2473, -0.2802, -0.2987, -0.3098, -0.2970, -0.3469, -0.3847, -0.4135}
            ,{ 1.00,  0.2320,  0.1840,  0.1308,  0.0714, -0.0194, -0.0895, -0.0365, -0.0299,  0.0067,  0.0637,  0.1393,  0.1997,  0.2790,  0.3784,  0.4508}
            };
            dragCoefTable[] =
            {
             {"A/S",      0,     10,     20,     30,     40,     50,     60,     70,     80,     90,    100,    110,    120,    130,    140}
            ,{-1.00, 0.0376, 0.0363, 0.0351, 0.0341, 0.0380, 0.0352, 0.0372, 0.0377, 0.0390, 0.0401, 0.0423, 0.0421, 0.0436, 0.0451, 0.0461}
            ,{ 0.00, 0.0324, 0.0321, 0.0312, 0.0308, 0.0332, 0.0330, 0.0337, 0.0343, 0.0352, 0.0357, 0.0370, 0.0379, 0.0384, 0.0387, 0.0390}
            ,{ 1.00, 0.0298, 0.0312, 0.0307, 0.0300, 0.0297, 0.0309, 0.0307, 0.0313, 0.0319, 0.0320, 0.0329, 0.0343, 0.0343, 0.0342, 0.0342}
            };
        };
    };
