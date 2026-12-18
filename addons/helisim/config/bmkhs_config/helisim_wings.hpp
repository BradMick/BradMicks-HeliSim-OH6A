/////////////////////////////////////////////////////////////////////////////////////////////
// Wings ////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////
//Written by fm_generateAeroSurfacePoints.py from fm.p3d - re-running replaces the panels, facings and placement only.
//Placement: turn 0 pitch 0.000 roll 0.000 yaw 0.000 forward 0.050 down -2.470 right 0.000
//The AH-6J's tail, from ah6j.p3d (2026-12-17): stabilizer halves on top of the fin with end plates. Flown 2026-12-18.
//
//  name             - "leftWing", "rightWing", "horizontalStabilizer", "stabilator",
//                     "verticalFin", "leftVerticalFin" or "rightVerticalFin"; a split surface has a word
//                     after the name, here "verticalFinUpper", "horizontalStabilizerLeft", "leftVerticalFinUpper".
//  facing           - the way the lift acts.
//  numElements      - strips each quad is cut into along its span.
//  airfoil          - section name.
//  chordLinePos     - chord fraction from the leading edge the force acts at.
//  panels[]         - quads, corners {right, forward, up} m.
//  heliSimStabTable - stabilator incidence deg; rows collective 0..1, columns 30-180 kt.

    class Wings {
        //Fin split so each half scales alone. Core drops every surface whose name starts with verticalFin when the
        //fin or the boom is lost (fn_wingUpdate.sqf).
        class Wing02 {
            name           = "verticalFinUpper";
            facing         = "right";
            numElements    = 4;
            airfoil        = "NACA 0012";   //symmetric fin, the user 2026-12-14 (the generator writes 4418)
            chordLinePos   = 0.25;
            //Scale: area, CR-3144 Table II-1 (PDF p34) 0.328 m2 over fm.p3d's 0.391, x short-span lift AR / (AR + 2) at its
            //aspect ratio 4.35, an estimate. Cuts its drag and top lift too. Flown 2026-12-15 17:05.
            //ah6j.p3d's upper fin is 0.336 m2; the scale is kept as set.
            dynPressureRatio = 0.575;
            panels[] = {
                 {{ 0.000,-4.025, 2.970},{ 0.000,-3.570, 1.990},{ 0.000,-3.960, 1.990},{ 0.000,-4.320, 2.970}}
            };
        };
        class Wing03 {
            name           = "verticalFinLower";
            facing         = "right";
            numElements    = 4;
            airfoil        = "NACA 0012";   //symmetric fin, the user 2026-12-14 (the generator writes 4418)
            chordLinePos   = 0.25;
            //Scale: as the upper fin's, 0.139 m2 over 0.158, aspect ratio 2.67. Flown 2026-12-15 17:05.
            dynPressureRatio = 0.505;
            panels[] = {
                 {{ 0.000,-3.630, 1.760},{ 0.000,-3.890, 1.060},{ 0.000,-4.010, 1.060},{ 0.000,-3.960, 1.760}}
            };
        };
        class Wing04 {
            name           = "horizontalStabilizerLeft";
            facing         = "down";
            numElements    = 4;
            airfoil        = "NACA 4418";   //cambered, the user 2026-12-17; facing down, the camber pushes the tail down
            chordLinePos   = 0.25;
            //Scale: AR / (AR + 2) for the whole stabilizer, 5.4 ft span (MD 530F Plus RFM fig 1-1) over the two halves'
            //0.777 m2, AR 3.49; real area taken as ah6j.p3d's, none found. An estimate. Flown 2026-12-18.
            dynPressureRatio = 0.635;
            panels[] = {
                 {{ 0.000,-4.025, 2.969},{-0.840,-4.150, 2.969},{-0.840,-4.550, 2.969},{ 0.000,-4.550, 2.969}}
            };
        };
        class Wing05 {
            name           = "horizontalStabilizerRight";
            facing         = "down";
            numElements    = 4;
            airfoil        = "NACA 4418";   //cambered, the user 2026-12-17; facing down, the camber pushes the tail down
            chordLinePos   = 0.25;
            dynPressureRatio = 0.635;       //as the left half's
            panels[] = {
                 {{ 0.840,-4.150, 2.969},{ 0.000,-4.025, 2.969},{ 0.000,-4.550, 2.969},{ 0.840,-4.550, 2.969}}
            };
        };
        class Wing06 {
            name           = "leftVerticalFinUpper";
            facing         = "left";
            numElements    = 4;
            airfoil        = "NACA 0012";   //symmetric fin, the user 2026-12-14
            chordLinePos   = 0.25;
            //Scale: AR / (AR + 2) on ah6j.p3d's plate, 0.141 m span over 0.032 m2, AR 0.62. An estimate. Flown 2026-12-18.
            dynPressureRatio = 0.237;
            panels[] = {
                 {{-0.840,-4.150, 2.969},{-0.840,-4.291, 3.110},{-0.840,-4.470, 3.110},{-0.840,-4.425, 2.969}}
            };
        };
        class Wing07 {
            name           = "leftVerticalFinLower";
            facing         = "left";
            numElements    = 4;
            airfoil        = "NACA 0012";   //symmetric fin, the user 2026-12-14
            chordLinePos   = 0.25;
            //Scale: AR / (AR + 2) on ah6j.p3d's plate, 0.359 m span over 0.078 m2, AR 1.65. An estimate. Flown 2026-12-18.
            dynPressureRatio = 0.452;
            panels[] = {
                 {{-0.840,-4.150, 2.610},{-0.840,-4.150, 2.969},{-0.840,-4.425, 2.969},{-0.840,-4.310, 2.610}}
            };
        };
        class Wing08 {
            name           = "rightVerticalFinUpper";
            facing         = "right";
            numElements    = 4;
            airfoil        = "NACA 0012";   //symmetric fin, the user 2026-12-14
            chordLinePos   = 0.25;
            dynPressureRatio = 0.237;       //as the left upper plate's
            panels[] = {
                 {{ 0.840,-4.291, 3.110},{ 0.840,-4.150, 2.969},{ 0.840,-4.425, 2.969},{ 0.840,-4.470, 3.110}}
            };
        };
        class Wing09 {
            name           = "rightVerticalFinLower";
            facing         = "right";
            numElements    = 4;
            airfoil        = "NACA 0012";   //symmetric fin, the user 2026-12-14
            chordLinePos   = 0.25;
            dynPressureRatio = 0.452;       //as the left lower plate's
            panels[] = {
                 {{ 0.840,-4.150, 2.969},{ 0.840,-4.150, 2.610},{ 0.840,-4.310, 2.610},{ 0.840,-4.425, 2.969}}
            };
        };
    };
