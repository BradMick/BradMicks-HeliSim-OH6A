/////////////////////////////////////////////////////////////////////////////////////////////
// Rotors - Simple //////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////
//TODO(OH6A): the Bo 105's rotors, placed on the Bo 105. The OH-6A: 4-blade main, 8.03 m
//diameter, 484 rpm; 2-blade tail rotor on the left, 3120 rpm. Pivots and hubs from fm.p3d's
//points, placed; gear ratios set from 6000 rpm engine output.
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
//  rollLiftCoef / pitchLiftCoef - the cyclic lift coefficient, independent of the
//                 collective's. This is what makes the fore/aft and left/right blades carry
//                 different lift, so the pitch and roll moments come out of real forces at
//                 real positions rather than being applied as a torque.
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
    //Gross mass the main rotor tables were fitted at - 2,200 lb. Core adjusts lift for weight from it.
    fitGrossMass = 998; //kg
    nrLimits[] = {0.98, 1.02, 1.05, 1.10};
    class SimpleRotors {
        class SimpleRotor01 {
            type             = "main";
            direction        = "ccw";
            damageRole       = "mainRotor";
            numBlades        = 4;
            pivot[]          = {-0.003, 0.886, -0.031};
            rotation[]       = {-4.50, 0.00, 0.00};  //3 deg forward of fm.p3d's vertical (NASA CR-3144), placed
            mastLength       = 0.35;      //m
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

            coneAngle        = 12.0;  //deg at full collective
            rollLiftCoef     = 0.0458;  //ratefit.py: 120 deg/s at full throw, rigid body
            pitchLiftCoef    = 0.0287;  //ratefit.py: 120 deg/s at full throw, rigid body
            gndEffValue      = 1.225;
            reacTqScalar     = 0.50;
            autoTorque       = 0.4064;    //per fpm of descent

            //Core's python/dev/sidefit.py: the target sideslip and hover bank
            sideForceCorrection[] = {
                {  0, -0.0375},
                {100, -0.0136},
                {130,  0.0000}
            };

            //rotortables.py --bc 0.003 -0.074 2.365 --cg 0.054 0.983 -0.691 --hover 2200lb:62 2550lb:76 2640lb:80
            //  --curve 0:62 10:56 20:48 30:40 40:35 50:32 60:31 70:31 80:34 90:38 100:44 110:50 120:60 130:71
            //  140:82 150:93 160:104 --mr 115. 140-160 kt extended along the chart's last slope.
            //Whole aircraft fit 2026-12-14, rigid body: front drag 0.265 kept, 130 kt trims 1.5 deg nose low.
            liftCoefTable[] = {
                        {"A/S",     0,     10,     20,     30,     40,     50,     60,     70,     80,     90,    100,    110,    120,    130,    140,    150,    160,    180}
                        ,{0.000, 0.0323, 0.0360, 0.0417, 0.0503, 0.0595, 0.0695, 0.0777, 0.0855, 0.0817, 0.0749, 0.0629, 0.0545, 0.0454, 0.0426, 0.0412, 0.0404, 0.0404, 0.0403}
                        ,{0.850, 0.3049, 0.3392, 0.3931, 0.4742, 0.5612, 0.6557, 0.7330, 0.8063, 0.7707, 0.7065, 0.5935, 0.5140, 0.4281, 0.4022, 0.3884, 0.3808, 0.3807, 0.3805}
                        ,{0.900, 0.2918, 0.3246, 0.3761, 0.4538, 0.5370, 0.6275, 0.7015, 0.7717, 0.7376, 0.6761, 0.5680, 0.4919, 0.4097, 0.3849, 0.3717, 0.3645, 0.3643, 0.3641}
                        ,{0.950, 0.2692, 0.2995, 0.3471, 0.4187, 0.4955, 0.5790, 0.6473, 0.7120, 0.6805, 0.6238, 0.5241, 0.4538, 0.3780, 0.3551, 0.3430, 0.3363, 0.3362, 0.3360}
                        ,{1.000, 0.2335, 0.2599, 0.3011, 0.3632, 0.4298, 0.5023, 0.5615, 0.6177, 0.5904, 0.5412, 0.4546, 0.3937, 0.3279, 0.3081, 0.2975, 0.2917, 0.2916, 0.2915}
                        };
            dragCoefTable[] = {
                        {"A/S",     0,     10,     20,     30,     40,     50,     60,     70,     80,     90,    100,    110,    120,    130,    140,    150,    160,    180}
                        ,{0.000, 0.0037, 0.0019, 0.0009, 0.0006, 0.0003, 0.0002, 0.0001, 0.0001, 0.0001, 0.0001, 0.0001, 0.0001, 0.0001, 0.0001, 0.0001, 0.0001, 0.0001, 0.0001}
                        ,{0.684, 0.0225, 0.0222, 0.0218, 0.0214, 0.0214, 0.0214, 0.0214, 0.0214, 0.0214, 0.0214, 0.0214, 0.0214, 0.0223, 0.0243, 0.0262, 0.0282, 0.0301, 0.0301}
                        ,{0.813, 0.0280, 0.0277, 0.0272, 0.0267, 0.0266, 0.0266, 0.0266, 0.0266, 0.0266, 0.0266, 0.0266, 0.0266, 0.0278, 0.0303, 0.0327, 0.0351, 0.0375, 0.0375}
                        ,{0.850, 0.0298, 0.0294, 0.0289, 0.0284, 0.0283, 0.0283, 0.0283, 0.0283, 0.0283, 0.0283, 0.0283, 0.0283, 0.0296, 0.0321, 0.0347, 0.0373, 0.0399, 0.0399}
                        ,{0.900, 0.0387, 0.0382, 0.0375, 0.0369, 0.0368, 0.0368, 0.0368, 0.0368, 0.0368, 0.0368, 0.0368, 0.0368, 0.0384, 0.0418, 0.0451, 0.0485, 0.0518, 0.0518}
                        ,{0.950, 0.0536, 0.0529, 0.0520, 0.0511, 0.0509, 0.0509, 0.0509, 0.0509, 0.0509, 0.0509, 0.0509, 0.0509, 0.0532, 0.0579, 0.0625, 0.0671, 0.0718, 0.0718}
                        ,{1.000, 0.0774, 0.0764, 0.0751, 0.0738, 0.0735, 0.0735, 0.0735, 0.0735, 0.0735, 0.0735, 0.0735, 0.0735, 0.0769, 0.0836, 0.0903, 0.0970, 0.1037, 0.1037}
                        };
        };

        class SimpleRotor02 {
            type             = "tail";
            direction        = "ccw";
            damageRole       = "tailRotor";
            numBlades        = 2;
            pivot[]          = {-0.850, -4.177, -0.675};
            rotation[]       = {0.00, -90.00,  0.000};
            mastLength       = -0.56;     //m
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
            rollLiftCoef     = 0.0;
            pitchLiftCoef    = 0.0;
            gndEffValue      = 1.0;
            reacTqScalar     = 0.25;
            autoTorque       = 0.0;

            //Pedal through controlMap is the table key; rows are left / mid / right. The main
            //rotor turns counter-clockwise, so left pedal carries the torque.
            controlMap[] = {
                {-1.00, -1.0000},
                {-0.75, -0.8875},
                {-0.50, -0.6250},
                {-0.25, -0.2700},
                { 0.00,  0.0000},
                { 0.25,  0.3900},
                { 0.50,  0.7000},
                { 0.75,  0.8900},
                { 1.00,  1.0000}
            };
            //-----------Pedal----0-------20------40------70------90------100-----120-----130-----140 kt
            //Lift x 1.5 x 1.2 x 0.7 x 1.1 (x 1.386) - flight tests 2026-10-27: more tail authority, then 30% less, then 10% more.
            liftCoefTable[] = {
                         {"A/S",    0,     20,     40,     70,     90,    100,    120,    130,    140}
                        ,{-1.00, -1.6144, -1.7745, -1.9156, -2.1016, -2.2129, -2.2656, -2.3660, -2.4136, -2.4602}
                        ,{ 0.00, 0.0000, 0.0000, 0.0000, 0.0000, 0.0000, 0.0000, 0.0000, 0.0000, 0.0000}
                        ,{ 1.00, 1.6144, 1.7745, 1.9156, 2.1016, 2.2129, 2.2656, 2.3660, 2.4136, 2.4602}
                        };
            //-----------Pedal----0-------20------40------70------90------100-----120-----130-----140 kt
            //Full left 0.2519 -> 0.0760 - flight test 2026-10-27: ~15% torque at full left pedal.
            dragCoefTable[] = {
                         {"A/S",    0,     20,     40,     70,     90,    100,    120,    130,    140}
                        ,{-1.00, 0.0760, 0.0760, 0.0760, 0.0760, 0.0760, 0.0760, 0.0760, 0.0760, 0.0760}
                        ,{ 0.00, 0.0273, 0.0273, 0.0273, 0.0273, 0.0273, 0.0273, 0.0273, 0.0273, 0.0273}
                        ,{ 1.00, 0.0084, 0.0084, 0.0084, 0.0084, 0.0084, 0.0084, 0.0084, 0.0084, 0.0084}
                        };
        };
    };
