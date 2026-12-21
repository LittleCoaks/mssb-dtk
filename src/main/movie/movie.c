#include "main/movie/movie.h"
#include "Dolphin/PPCArch.h"
#include <string.h>

u16 lbl_801101C0[0x80] = {
    0, 2, 8, 18, 32, 50, 73, 99, 130, 164, 203, 245,
    292, 343, 398, 457, 520, 587, 658, 733, 812, 895, 983, 1074,
    1170, 1269, 1373, 1481, 1592, 1708, 1828, 1952, 2080, 2212, 2348, 2488,
    2632, 2781, 2933, 3090, 3250, 3415, 3583, 3756, 3933, 4114, 4298, 4487,
    4680, 4877, 5079, 5284, 5493, 5706, 5924, 6145, 6371, 6600, 6834, 7072,
    7313, 7559, 7809, 8063, 8321, 8583, 8849, 9119, 9394, 9672, 9954, 10241,
    10531, 10826, 11125, 11427, 11734, 12045, 12360, 12679, 13002, 13329, 13660, 13995,
    14335, 14678, 15025, 15377, 15732, 16092, 16456, 16823, 17195, 17571, 17951, 18335,
    18723, 19115, 19511, 19911, 20316, 20724, 21136, 21553, 21974, 22398, 22827, 23260,
    23696, 24137, 24582, 25031, 25484, 25941, 26402, 26868, 27337, 27810, 28288, 28769,
    29255, 29744, 30238, 30736, 31238, 31744, 32254, 32768,
};

#define CLAMP_FOUR(v) v, v, v, v
#define CLAMP_16(v) CLAMP_FOUR(v), CLAMP_FOUR(v), CLAMP_FOUR(v), CLAMP_FOUR(v)
#define CLAMP_64(v) CLAMP_16(v), CLAMP_16(v), CLAMP_16(v), CLAMP_16(v)

MovieColorTable lbl_801102C0 = {
    {
        182, 186, 191, 195, 200, 205, 209, 214, 219, 223, 228, 233, 237, 242,
        247, 251, 256, 261, 265, 270, 275, 279, 284, 289, 293, 298, 303, 307,
        312, 317, 321, 326, 330, 335, 340, 344, 349, 354, 358, 363, 368, 372,
        377, 382, 386, 391, 396, 400, 405, 410, 414, 419, 424, 428, 433, 438,
        442, 447, 452, 456, 461, 466, 470, 475, 479, 484, 489, 493, 498, 503,
        507, 512, 517, 521, 526, 531, 535, 540, 545, 549, 554, 559, 563, 568,
        573, 577, 582, 587, 591, 596, 601, 605, 610, 615, 619, 624, 628, 633,
        638, 642, 647, 652, 656, 661, 666, 670, 675, 680, 684, 689, 694, 698,
        703, 708, 712, 717, 722, 726, 731, 736, 740, 745, 750, 754, 759, 764,
        768, 773, 777, 782, 787, 791, 796, 801, 805, 810, 815, 819, 824, 829,
        833, 838, 843, 847, 852, 857, 861, 866, 871, 875, 880, 885, 889, 894,
        899, 903, 908, 912, 917, 922, 926, 931, 936, 940, 945, 950, 954, 959,
        964, 968, 973, 978, 982, 987, 992, 996, 1001, 1006, 1010, 1015, 1020, 1024,
        1029, 1034, 1038, 1043, 1048, 1052, 1057, 1061, 1066, 1071, 1075, 1080, 1085, 1089,
        1094, 1099, 1103, 1108, 1113, 1117, 1122, 1127, 1131, 1136, 1141, 1145, 1150, 1155,
        1159, 1164, 1169, 1173, 1178, 1183, 1187, 1192, 1197, 1201, 1206, 1210, 1215, 1220,
        1224, 1229, 1234, 1238, 1243, 1248, 1252, 1257, 1262, 1266, 1271, 1276, 1280, 1285,
        1290, 1294, 1299, 1304, 1308, 1313, 1318, 1322, 1327, 1332, 1336, 1341, 1346, 1350,
        1355, 1359, 1364, 1369,
    },
    {
        -817, -811, -804, -798, -792, -785, -779, -772, -766, -760, -753, -747, -741, -734,
        -728, -721, -715, -709, -702, -696, -689, -683, -677, -670, -664, -658, -651, -645,
        -638, -632, -626, -619, -613, -606, -600, -594, -587, -581, -575, -568, -562, -555,
        -549, -543, -536, -530, -523, -517, -511, -504, -498, -492, -485, -479, -472, -466,
        -460, -453, -447, -440, -434, -428, -421, -415, -409, -402, -396, -389, -383, -377,
        -370, -364, -358, -351, -345, -338, -332, -326, -319, -313, -306, -300, -294, -287,
        -281, -275, -268, -262, -255, -249, -243, -236, -230, -223, -217, -211, -204, -198,
        -192, -185, -179, -172, -166, -160, -153, -147, -140, -134, -128, -121, -115, -109,
        -102, -96, -89, -83, -77, -70, -64, -57, -51, -45, -38, -32, -26, -19,
        -13, -6, 0, 6, 13, 19, 26, 32, 38, 45, 51, 57, 64, 70,
        77, 83, 89, 96, 102, 109, 115, 121, 128, 134, 140, 147, 153, 160,
        166, 172, 179, 185, 192, 198, 204, 211, 217, 223, 230, 236, 243, 249,
        255, 262, 268, 275, 281, 287, 294, 300, 306, 313, 319, 326, 332, 338,
        345, 351, 358, 364, 370, 377, 383, 389, 396, 402, 409, 415, 421, 428,
        434, 440, 447, 453, 460, 466, 472, 479, 485, 492, 498, 504, 511, 517,
        523, 530, 536, 543, 549, 555, 562, 568, 575, 581, 587, 594, 600, 606,
        613, 619, 626, 632, 638, 645, 651, 658, 664, 670, 677, 683, 689, 696,
        702, 709, 715, 721, 728, 734, 741, 747, 753, 760, 766, 772, 779, 785,
        792, 798, 804, 811,
    },
    {
        416, 413, 410, 407, 403, 400, 397, 393, 390, 387, 384, 380, 377, 374,
        371, 367, 364, 361, 358, 354, 351, 348, 345, 341, 338, 335, 332, 328,
        325, 322, 319, 315, 312, 309, 306, 302, 299, 296, 293, 289, 286, 283,
        280, 276, 273, 270, 267, 263, 260, 257, 254, 250, 247, 244, 241, 237,
        234, 231, 228, 224, 221, 218, 215, 211, 208, 205, 202, 198, 195, 192,
        189, 185, 182, 179, 176, 172, 169, 166, 163, 159, 156, 153, 150, 146,
        143, 140, 137, 133, 130, 127, 124, 120, 117, 114, 111, 107, 104, 101,
        98, 94, 91, 88, 85, 81, 78, 75, 72, 68, 65, 62, 59, 55,
        52, 49, 46, 42, 39, 36, 33, 29, 26, 23, 20, 16, 13, 10,
        7, 3, 0, -3, -7, -10, -13, -16, -20, -23, -26, -29, -33, -36,
        -39, -42, -46, -49, -52, -55, -59, -62, -65, -68, -72, -75, -78, -81,
        -85, -88, -91, -94, -98, -101, -104, -107, -111, -114, -117, -120, -124, -127,
        -130, -133, -137, -140, -143, -146, -150, -153, -156, -159, -163, -166, -169, -172,
        -176, -179, -182, -185, -189, -192, -195, -198, -202, -205, -208, -211, -215, -218,
        -221, -224, -228, -231, -234, -237, -241, -244, -247, -250, -254, -257, -260, -263,
        -267, -270, -273, -276, -280, -283, -286, -289, -293, -296, -299, -302, -306, -309,
        -312, -315, -319, -322, -325, -328, -332, -335, -338, -341, -345, -348, -351, -354,
        -358, -361, -364, -367, -371, -374, -377, -380, -384, -387, -390, -393, -397, -400,
        -403, -407, -410, -413,
    },
    {
        200, 199, 197, 196, 194, 192, 191, 189, 188, 186, 185, 183, 181, 180,
        178, 177, 175, 174, 172, 170, 169, 167, 166, 164, 163, 161, 160, 158,
        156, 155, 153, 152, 150, 149, 147, 145, 144, 142, 141, 139, 138, 136,
        135, 133, 131, 130, 128, 127, 125, 124, 122, 120, 119, 117, 116, 114,
        113, 111, 109, 108, 106, 105, 103, 102, 100, 99, 97, 95, 94, 92,
        91, 89, 88, 86, 84, 83, 81, 80, 78, 77, 75, 74, 72, 70,
        69, 67, 66, 64, 63, 61, 59, 58, 56, 55, 53, 52, 50, 48,
        47, 45, 44, 42, 41, 39, 38, 36, 34, 33, 31, 30, 28, 27,
        25, 23, 22, 20, 19, 17, 16, 14, 13, 11, 9, 8, 6, 5,
        3, 2, 0, -2, -3, -5, -6, -8, -9, -11, -13, -14, -16, -17,
        -19, -20, -22, -23, -25, -27, -28, -30, -31, -33, -34, -36, -38, -39,
        -41, -42, -44, -45, -47, -48, -50, -52, -53, -55, -56, -58, -59, -61,
        -63, -64, -66, -67, -69, -70, -72, -74, -75, -77, -78, -80, -81, -83,
        -84, -86, -88, -89, -91, -92, -94, -95, -97, -99, -100, -102, -103, -105,
        -106, -108, -109, -111, -113, -114, -116, -117, -119, -120, -122, -124, -125, -127,
        -128, -130, -131, -133, -135, -136, -138, -139, -141, -142, -144, -145, -147, -149,
        -150, -152, -153, -155, -156, -158, -160, -161, -163, -164, -166, -167, -169, -170,
        -172, -174, -175, -177, -178, -180, -181, -183, -185, -186, -188, -189, -191, -192,
        -194, -196, -197, -199,
    },
    {
        -1033, -1025, -1017, -1009, -1001, -993, -985, -977, -969, -961, -952, -944, -936, -928,
        -920, -912, -904, -896, -888, -880, -872, -864, -856, -848, -839, -831, -823, -815,
        -807, -799, -791, -783, -775, -767, -759, -751, -743, -735, -726, -718, -710, -702,
        -694, -686, -678, -670, -662, -654, -646, -638, -630, -622, -613, -605, -597, -589,
        -581, -573, -565, -557, -549, -541, -533, -525, -517, -509, -500, -492, -484, -476,
        -468, -460, -452, -444, -436, -428, -420, -412, -404, -396, -387, -379, -371, -363,
        -355, -347, -339, -331, -323, -315, -307, -299, -291, -283, -274, -266, -258, -250,
        -242, -234, -226, -218, -210, -202, -194, -186, -178, -170, -161, -153, -145, -137,
        -129, -121, -113, -105, -97, -89, -81, -73, -65, -57, -48, -40, -32, -24,
        -16, -8, 0, 8, 16, 24, 32, 40, 48, 57, 65, 73, 81, 89,
        97, 105, 113, 121, 129, 137, 145, 153, 161, 170, 178, 186, 194, 202,
        210, 218, 226, 234, 242, 250, 258, 266, 274, 283, 291, 299, 307, 315,
        323, 331, 339, 347, 355, 363, 371, 379, 387, 396, 404, 412, 420, 428,
        436, 444, 452, 460, 468, 476, 484, 492, 500, 509, 517, 525, 533, 541,
        549, 557, 565, 573, 581, 589, 597, 605, 613, 622, 630, 638, 646, 654,
        662, 670, 678, 686, 694, 702, 710, 718, 726, 735, 743, 751, 759, 767,
        775, 783, 791, 799, 807, 815, 823, 831, 839, 848, 856, 864, 872, 880,
        888, 896, 904, 912, 920, 928, 936, 944, 952, 961, 969, 977, 985, 993,
        1001, 1009, 1017, 1025,
    },
    {
        CLAMP_64(0), CLAMP_64(0), CLAMP_64(0), CLAMP_64(0), 0, 0,
        CLAMP_FOUR(1), CLAMP_FOUR(2), CLAMP_FOUR(3), CLAMP_FOUR(4), CLAMP_FOUR(5),
        CLAMP_FOUR(6), CLAMP_FOUR(7), CLAMP_FOUR(8), CLAMP_FOUR(9), CLAMP_FOUR(10),
        CLAMP_FOUR(11), CLAMP_FOUR(12), CLAMP_FOUR(13), CLAMP_FOUR(14), CLAMP_FOUR(15),
        CLAMP_FOUR(16), CLAMP_FOUR(17), CLAMP_FOUR(18), CLAMP_FOUR(19), CLAMP_FOUR(20),
        CLAMP_FOUR(21), CLAMP_FOUR(22), CLAMP_FOUR(23), CLAMP_FOUR(24), CLAMP_FOUR(25),
        CLAMP_FOUR(26), CLAMP_FOUR(27), CLAMP_FOUR(28), CLAMP_FOUR(29), CLAMP_FOUR(30),
        CLAMP_FOUR(31), CLAMP_FOUR(32), CLAMP_FOUR(33), CLAMP_FOUR(34), CLAMP_FOUR(35),
        CLAMP_FOUR(36), CLAMP_FOUR(37), CLAMP_FOUR(38), CLAMP_FOUR(39), CLAMP_FOUR(40),
        CLAMP_FOUR(41), CLAMP_FOUR(42), CLAMP_FOUR(43), CLAMP_FOUR(44), CLAMP_FOUR(45),
        CLAMP_FOUR(46), CLAMP_FOUR(47), CLAMP_FOUR(48), CLAMP_FOUR(49), CLAMP_FOUR(50),
        CLAMP_FOUR(51), CLAMP_FOUR(52), CLAMP_FOUR(53), CLAMP_FOUR(54), CLAMP_FOUR(55),
        CLAMP_FOUR(56), CLAMP_FOUR(57), CLAMP_FOUR(58), CLAMP_FOUR(59), CLAMP_FOUR(60),
        CLAMP_FOUR(61), CLAMP_FOUR(62), CLAMP_FOUR(63), CLAMP_FOUR(64), CLAMP_FOUR(65),
        CLAMP_FOUR(66), CLAMP_FOUR(67), CLAMP_FOUR(68), CLAMP_FOUR(69), CLAMP_FOUR(70),
        CLAMP_FOUR(71), CLAMP_FOUR(72), CLAMP_FOUR(73), CLAMP_FOUR(74), CLAMP_FOUR(75),
        CLAMP_FOUR(76), CLAMP_FOUR(77), CLAMP_FOUR(78), CLAMP_FOUR(79), CLAMP_FOUR(80),
        CLAMP_FOUR(81), CLAMP_FOUR(82), CLAMP_FOUR(83), CLAMP_FOUR(84), CLAMP_FOUR(85),
        CLAMP_FOUR(86), CLAMP_FOUR(87), CLAMP_FOUR(88), CLAMP_FOUR(89), CLAMP_FOUR(90),
        CLAMP_FOUR(91), CLAMP_FOUR(92), CLAMP_FOUR(93), CLAMP_FOUR(94), CLAMP_FOUR(95),
        CLAMP_FOUR(96), CLAMP_FOUR(97), CLAMP_FOUR(98), CLAMP_FOUR(99), CLAMP_FOUR(100),
        CLAMP_FOUR(101), CLAMP_FOUR(102), CLAMP_FOUR(103), CLAMP_FOUR(104), CLAMP_FOUR(105),
        CLAMP_FOUR(106), CLAMP_FOUR(107), CLAMP_FOUR(108), CLAMP_FOUR(109), CLAMP_FOUR(110),
        CLAMP_FOUR(111), CLAMP_FOUR(112), CLAMP_FOUR(113), CLAMP_FOUR(114), CLAMP_FOUR(115),
        CLAMP_FOUR(116), CLAMP_FOUR(117), CLAMP_FOUR(118), CLAMP_FOUR(119), CLAMP_FOUR(120),
        CLAMP_FOUR(121), CLAMP_FOUR(122), CLAMP_FOUR(123), CLAMP_FOUR(124), CLAMP_FOUR(125),
        CLAMP_FOUR(126), CLAMP_FOUR(127), CLAMP_FOUR(128), CLAMP_FOUR(129), CLAMP_FOUR(130),
        CLAMP_FOUR(131), CLAMP_FOUR(132), CLAMP_FOUR(133), CLAMP_FOUR(134), CLAMP_FOUR(135),
        CLAMP_FOUR(136), CLAMP_FOUR(137), CLAMP_FOUR(138), CLAMP_FOUR(139), CLAMP_FOUR(140),
        CLAMP_FOUR(141), CLAMP_FOUR(142), CLAMP_FOUR(143), CLAMP_FOUR(144), CLAMP_FOUR(145),
        CLAMP_FOUR(146), CLAMP_FOUR(147), CLAMP_FOUR(148), CLAMP_FOUR(149), CLAMP_FOUR(150),
        CLAMP_FOUR(151), CLAMP_FOUR(152), CLAMP_FOUR(153), CLAMP_FOUR(154), CLAMP_FOUR(155),
        CLAMP_FOUR(156), CLAMP_FOUR(157), CLAMP_FOUR(158), CLAMP_FOUR(159), CLAMP_FOUR(160),
        CLAMP_FOUR(161), CLAMP_FOUR(162), CLAMP_FOUR(163), CLAMP_FOUR(164), CLAMP_FOUR(165),
        CLAMP_FOUR(166), CLAMP_FOUR(167), CLAMP_FOUR(168), CLAMP_FOUR(169), CLAMP_FOUR(170),
        CLAMP_FOUR(171), CLAMP_FOUR(172), CLAMP_FOUR(173), CLAMP_FOUR(174), CLAMP_FOUR(175),
        CLAMP_FOUR(176), CLAMP_FOUR(177), CLAMP_FOUR(178), CLAMP_FOUR(179), CLAMP_FOUR(180),
        CLAMP_FOUR(181), CLAMP_FOUR(182), CLAMP_FOUR(183), CLAMP_FOUR(184), CLAMP_FOUR(185),
        CLAMP_FOUR(186), CLAMP_FOUR(187), CLAMP_FOUR(188), CLAMP_FOUR(189), CLAMP_FOUR(190),
        CLAMP_FOUR(191), CLAMP_FOUR(192), CLAMP_FOUR(193), CLAMP_FOUR(194), CLAMP_FOUR(195),
        CLAMP_FOUR(196), CLAMP_FOUR(197), CLAMP_FOUR(198), CLAMP_FOUR(199), CLAMP_FOUR(200),
        CLAMP_FOUR(201), CLAMP_FOUR(202), CLAMP_FOUR(203), CLAMP_FOUR(204), CLAMP_FOUR(205),
        CLAMP_FOUR(206), CLAMP_FOUR(207), CLAMP_FOUR(208), CLAMP_FOUR(209), CLAMP_FOUR(210),
        CLAMP_FOUR(211), CLAMP_FOUR(212), CLAMP_FOUR(213), CLAMP_FOUR(214), CLAMP_FOUR(215),
        CLAMP_FOUR(216), CLAMP_FOUR(217), CLAMP_FOUR(218), CLAMP_FOUR(219), CLAMP_FOUR(220),
        CLAMP_FOUR(221), CLAMP_FOUR(222), CLAMP_FOUR(223), CLAMP_FOUR(224), CLAMP_FOUR(225),
        CLAMP_FOUR(226), CLAMP_FOUR(227), CLAMP_FOUR(228), CLAMP_FOUR(229), CLAMP_FOUR(230),
        CLAMP_FOUR(231), CLAMP_FOUR(232), CLAMP_FOUR(233), CLAMP_FOUR(234), CLAMP_FOUR(235),
        CLAMP_FOUR(236), CLAMP_FOUR(237), CLAMP_FOUR(238), CLAMP_FOUR(239), CLAMP_FOUR(240),
        CLAMP_FOUR(241), CLAMP_FOUR(242), CLAMP_FOUR(243), CLAMP_FOUR(244), CLAMP_FOUR(245),
        CLAMP_FOUR(246), CLAMP_FOUR(247), CLAMP_FOUR(248), CLAMP_FOUR(249), CLAMP_FOUR(250),
        CLAMP_FOUR(251), CLAMP_FOUR(252), CLAMP_FOUR(253), CLAMP_FOUR(254),
        CLAMP_64(255), CLAMP_64(255), CLAMP_64(255), CLAMP_64(255), 255, 255, 255, 255, 255, 255,
    },
};

#undef CLAMP_64
#undef CLAMP_16
#undef CLAMP_FOUR

u8 lbl_801112C0[32] = {
    GX_QUADS, 0, 4,
    0, 0, 0,
    1, 1, 0,
    2, 1, 1,
    3, 0, 1,
};

DrawCallbackNode lbl_801112E0[2] = {
    { 0, fn_800ADD70 },
    { 0, fn_800ADD70 },
};

#define ALIGN32(x) (((x) + 31) & ~31)

static inline void pauseMovie(MovieDecoder* self) {
    if (self->flags & 1) {
        self->flags = 2;
        self->startTime = OSGetTime();
    }
}

static inline void resumeMovie(MovieDecoder* self, u8 flag) {
    if (self == NULL) {
        return;
    }
    if (self->flags == 0 || self->flags == 4) {
        self->mode = flag;
        OSSendMessage(&movieMessageQueue, (OSMessage)1, OS_MESSAGE_NOBLOCK);
    } else if (self->flags & 2) {
        self->flags = 1;
        self->elapsed += OSGetTime() - self->startTime;
    }
}

u32 fn_800AD490(MovieDecoder* player) {
    u8 flags;
    s8 error;

    if (player == NULL) {
        return 0xC0000000;
    }
    flags = player->flags;
    if (flags & 4) {
        return 4;
    }
    error = (s8)lbl_803C6CF8.driveStatus;
    switch (error) {
    case 0:
        break;
    case -1:
        return 0xA0000000;
    default:
        return error | 0x80000000;
    }
    if (flags & 2) {
        return flags & 0x12;
    }
    if (flags & 1) {
        return 1;
    }
    return 0;
}

void fn_800AD070(void) {
    MovieDecoder* movie;
    u32 status;
    u8 i;
    OSTime ticks;
    MovieSlot* slot;

    if (!lbl_803CC17F) {
        return;
    }
    movie = lbl_803CC170;
    if (movie == NULL) {
        return;
    }
    if (!(movie->mode & 1) && !(movie->flags & 0x10) && (s8)lbl_803C6CF8.driveStatus == 5) {
        pauseMovie(movie);
        movie->flags |= 0x10;
    }
    status = fn_800AD490(movie);
    if (status == 0x12 || status == 0x80000003) {
        resumeMovie(movie, movie->mode);
    }
    if (movie->flags & 1) {
        if (movie->flags & 8) {
            for (i = 0; i < 6; i++) {
                if (movie->planes[i].active != 1) {
                    goto draw;
                }
            }
            if (movie->mode & 1) {
                movie->audioPosition = 0;
            } else {
                movie->elapsed = OSGetTime();
            }
            movie->flags = 1;
        }
        ticks = OSGetTime() - movie->elapsed;
        if (movie->mode & 1) {
            movie->currentFrame = (movie->audioPosition * 1000000 / (movie->sampleRate * 4) +
                                   OSTicksToMicroseconds(ticks)) / movie->frameInterval;
        } else {
            movie->currentFrame = OSTicksToMicroseconds(ticks) / movie->frameInterval;
        }
        for (i = 0, slot = movie->planes; i < 6; i++, slot++) {
            if (slot->active == 1 && movie->currentFrame == slot->frame) {
                u16 width;
                u16 height;
                u8* image;

                slot->active = 2;
                width = movie->video.width;
                height = movie->video.height;
                movie->textureIndex ^= 1;
                image = movie->textures[movie->textureIndex];
                yuv2rgbConverters[movie->format](slot->data, (u32*)image, width, height);
                GXInitTexObj(&lbl_803C78A4, image, width, height, lbl_803CBAD8[movie->format],
                             GX_CLAMP, GX_CLAMP, GX_FALSE);
                lbl_803CC182 = 1;
            }
        }
    }

draw:
    if (lbl_803CC182) {
        if (lbl_803CC190 != NULL) {
            lbl_803CC190(movie->currentFrame);
        } else {
            addDrawCallback(0, &lbl_801112E0[lbl_803CC198]);
            lbl_803CC198 ^= 1;
        }
    }
}

void fn_800AD500(MovieDecoder* player, u8* data) {
    u32 blocks;
    u32 pixels;
    u32 texSize;
    u16 width;
    u16 height;
    u8 a;
    u8 b;
    u32 blockSize;
    u32 sample;
    u32 frameSize;
    s32 i;

    width = player->video.width;
    height = player->video.height;
    a = player->video.hSampling;
    b = player->video.vSampling;
    blocks = lbl_803CBAE4 * ((ALIGN32(player->audioCapacity) + lbl_803CBAE4 - 1) / lbl_803CBAE4);
    pixels = width * height;
    blockSize = blocks * 0x1C;
    texSize = pixels << (player->format + 1);

    HVQM4SetBuffer(&player->video, (HVQM4Work*)data);
    player->textures[0] = data + ALIGN32(HVQM4BuffSize(&player->video));
    player->textures[1] = player->textures[0] + ALIGN32(texSize);
    memset(player->textures[0], 0, ALIGN32(texSize) * 2);
    GXInitTexObj(&lbl_803C78A4, player->textures[0], width, height, lbl_803CBAD8[player->format], GX_CLAMP, GX_CLAMP,
                 GX_FALSE);
    player->textureIndex = 0;
    player->videoData = player->textures[1] + ALIGN32(texSize);
    player->audioData = player->videoData + ALIGN32(player->videoCapacity);
    memset(player->audioData, 0, blockSize);
    sample = a * b;
    player->audio[0].ringStart = player->audio[1].ringStart =
        (s16*)(player->audioStart = player->audioData + ALIGN32(player->audioCapacity));
    player->audioRead = player->audioWrite = player->audioStart;
    player->audio[0].ringEnd = player->audio[1].ringEnd =
        (s16*)(player->audioEnd = player->planes[0].data = player->audioStart + blockSize);
    frameSize = ALIGN32(pixels * (sample + 2) / sample);
    for (i = 1; i < 6; i++) {
        player->planes[i].data = player->planes[i - 1].data + frameSize;
    }
}

u32 fn_800AD6BC(MovieDecoder* player) {
    u32 audio;
    u32 blocks;
    u32 pixels;
    u32 size;
    u32 sample;

    sample = player->video.hSampling * player->video.vSampling;
    pixels = player->video.width * player->video.height;
    audio = ALIGN32(player->audioCapacity);
    size = lbl_803CBAE4;
    blocks = size * ((audio + size - 1) / size);

    size = player->videoCapacity;
    size = ALIGN32(size);
    size += ALIGN32(pixels << (player->format + 1)) * 2;
    size += audio;
    size += blocks * 0x1C;
    size += ALIGN32(pixels * (sample + 2) / sample) * 6;
    size += ALIGN32(HVQM4BuffSize(&player->video));
    return size;
}

BOOL fn_800AD780(MovieDecoder* player) {
    u32 status = fn_800AD490(player);

    if (status == 0) {
        return TRUE;
    }
    if (status == 4 && lbl_803CC170 == NULL) {
        return TRUE;
    }
    return FALSE;
}

void fn_800AD830(MovieDecoder* player) {
    if (!fn_800AD780(player)) {
        OSSendMessage(&movieMessageQueue, (OSMessage)2, OS_MESSAGE_NOBLOCK);
    }
}

void fn_800AD914(MovieDecoder* self) {
    pauseMovie(self);
}

void fn_800AD95C(MovieDecoder* self, u8 flag) {
    resumeMovie(self, flag);
}

void fn_800AD9F4(MovieDecoder* player) {
    if (player != NULL) {
        if (player->flags & 3) {
            if (!fn_800AD780(player)) {
                OSSendMessage(&movieMessageQueue, (OSMessage)2, OS_MESSAGE_NOBLOCK);
            }
        }
        OSSendMessage(&movieMessageQueue, (OSMessage)3, OS_MESSAGE_NOBLOCK);
    }
}

BOOL fn_800ADAFC(void) {
    return lbl_803CC17D;
}

BOOL fn_800ADB04(AssetLoadInstructions* source, MovieDecoder* player, u8 format, u8 stream) {
    s32 i;

    if (fn_800ADAFC()) {
        return FALSE;
    }
    lbl_803CC181 = stream;
    lbl_803CC170 = player;
    player->source = source;
    lbl_803CC1A4 = source->compressedSize;
    if (lbl_803CC181 != 0) {
        lbl_803CC1AC = lbl_803CC1A4;
        if (lbl_803C7A00.block != NULL) {
            freeMemoryBlock(lbl_803C7A00.block);
        }
    }
    for (i = 0; i < 6; i++) {
        lbl_803CC170->planePtrs[i] = &lbl_803CC170->planes[i];
    }
    lbl_803CC170->format = format;
    if (lbl_803CC17E == 0) {
        OSResumeThread(&lbl_802FB220);
    }
    OSSendMessage(&movieMessageQueue, (OSMessage)0, OS_MESSAGE_NOBLOCK);
    return TRUE;
}

void fn_800ADBFC(void) {
    if (lbl_803CC17F != 0) {
        lbl_803CC17C = TRUE;
        OSSendMessage(&movieMessageQueue, (OSMessage)4, OS_MESSAGE_NOBLOCK);
    }
}

u8 lbl_802FC8A0[0x2000];
u8 lbl_802FB8A0[0x1000] ATTRIBUTE_ALIGN(32);
OSMessageQueue movieMessageQueue;
OSMessage lbl_802FB850[8];
OSThread lbl_802FB538;
OSThread lbl_802FB220;
Mtx44 lbl_802FB1E0;
u8 lbl_802F93E0[2][0xF00] ATTRIBUTE_ALIGN(32);
s16 lbl_802F93C0[12] ATTRIBUTE_ALIGN(32);
s16 lbl_802F93A0[12] ATTRIBUTE_ALIGN(32);

static s16* movieQuadBuffer(u32 index) {
    return index ? lbl_802F93A0 : lbl_802F93C0;
}

static u8 (*movieAudioBuffers(void))[0xF00] {
    return lbl_802F93E0;
}

static f32 (*movieProjection(void))[4] {
    return lbl_802FB1E0;
}

static OSThread* movieDecodeThread(void) {
    return &lbl_802FB220;
}

static OSThread* movieControlThread(void) {
    return &lbl_802FB538;
}

static OSMessage* movieMessages(void) {
    return lbl_802FB850;
}

void fn_800ADC40(u8* buffer, u32 size) {
    if (lbl_803CC17F != 0) {
        return;
    }
    lbl_803CC174 = buffer;
    lbl_803CC178 = size;
    if (AIGetDSPSampleRate() == 1) {
        lbl_803CBAE2 = 0xF0;
        lbl_803CBAE4 = 0x3C0;
    } else {
        lbl_803CBAE2 = 0xA0;
        lbl_803CBAE4 = 0x280;
    }
    HVQM4InitDecoder();
    lbl_803CC170 = NULL;
    lbl_803CC17C = 0;
    lbl_803CC190 = NULL;
    lbl_803CC180 = 0;
    lbl_803CC18C = AIRegisterDMACallback(fn_800AE5B8);
    C_MTXOrtho(movieProjection(), lbl_803CCEEC, lbl_803CCEF0, lbl_803CCEEC, lbl_803CCEF4,
               lbl_803CCEF8, lbl_803CCEFC);
    OSInitMessageQueue(&movieMessageQueue, movieMessages(), 8);
    OSCreateThread(movieControlThread(), fn_800AE8B8, NULL, lbl_802FB8A0 + sizeof(lbl_802FB8A0),
                   sizeof(lbl_802FB8A0), 0x14, OS_THREAD_ATTR_DETACH);
    OSCreateThread(movieDecodeThread(), MovDecodeThread, NULL, lbl_802FC8A0 + sizeof(lbl_802FC8A0),
                   sizeof(lbl_802FC8A0), 0x1F, OS_THREAD_ATTR_DETACH);
    OSResumeThread(movieControlThread());
    OSResumeThread(movieDecodeThread());
    lbl_803CC17F = 1;
}

void fn_800ADD70(void) {
    f32 proj[7];
    Mtx mtx;
    MovieDecoder* player;
    s16* verts;

    player = lbl_803CC170;
    if (player != NULL) {
        GXGetProjectionv(proj);
        GXSetProjection(movieProjection(), GX_ORTHOGRAPHIC);
        GXInvalidateTexAll();
        GXLoadTexObj(&lbl_803C78A4, GX_TEXMAP0);
        GXInvalidateVtxCache();
        GXClearVtxDesc();
        GXSetVtxDesc(GX_VA_POS, GX_INDEX8);
        GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
        GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_S16, 0);
        GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_U8, 0);
        lbl_803CC194 ^= 1;
        verts = lbl_803CBB00[lbl_803CC194];
        verts[0] = verts[9] = player->left;
        verts[1] = verts[4] = player->top;
        verts[3] = verts[6] = player->left + player->width - 1;
        verts[7] = verts[10] = player->top + player->height - 1;
        verts[2] = verts[5] = verts[8] = verts[11] = lbl_803CC184;
        DCFlushRange(verts, 0x18);
        GXSetArray(GX_VA_POS, verts, 6);
        GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_REG, GX_SRC_REG, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
        GXSetNumChans(1);
        GXSetNumTexGens(1);
        GXSetNumTevStages(1);
        GXSetChanMatColor(GX_COLOR0A0, lbl_803CCEE8);
        GXSetTevOp(GX_TEVSTAGE0, GX_REPLACE);
        GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
        PSMTXIdentity(mtx);
        GXLoadPosMtxImm(mtx, GX_PNMTX0);
        GXSetCurrentMtx(GX_PNMTX0);
        GXCallDisplayList(lbl_801112C0, 0x20);
        GXSetProjectionv(proj);
    }
}

/* A 4x4 RGBA8 tile stores the alpha and red pairs 32 bytes before green and blue. */
void YUV2RGB(u8* y, u32* dst, s32 width, s32 height) {
    MovieColorTable* table = &lbl_801102C0;
    u32* row;
    u8* bottom;
    u8* u;
    u8* v;
    s32 remaining;
    u8 offset;
    s32 red;
    s32 green;
    s32 blue;
    s32 left;
    s32 right;
    u8 cu;
    u8 cv;

    if (y == NULL) {
        OSReport(lbl_800E7B50);
        for (;;) {
        }
    }
    if (dst == NULL) {
        OSReport(lbl_800E7B74);
        for (;;) {
        }
    }
    u = y + width * height;
    v = u + (width >> 1) * (height >> 1);
    bottom = y + width;
    remaining = width;
    do {
        offset = 0;
        row = dst;
        do {
            dst = row;
            do {
                cu = *u++;
                cv = *v++;
                red = table->redV[cv];
                green = table->greenV[cv] + table->greenU[cu];
                blue = table->blueU[cu];
                left = table->y[y[0]];
                right = table->y[y[1]];
                dst[offset] = 0xFF00FF00 | (table->clamp[left + red] << 16) | table->clamp[right + red];
                dst[offset + 8] = ((u32)table->clamp[left + green] << 24) | (table->clamp[left + blue] << 16) |
                         (table->clamp[right + green] << 8) | table->clamp[right + blue];
                left = table->y[bottom[0]];
                right = table->y[bottom[1]];
                dst[offset + 2] = 0xFF00FF00 | (table->clamp[left + red] << 16) | table->clamp[right + red];
                dst[offset + 10] = ((u32)table->clamp[left + green] << 24) | (table->clamp[left + blue] << 16) |
                         (table->clamp[right + green] << 8) | table->clamp[right + blue];
                y += 2;
                bottom += 2;
                cu = *u++;
                cv = *v++;
                red = table->redV[cv];
                green = table->greenV[cv] + table->greenU[cu];
                blue = table->blueU[cu];
                left = table->y[y[0]];
                right = table->y[y[1]];
                dst[offset + 1] = 0xFF00FF00 | (table->clamp[left + red] << 16) | table->clamp[right + red];
                dst[offset + 9] = ((u32)table->clamp[left + green] << 24) | (table->clamp[left + blue] << 16) |
                         (table->clamp[right + green] << 8) | table->clamp[right + blue];
                left = table->y[bottom[0]];
                right = table->y[bottom[1]];
                dst[offset + 3] = 0xFF00FF00 | (table->clamp[left + red] << 16) | table->clamp[right + red];
                dst[offset + 11] = ((u32)table->clamp[left + green] << 24) | (table->clamp[left + blue] << 16) |
                         (table->clamp[right + green] << 8) | table->clamp[right + blue];
                y += 2;
                bottom += 2;
                if (offset == 4) {
                    register u32* line = dst;
                    asm { dcbf 0, line }
                    line = dst + 8;
                    asm { dcbf 0, line }
                }
                dst += 16;
            } while ((remaining -= 4) > 0);
            offset += 4;
            y = bottom;
            bottom += width;
            remaining = width;
        } while (offset <= 4);
    } while ((height -= 4) > 0);
    PPCSync();
}

void YUV2RGB_(u8* y, u32* dst, s32 width, s32 height) {
    MovieColorTable* table = &lbl_801102C0;
    u32* row;
    u8* bottom;
    u8* u;
    u8* v;
    s32 remaining;
    u8 offset;
    s32 red;
    s32 green;
    s32 blue;
    s32 left;
    s32 right;
    u8 cu;
    u8 cv;

    if (y == NULL) {
        OSReport(lbl_800E7B50);
        for (;;) {
        }
    }
    if (dst == NULL) {
        OSReport(lbl_800E7B74);
        for (;;) {
        }
    }
    u = y + width * height;
    v = u + (width >> 1) * (height >> 1);
    bottom = y + width;
    remaining = width;
    do {
        offset = 0;
        row = dst;
        do {
            dst = row;
            do {
                cu = *u++;
                cv = *v++;
                red = table->redV[cv];
                green = table->greenV[cv] + table->greenU[cu];
                blue = table->blueU[cu];
                left = table->y[y[0]];
                right = table->y[y[1]];
                dst[offset] = ((((table->clamp[left + red] & 0xF8) << 8) | ((table->clamp[left + green] & 0xFC) << 3) |
                    ((table->clamp[left + blue] & 0xF8) >> 3)) << 16) |
                    (((table->clamp[right + red] & 0xF8) << 8) | ((table->clamp[right + green] & 0xFC) << 3) |
                    ((table->clamp[right + blue] & 0xF8) >> 3));
                left = table->y[bottom[0]];
                right = table->y[bottom[1]];
                dst[offset + 2] = ((((table->clamp[left + red] & 0xF8) << 8) | ((table->clamp[left + green] & 0xFC) << 3) |
                    ((table->clamp[left + blue] & 0xF8) >> 3)) << 16) |
                    (((table->clamp[right + red] & 0xF8) << 8) | ((table->clamp[right + green] & 0xFC) << 3) |
                    ((table->clamp[right + blue] & 0xF8) >> 3));
                y += 2;
                bottom += 2;
                cu = *u++;
                cv = *v++;
                red = table->redV[cv];
                green = table->greenV[cv] + table->greenU[cu];
                blue = table->blueU[cu];
                left = table->y[y[0]];
                right = table->y[y[1]];
                dst[offset + 1] = ((((table->clamp[left + red] & 0xF8) << 8) | ((table->clamp[left + green] & 0xFC) << 3) |
                    ((table->clamp[left + blue] & 0xF8) >> 3)) << 16) |
                    (((table->clamp[right + red] & 0xF8) << 8) | ((table->clamp[right + green] & 0xFC) << 3) |
                    ((table->clamp[right + blue] & 0xF8) >> 3));
                left = table->y[bottom[0]];
                right = table->y[bottom[1]];
                dst[offset + 3] = ((((table->clamp[left + red] & 0xF8) << 8) | ((table->clamp[left + green] & 0xFC) << 3) |
                    ((table->clamp[left + blue] & 0xF8) >> 3)) << 16) |
                    (((table->clamp[right + red] & 0xF8) << 8) | ((table->clamp[right + green] & 0xFC) << 3) |
                    ((table->clamp[right + blue] & 0xF8) >> 3));
                y += 2;
                bottom += 2;
                if (offset == 4) {
                    register u32* line = dst;
                    asm { dcbf 0, line }
                }
                dst += 8;
            } while ((remaining -= 4) > 0);
            offset += 4;
            y = bottom;
            bottom += width;
            remaining = width;
        } while (offset <= 4);
    } while ((height -= 4) > 0);
    PPCSync();
}
static inline void mixAudio(s16* out) {
    u8 volume = lbl_803CBAE0;
    u8 flags;
    MovieDecoder* player = lbl_803CC170;
    u32 size = lbl_803CBAE4;
    s16 sample;
    u32 i;
    u8* src;
    s16* dst;
    u32 offset;

    if (player != NULL && ((flags = player->flags) & 1) && !(flags & 8) && (player->mode & 1)) {
        src = player->audioRead;
        if (src >= player->audioWrite || (src + size <= player->audioWrite && !(flags & 2))) {
            dst = out;
            offset = 0;
            for (i = 0; i < size / 2; i++) {
                if (src + offset > player->audioEnd) {
                    src = player->audioStart - offset;
                }
                sample = *(s16*)(src + offset);
                offset += 2;
                *dst += (s16)((sample & 0x8000) + (((sample * lbl_801101C0[volume & 0x7F]) >> 15) & 0x7FFF));
                dst++;
            }
            player->audioRead += size;
            player->audioPosition += size;
            player->elapsed = OSGetTime();
            if (player->audioRead >= player->audioEnd) {
                player->audioRead = player->audioStart + (player->audioRead - player->audioEnd);
            }
        }
    }
}

void fn_800AE5B8(void) {
    s16* buf;
    s16* dma;
    BOOL enabled;

    lbl_803CC18C();
    lbl_803CC188 ^= 1;
    buf = (s16*)movieAudioBuffers()[lbl_803CC188];
    dma = OSPhysicalToCached(AIGetDMAStartAddr());
    if (dma != NULL) {
        enabled = OSEnableInterrupts();
        DCInvalidateRange(dma, lbl_803CBAE4);
        mixAudio(dma);
        DCFlushRange(dma, lbl_803CBAE4);
        OSRestoreInterrupts(enabled);
    } else {
        AIInitDMA((u32)buf, lbl_803CBAE4);
        enabled = OSEnableInterrupts();
        memset(buf, 0, lbl_803CBAE4);
        mixAudio(buf);
        DCFlushRange(buf, lbl_803CBAE4);
        OSRestoreInterrupts(enabled);
    }
}

static inline void resetMoviePosition(MovieDecoder* movie) {
    movie->audioPosition = 0;
    movie->elapsed = 0;
    movie->timedFrames = 0;
    movie->decodeMicros = 0;
    movie->audioPackets = 0;
    movie->videoPackets = 0;
    movie->framePosition = 0;
    movie->blockIndex = 0;
    movie->audioRead = movie->audioWrite = movie->audioStart;
}

static inline BOOL startMovieBlock(MovieDecoder* movie, BOOL rewind) {
    BOOL enabled;

    if (rewind && !fn_800AF9B4(movie, 0x44)) {
        return FALSE;
    }
    if (!fn_800AF9B4(&movie->frameHeader, sizeof(movie->frameHeader))) {
        OSPanic(lbl_803CCF00, 0x355, lbl_800E7B98);
        return FALSE;
    }
    if ((movie->mode & 1) && movie->audioMode == 0xFF) {
        movie->mode &= ~1;
    }
    enabled = OSDisableInterrupts();
    resetMoviePosition(movie);
    movie->flags = 9;
    lbl_803CC180 = 0;
    OSRestoreInterrupts(enabled);
    return TRUE;
}

void* fn_800AE8B8(void* argument) {
    MovieDecoder* movie;
    OSMessage message;
    s32 i;

    for (;;) {
        OSReceiveMessage(&movieMessageQueue, &message, OS_MESSAGE_BLOCK);
        movie = lbl_803CC170;
        switch ((s32)message) {
        case 0:
            if (!MovStreamThread(movie)) {
                OSSendMessage(&movieMessageQueue, NULL, OS_MESSAGE_BLOCK);
            } else {
                lbl_803CC17D = 1;
            }
            break;
        case 1:
            startMovieBlock(movie, FALSE);
            break;
        case 2:
            movie->flags = 4;
            while (movie->decoding) {
                OSSleepThread(&g_Graphic.retraceQueue);
            }
            if (!lbl_803CC181) {
                fn_800A6C80();
                while (lbl_803C6CF8.cancel.bytes[1] != 1) {
                }
            }
            for (i = 0; i < 6; i++) {
                movie->planes[i].active = 0;
            }
            resetMoviePosition(movie);
            lbl_803CC170 = NULL;
            if (lbl_803CC181) {
                fn_800AFBF0();
            }
            break;
        case 3:
            lbl_803CC182 = 0;
            lbl_803CC17D = 0;
            break;
        case 4:
            lbl_803CC182 = 0;
            AIRegisterDMACallback(lbl_803CC18C);
            lbl_803CC18C = NULL;
            while (lbl_803CC17E) {
                OSSleepThread(&g_Graphic.retraceQueue);
            }
            lbl_803CC17F = 0;
            return NULL;
        }
    }
}

BOOL MovStreamThread(MovieDecoder* movie) {
    const char* messages = lbl_800E7B50;
    u32 i;

    lbl_803CC1A0 = 0;
    fn_800A6E24(movie->source, lbl_803CC174, lbl_803CC178);
    if (lbl_803CC181 != 0) {
        initMovieStream(-1, 0x10000);
        lbl_803CC174 = lbl_803C7A00.block;
        lbl_803CC178 = lbl_803C7A00.size;
    }
    if (!fn_800AF9B4(movie, 0x44)) {
        OSPanic(lbl_803CCF00, 0x2ED, messages + 0x74);
        return FALSE;
    }
    if (strncmp(messages + 0xA0, movie->signature, strlen(messages + 0xA0)) != 0) {
        for (i = 0; i != 0x44; ++i) {
        }
        OSPanic(lbl_803CCF00, 0x300, messages + 0xAC);
        return FALSE;
    }
    movie->audioMode = 0xFF;
    if (movie->sampleRate != 0) {
        if (movie->sampleRate == 48042) {
            if (AIGetDSPSampleRate() != 1) {
                OSPanic(lbl_803CCF00, 0x30B, messages + 0xDC);
                return FALSE;
            }
            movie->audioMode = 1;
        } else if (movie->sampleRate == 32028) {
            if (AIGetDSPSampleRate() != 0) {
                OSPanic(lbl_803CCF00, 0x313, messages + 0xDC);
                return FALSE;
            }
            movie->audioMode = 0;
        } else {
            OSPanic(lbl_803CCF00, 0x31A, messages + 0xDC);
            return FALSE;
        }
    }
    HVQM4InitSeqObj(&movie->video, movie->videoHeader);
    if (HVQM4BuffSize(&movie->video) == 0) {
        OSPanic(lbl_803CCF00, 0x324, messages + 0x11C);
        return FALSE;
    }
    movie->width = movie->video.width;
    movie->height = movie->video.height;
    movie->top = (480 - movie->height) >> 1;
    movie->left = (640 - movie->width) >> 1;
    return TRUE;
}

BOOL fn_800AED24(void) {
    return lbl_803CC19C == 0;
}

static inline void updateMovieClock(MovieDecoder* movie) {
    if (movie->mode & 1) {
        movie->currentFrame = (movie->audioPosition * 1000000 / (movie->sampleRate * 4) +
                               OSTicksToMicroseconds(OSGetTime() - movie->elapsed)) / movie->frameInterval;
    } else {
        movie->currentFrame = OSTicksToMicroseconds(OSGetTime() - movie->elapsed) / movie->frameInterval;
    }
}

void* MovDecodeThread(void* arg) {
    MovieDecoder* movie;
    s32 i;

    OSSuspendThread(movieDecodeThread());
    lbl_803CC17E = 1;
    for (;;) {
        if (lbl_803CC17C) {
            break;
        }
        if ((movie = lbl_803CC170) == NULL || !(movie->flags & 1)) {
            continue;
        }
        movie->decoding = 1;
        lbl_803CC19C = fn_800AF1A8(movie);
        switch (lbl_803CC19C) {
        case 1:
            break;
        case 2:
            OSPanic(lbl_803CCF00, 0x27D, lbl_800E7B98);
            movie->flags = 4;
            movie->decoding = 0;
            break;
        case 3:
            if (movie->mode & 2) {
                do {
                    updateMovieClock(movie);
                    if (lbl_803CC17C) {
                        goto exitThread;
                    }
                } while (movie->currentFrame < movie->frameCount);
                for (i = 0; i < 6; i++) {
                    movie->planes[i].active = 0;
                }
                lbl_803CC1A0 = 0;
                if (!lbl_803CC181) {
                    fn_800A6E24(movie->source, lbl_803CC174, lbl_803CC178);
                } else {
                    primeMovieBuffer();
                    lbl_803CC174 = lbl_803C7A00.block;
                }
                if (!startMovieBlock(movie, TRUE)) {
                    movie->flags = 4;
                    lbl_803CC170 = NULL;
                }
            } else {
                do {
                    updateMovieClock(movie);
                    if (lbl_803CC17C) {
                        goto exitThread;
                    }
                } while (movie->currentFrame < movie->frameCount);
                lbl_803CC170 = NULL;
                movie->flags = 4;
            }
            break;
        }
        movie->decoding = 0;
    }

exitThread:
    lbl_803CC17E = 0;
    return NULL;
}

s32 fn_800AF1A8(MovieDecoder* movie) {
    u32 size;
    u32 frameOffset;
    u32 count;
    s32 type;
    s32 mode;
    OSTime start;
    u8* next;

    switch (lbl_803CC180) {
    case 0:
        if (movie->videoPackets == movie->frameHeader.frames && movie->audioPackets == movie->frameHeader.samples) {
            movie->framePosition += movie->frameHeader.frames;
            movie->blockIndex++;
            if (movie->blockIndex < movie->blockCount) {
                if (movie->flags == 4) {
                    return 0;
                }
                if (*lbl_803CBAF8[lbl_803CC181] < sizeof(movie->frameHeader)) {
                    movie->framePosition -= movie->frameHeader.frames;
                    movie->blockIndex--;
                    return 2;
                }
                if (!fn_800AF9B4(&movie->frameHeader, sizeof(movie->frameHeader))) {
                    return 2;
                }
                if (movie->flags == 4) {
                    return 0;
                }
                movie->audioPackets = 0;
                movie->videoPackets = 0;
            } else {
                return 3;
            }
        }
        lbl_803CC180++;
        /* fall through */
    case 1:
        if (*lbl_803CBAF8[lbl_803CC181] < sizeof(movie->packet)) {
            return 1;
        }
        if (!fn_800AF9B4(&movie->packet, sizeof(movie->packet))) {
            return 2;
        }
        if (movie->flags == 4) {
            return 0;
        }
        lbl_803CC180++;
        /* fall through */
    case 2:
        size = movie->packet.size;
        type = movie->packet.type;
        mode = movie->packet.mode;
        if (*lbl_803CBAF8[lbl_803CC181] < size) {
            return 1;
        }
        switch (type) {
        case 1:
            if (movie->flags == 4) {
                return 0;
            }
            if (!fn_800AF9B4(movie->videoData, 4)) {
                return 2;
            }
            frameOffset = *(u32*)movie->videoData;
            if (movie->flags == 4) {
                return 0;
            }
            if (!fn_800AF9B4(movie->videoData, size - 4)) {
                return 2;
            }
            if (movie->flags == 4) {
                return 0;
            }
            for (;;) {
                start = OSGetTime();
                if (movie->flags == 4) {
                    return 0;
                }
                switch (fn_800AF5FC(movie, mode, frameOffset)) {
                case 0:
                    if (movie->flags == 4) {
                        return 0;
                    }
                    movie->decodeMicros += OSTicksToMicroseconds(OSGetTime() - start);
                    movie->timedFrames++;
                    break;
                case 1:
                    return 1;
                case 2:
                    continue;
                case 3:
                    break;
                }
                break;
            }
            movie->videoPackets++;
            break;
        case 0:
            if (movie->flags == 4) {
                return 0;
            }
            if (!fn_800AF9B4(movie->audioData, 4)) {
                return 2;
            }
            count = *(u32*)movie->audioData;
            if (movie->flags == 4) {
                return 0;
            }
            if (!fn_800AF9B4(movie->audioData, size - 4)) {
                return 2;
            }
            if (movie->flags == 4) {
                return 0;
            }
            next = movie->audioWrite + count * 4;
            do {
                if (next >= movie->audioEnd) {
                    next -= movie->audioEnd - movie->audioRead;
                }
            } while (movie->audioWrite < movie->audioRead && next >= movie->audioRead);
            if (movie->flags == 4) {
                return 0;
            }
            fn_800DFDD4(movie->audioData, (s16*)movie->audioWrite, movie->channels, mode, count, movie->audio);
            next = (u8*)movie->audio[movie->channels - 1].dst;
            if (movie->flags == 4) {
                return 0;
            }
            movie->audioWrite = next;
            movie->audioPackets++;
            break;
        default:
            return 2;
        }
        break;
    }
    lbl_803CC180 = 0;
    return 0;
}

static inline u32 moviePlaybackFrame(MovieDecoder* movie) {
    u32 frame;

    if (movie->mode & 1) {
        frame = movie->audioPosition ?
            movie->audioPosition * 1000000 / (movie->sampleRate * 4) / movie->frameInterval : 0;
    } else {
        frame = movie->elapsed ? OSTicksToMicroseconds(OSGetTime() - movie->elapsed) / movie->frameInterval : 0;
    }
    return frame;
}

s32 fn_800AF5FC(MovieDecoder* movie, s32 frameType, u32 frameOffset) {
    u32 average;
    u32 current;
    u32 margin;
    u8 i;
    u8 found;
    MovieSlot* spare;

    if (movie->timedFrames != 0) {
        average = movie->decodeMicros / movie->timedFrames / movie->frameInterval;
    } else {
        average = 0;
    }
    current = moviePlaybackFrame(movie);
    margin = current != 0 ? average + 1 : 0;
    switch (frameType) {
    case 0x10:
    case 0x20:
        found = 0;
        for (i = 2; i < 6; i++) {
            if (movie->planePtrs[i]->active != 1 || current > movie->planePtrs[i]->frame) {
                spare = movie->planePtrs[i];
                movie->planePtrs[i] = movie->planePtrs[0];
                movie->planePtrs[0] = movie->planePtrs[1];
                movie->planePtrs[1] = spare;
                found = 1;
                break;
            }
        }
        if (!found) {
            return 2;
        }
        movie->planePtrs[1]->active = 0;
        if (current + margin > frameOffset + movie->framePosition) {
            return 3;
        }
        if ((u32)frameType == 0x10) {
            HVQM4DecodeIpic(&movie->video, movie->videoData, movie->planePtrs[1]->data);
        } else {
            if (!movie->planePtrs[0]->active) {
                return 3;
            }
            HVQM4DecodePpic(&movie->video, movie->videoData, movie->planePtrs[1]->data, movie->planePtrs[0]->data);
        }
        movie->planePtrs[1]->frame = frameOffset + movie->framePosition;
        if (movie->flags == 4) {
            return 0;
        }
        movie->planePtrs[1]->active = 1;
        break;
    case 0x30:
        if (!movie->planePtrs[0]->active) {
            return 3;
        }
        if (!movie->planePtrs[1]->active) {
            return 3;
        }
        if (current + margin > frameOffset + movie->framePosition) {
            return 3;
        }
        for (i = 2; i < 6; i++) {
            if (movie->planePtrs[i]->active != 1 || current > movie->planePtrs[i]->frame) {
                movie->planePtrs[i]->active = 0;
                HVQM4DecodeBpic(&movie->video, movie->videoData, movie->planePtrs[i]->data,
                    movie->planePtrs[0]->data, movie->planePtrs[1]->data);
                movie->planePtrs[i]->frame = frameOffset + movie->framePosition;
                if (movie->flags == 4) {
                    return 0;
                }
                movie->planePtrs[i]->active = 1;
                return 0;
            }
        }
        return 2;
    default:
        return 1;
    }
    return 0;
}

BOOL fn_800AF9B4(void* destination, u32 bytes) {
    u32 size;
    u8* first;
    u8* second;
    u8* read;
    u8* write;
    u32 offset;
    s32 freeBytes;
    s32 remaining;
    BOOL enabled;

    if (lbl_803CC1A0 + bytes > lbl_803CC1A4) {
        return FALSE;
    }
    while (*lbl_803CBAF8[lbl_803CC181] < bytes) {
        if (!isMovieStreamReady() && lbl_803CC181) {
            fn_800AFD4C();
        } else if (!lbl_803CC181) {
            OSSleepThread(&g_Graphic.retraceQueue);
        }
        if (lbl_803CC17C) {
            return FALSE;
        }
        if (lbl_803CC170 != NULL && lbl_803CC170->flags == 4) {
            return FALSE;
        }
    }
    enabled = OSDisableInterrupts();
    offset = lbl_803CC1A0 & 31;
    read = *lbl_803CBAE8[lbl_803CC181];
    write = *lbl_803CBAF0[lbl_803CC181];
    if (read < write) {
        first = read + offset;
        size = write - first;
        second = NULL;
    } else {
        first = read + offset;
        second = lbl_803CC174;
        size = lbl_803CC174 + lbl_803CC178 - first;
    }
    OSRestoreInterrupts(enabled);
    if (bytes < size) {
        memcpy(destination, first, bytes);
    } else {
        memcpy(destination, first, size);
        memcpy((u8*)destination + size, second, bytes - size);
    }
    size = ((lbl_803CC1A0 + bytes) & ~31) - (lbl_803CC1A0 & ~31);
    if (size != 0) {
        if (lbl_803CC181) {
            consumeMovieBuffer(size);
        } else {
            fn_800A6D10(size);
        }
        if (lbl_803CC181) {
            freeBytes = lbl_803C7A00.size - lbl_803C7A00.available;
            remaining = lbl_803CC1AC - lbl_803C79D4.totalRead;
            if (freeBytes > 0) {
                if (remaining > freeBytes) {
                    fn_800B0008(freeBytes & ~31);
                } else if (lbl_803CC1AC > lbl_803C79D4.totalRead) {
                    fn_800B0008(remaining);
                }
            }
            if (lbl_803C79D4.totalWritten < lbl_803CC1AC) {
                fn_800B0134(size);
            }
        }
    }
    lbl_803CC1A0 += bytes;
    return TRUE;
}

__declspec(section ".rodata") const char lbl_800E7B50[] = "YUV->RGB Conv SrcAddr is NULL!!\n";
__declspec(section ".rodata") const char lbl_800E7B74[] = "YUV->RGB Conv DstAddr is NULL!!\n";
__declspec(section ".rodata") const char lbl_800E7B98[0x118] =
    "sNp_MovDecodeThread()::ERR!! broken file.\n\0\0"
    "sNp_MovStreamThread()::ERR!! broken file.\n\0\0"
    "HVQM4 1.3\0\0\0"
    "sNp_MovStreamThread()::ERR!! Invalid version.\n\0\0"
    "sNp_MovStreamThread()::ERR!! Invalid audio samples per second \n\0"
    "sNp_MovStreamThread()::ERR!! failed to allocate the working buffer\n";

GXTexFmt lbl_803CBAD8[2] = { GX_TF_RGB565, GX_TF_RGBA8 };
u8 lbl_803CBAE0 = 100;
u16 lbl_803CBAE2 = 160;
u16 lbl_803CBAE4 = 640;
u8** lbl_803CBAE8[2] = { &lbl_803C6CF8.readPtr, (u8**)&lbl_803C7A00.pos };
u8** lbl_803CBAF0[2] = { &lbl_803C6CF8.readPtr, (u8**)&lbl_803C7A00.write };
u32* lbl_803CBAF8[2] = { (u32*)&lbl_803C6CF8.streamDone, &lbl_803C7A00.available };
s16* lbl_803CBB00[2] = { lbl_802F93C0, lbl_802F93A0 };
MovieConverter yuv2rgbConverters[2] = { YUV2RGB_, YUV2RGB };

u32 lbl_803CC1A4;
u32 lbl_803CC1A0;
s32 lbl_803CC19C;
u32 lbl_803CC198;
u8 lbl_803CC194;
void (*lbl_803CC190)(u32 frame);
AIDCallback lbl_803CC18C;
s32 lbl_803CC188;
f32 lbl_803CC184;
u8 lbl_803CC182;
u8 lbl_803CC181;
u8 lbl_803CC180;
u8 lbl_803CC17F;
u8 lbl_803CC17E;
u8 lbl_803CC17D;
u8 lbl_803CC17C;
u32 lbl_803CC178;
u8* lbl_803CC174;
MovieDecoder* lbl_803CC170;

__declspec(section ".sdata2") const GXColor lbl_803CCEE8 = { 255, 255, 255, 255 };
__declspec(section ".sdata2") const f32 lbl_803CCEEC = 0.0f;
__declspec(section ".sdata2") const f32 lbl_803CCEF0 = 480.0f;
__declspec(section ".sdata2") const f32 lbl_803CCEF4 = 640.0f;
__declspec(section ".sdata2") const f32 lbl_803CCEF8 = -0.0f;
__declspec(section ".sdata2") const f32 lbl_803CCEFC = -16777216.0f;
__declspec(section ".sdata2") const char lbl_803CCF00[8] = "movie.c";
