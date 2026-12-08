// Opus's rhythm library: drum, bass, comp and arpeggio patterns (see opus_arrange.hpp).
// Fields: kick, snare, hat, perc, bass, comp, arp, swing, fill.
#pragma once
#include "opus_arrange.hpp"

namespace opus::groove {

inline constexpr std::string_view none = "................";

inline constexpr Groove
    // ---- Menus ------------------------------------------------------------------------------
    sunrise{"X... ..x. X... ....", "....X.......X...", "x.x.x.x.x.x.x.x.", "....c.......c...",
            "R..R ..5. R... 5.a.", "X-.. x-.. X-.. x-..", "0.1.2.3.4.3.2.1.", 0, Fill::Toms},
    dawn{"X... .... X... ....", none, "s.s.s.s.s.s.s.s.", "............k...",
         "R--- ---- 5--- a---", none, "0.1.2.3.4.3.2.1.", 0, Fill::None},
    lounge{"X... .... X... ....", none, "R... r.r. R... r.r.", "....k.......k...",
           "R...3...5...a... R...5...O...w...", "X... ..x- .... x...", none, .30f, Fill::Toms},
    parade{"X...X...X...X...", "....X.......X...", "x.x.x.x.x.x.x.x.", "....c.......c...",
           "R.r.O.r.R.r.5.ra", "X-..x-..X-..x-..", "0.1.2.3.4.3.2.1.", 0, Fill::Toms},
    musicBox{none, none, none, "............k...", "R--- ---- ---- ----", none,
             "0.2.4.2.1.3.5.3.", 0, Fill::None},

    // ---- Candy Nebula -----------------------------------------------------------------------
    candyPop{"X... ..x. X... ..x.", "....X.......X...", "x.X.x.X.x.X.x.X.", "....c.......c...",
             "R.O. r.O. R.O. r.5a", "..x- ..x- ..x- ..x-", "0.2.1.3.2.4.3.5.", 0, Fill::Toms},
    candyFunk{"X..x ..x. ..X. .x..", "....X..o .o..X..o", "x.x.x.x.x.x.x.xo", none,
              "R..r ..O. .R.. O.a.", "..x. ..x. .x.. ..x.", none, .12f, Fill::Toms},
    candyFour{"X...X...X...X...", "....X.......X...", "..o...o...o...o.", "....c.......c...",
              "R.O. ..O. R.O. ..Oa", "X-.. x-.. X-.. x-..", "0.1.2.3.4.3.2.1.", 0, Fill::Lift},
    sweetAlarm{"X... .... X... ....", none, none, "T... .... T... t.t.",
               "R--- ---- R--- ----", none, "0.4.0.4.0.4.0.4.", 0, Fill::Roll},
    volley{"X..x ..x. X..x ..x.", "....X.......X...", "x.x.x.x.x.x.x.x.", "....c.......c..c",
           "R.O. r.O. R.O. r.5a", "..x. ..x. ..x. ..x.", none, 0, Fill::Toms},
    spiral{"X...X...X...X...", "....X.......X...", "x.x.x.x.x.x.x.x.", "....c.......c...",
           "R.r. O.r. R.r. O.ra", none, "0123456776543210", 0, Fill::Lift},
    jam{"X... .... X.x. ....", ".... .... X... ....", "x.x.x.x.x.x.x.x.", ".... .... C... ....",
        none, "X... .... x... ....", none, 0, Fill::Break},
    pinball{"X...X...X...X...", "....X.......X...", "xxXx xxXx xxXx xxXx", "..b. ..b. .b.. ..b.",
            "R.O. R.O. R.O. R.Oa", "x..x ..x. ..x. .x..", "0123456776543210", 0, Fill::Toms},

    // ---- Cloud Concert ----------------------------------------------------------------------
    stratus{"X... ..x. X... ....", "....X.......X...", "x.x.x.x.x.x.x.x.", none,
            "R..R ..5. R... 5.a.", "X-.. x-.. X-.. x-..", "0.1.2.3.4.3.2.1.", .10f, Fill::Toms},
    cumulus{"X..x ..x. ..X. .x..", "....X..o .o..X...", "x.x.x.x.x.x.x.x.", "............c...",
            "R..R ..O. r..R .Oa.", "..x. ..x. ..x. .x..", none, .18f, Fill::Toms},
    serenade{"X... .... X... ....", "....x.......x...", "x.x.x.x.x.x.x.x.", none,
             "R--- ---- 5--- a---", "X--- x--- X--- x---", "0.1.2.3.4.5.6.7.", 0, Fill::Lift},
    soar{"X...X...X...X...", "....X.......X...", "..x...x...x...x.", "....c.......c...",
         "R.r. O.r. R.r. 5.ra", "X-.. x-.. X-.. x-..", "0.1.2.3.4.3.2.1.", 0, Fill::Toms},
    baton{"X... .... X... ....", none, none, "T... .... .... t.T.",
          "R--- ---- R--- ----", none, "0-0-0-0-0-0-0-0-", 0, Fill::Roll},
    overture{"X... .... X... ....", "....x.......x...", none, "T... .... T... t.t.",
             "R--- 5--- R--- 5---", "X--- ---- X--- ----", "0.1.2.3.4.3.2.1.", 0, Fill::Roll},
    pianoRoll{"X...X...X...X...", "....X.......X...", "x.x.x.x.x.x.x.x.", none,
              "R.R. R.R. R.R. R.Ra", "X... .... X... ....", "0123432101234321", 0, Fill::Toms},
    offbeat{"X..x ..x. ..x. .x..", "....X.......X...", "..x...x...x...x.", "..c. .... ..c. ....",
            "R..R ..O. ..R. .5.a", "..X. ..X. ..X. ..X.", none, .08f, Fill::Break},
    crescendo{"X...X...X...X...", "....X.......X...", "x.x.x.x.x.x.x.x.", none,
              "R.R. R.R. R.R. R.R.", "X... .... X... ....", "0123012301230123", 0, Fill::Roll},
    ovation{"X... .... X... ....", "....X.......X...", "x.x.x.x.x.x.x.x.", "..c. ..c. c... c..c",
            "R... 5... R... 5.a.", "X-.. x-.. X-.. x-..", none, 0, Fill::Toms},

    // ---- Crystal Palace ---------------------------------------------------------------------
    prism{"X...X...X...X...", "....X.......X...", "..o...o...o...o.", none,
          "R.OR .OR. OR.O R.Oa", none, "0123432101234321", 0, Fill::Lift},
    march{"X... .... X... ....", "....X..o ....X.oo", "x.x.x.x.x.x.x.x.", "T... .... .... ....",
          "R... R... 5... R.a.", "X... x... X... x...", none, 0, Fill::Roll},
    throne{"X...X...X...X...", "....X.......X...", "x.x.x.x.x.x.x.x.", "....c.......c...",
           "R.r. O.r. R.r. 5.ra", "X-.. x-.. X-.. x-..", "0.1.2.3.4.3.2.1.", 0, Fill::Toms},
    majesty{"X... .... X... ....", none, none, "T... T... t... T.t.",
            "R--- ---- ---- ----", "X--- ---- ---- ----", "4... .... 4... ....", 0, Fill::Roll},
    mirror{"X...X...X...X...", "....X.......X...", "x.x.x.x.x.x.x.x.", none,
           "R.O. R.O. R.O. R.Oa", "X..x ..x. ..x. .x..", none, 0, Fill::Toms},
    clone{"X..x .... X.x. ....", "....X.......X..o", "x.xx x.xx x.xx x.xx", none,
          "R..R ..R. R..R ..Oa", none, none, 0, Fill::Toms},
    hall{"X... .... ...x ....", ".... .... X... ....", "x... x... x... x...", none,
         "R--- ---- R--- a---", none, "0.2.4.2.1.3.5.3.", 0, Fill::Lift},
    prismCross{"X...X...X...X...", "....X.......X...", "xxXx xxXx xxXx xxXx", "....c.......c...",
               "R.OR .OR. OR.O R.Oa", "X..x ..x. ..x. .x..", "0123456776543210", 0, Fill::Toms};

}  // namespace opus::groove
