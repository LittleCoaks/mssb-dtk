#define SQRT2_LINKAGE static

#include "game/batting/batter_ai.h"
#include "game/UnknownHomes_Game.h"
#include "game/math/game_math.h"
#include "static/UnknownHomes_Static.h"
#define REP_HEADER_DATA_FN getRepHeaderData_batter_ai
#include "header_rep_data.h"


// .text:0x00020AE0 size:0x50 mapped:0x8065FB74
void resetBatterAIBoxPosition(void) {
    g_AiLogic._10 = 30.0f;
    g_AiLogic._14 = 40.0f;
    g_AiLogic.batterAIDesiredXPosInBox = 0.0f;
    g_AiLogic.batterAIDesiredZPosInBox = initialBoxPosition.z;
    g_AiLogic._18 = 30.0f;
    g_AiLogic._1C = 40.0f;
    g_AiLogic.batterAIDesiredXPosInBox = 0.0f;
    g_AiLogic.batterAIDesiredZPosInBox = initialBoxPosition.z;
}

// .text:0x00020AB0 size:0x30 mapped:0x8065FB44
void resetLastPitchData(void) {
    g_AiLogic.lastPitchFramesUntilPitchGetsToBatter = 0;
    g_AiLogic.lastPitchType = 0xFF;
    g_AiLogic.aiUsedStarSwingInd[0] = 0;
    g_AiLogic.aiUsedStarSwingInd[1] = 0;
    g_AiLogic.lastPitchBallLocZone = 0xFF;
    g_AiLogic.lastPitchMoundZone = 0xFF;
    g_AiLogic.batterAIStealIndicator = 0;
}

// .text:0x00020A60 size:0x50 mapped:0x8065FAF4
void resetBatterPreAB(void) {
    g_AiLogic.boxHorizontalPoint = g_Batter.boxPosition.x;
    g_AiLogic.boxVerticalPoint = g_Batter.boxPosition.z;
    g_AiLogic.batterAIDesiredZPosInBox = initialBoxPosition.z;
    g_AiLogic.batterAIABStrat = -1;
    g_AiLogic.nStarSwingsThisAB = 0;
    g_AiLogic.batterAIBuntRollPending = 1;
    g_AiLogic.batterAIBuntInd = 0;
}

// .text:0x00020224 size:0x83C mapped:0x8065F2B8
void batterAIRNGValueSetting(void) {
    int urgency;
    int roll;
    int pitchCat;
    int buntIdx;
    int zspan;
    u32 difficulty;
    int runner;
    f32 chance;
    if (g_Batter.aiControlledInd != 0) {
        if (g_d_GameSettings.GameModeSelected == GAME_TYPE_PRACTICE && g_Practice.practiceType_2 != PRACTICE_TYPE_FREEPLAY) {
            g_AiLogic.batterAIPotentialSwingTypeForCurrentPitch = 0;
            g_AiLogic.batterAIStartingBoxSpot = 1;
            g_AiLogic.batterAIBoxMoveState = 3;
        } else {
            g_AiLogic.aIBatterDifficulty = batterAIInvertLevels[g_GameLogic.AIDifficulty0Special3Weak[g_GameLogic.homeTeamBattingInd_fieldingTeam]];
            g_AiLogic.batterAIPotentialSwingTypeForCurrentPitch = 0;
            if (!g_d_GameSettings.minigamesEnabled && g_GameLogic.freeFieldingPracticeInd == 0) {
                if (g_AiLogic.batterAIABStrat < 0) {
                    g_AiLogic.batterAIABStrat = 0;
                    if (g_GameLogic.TeamStars[g_GameLogic.teamBatting] != 0) {
                        urgency = -1;
                        if (g_Scores.Inning >= g_Scores.inningLimit && g_BallsStrikesOuts.outs == 2 && g_Scores._A6 != 0) {
                            urgency = 0;
                        } else if ((g_RunningLogic.runnersOnFieldMask & 0x1000) || g_RunningLogic.nOffensivePlayersOnField >= 3) {
                            urgency = 1;
                        } else if (g_Scores._pad_AC >= 2 && g_Scores._A6 <= 1 &&
                                   g_AiLogic.aiUsedStarSwingInd[g_GameLogic.homeTeamBattingInd_fieldingTeam] == 0) {
                            urgency = 2;
                        }
                        if (urgency >= 0 &&
                            RandomInt_Game(100) < batterAIStarStratProb[urgency][g_AiLogic.aIBatterDifficulty][g_GameLogic.TeamStars[g_GameLogic.teamBatting]]) {
                            g_AiLogic.batterAIABStrat = 1;
                        }
                    }
                }
                if (g_AiLogic.batterAIABStrat != 0) {
                    roll = RandomInt_Game(100);
                    if (g_Pitcher.nPitchesThisAB == 0) {
                        pitchCat = 0;
                    } else if (g_Pitcher.nPitchesThisAB >= 6) {
                        pitchCat = 4;
                    } else if (g_BallsStrikesOuts.strikes == 0) {
                        pitchCat = 1;
                    } else if (g_BallsStrikesOuts.strikes == 1) {
                        pitchCat = 2;
                    } else {
                        pitchCat = 3;
                    }
                    if (roll < batterAIStarStratSwingProb[g_AiLogic.aIBatterDifficulty][pitchCat][0]) {
                        g_AiLogic.batterAIPotentialSwingTypeForCurrentPitch = 2;
                    } else if (roll - batterAIStarStratSwingProb[g_AiLogic.aIBatterDifficulty][pitchCat][0] < batterAIStarStratSwingProb[g_AiLogic.aIBatterDifficulty][pitchCat][1]) {
                        g_AiLogic.batterAIPotentialSwingTypeForCurrentPitch = 0;
                    } else {
                        g_AiLogic.batterAIPotentialSwingTypeForCurrentPitch = 3;
                    }
                }
            }
            if (g_AiLogic.batterAIPotentialSwingTypeForCurrentPitch == 2) {
                g_Batter.isStarSwing = 1;
            } else {
                g_Batter.isStarSwing = 0;
            }
            if (g_AiLogic.batterAIPotentialSwingTypeForCurrentPitch == 0) {
                g_AiLogic.batterAIUseLastPitchTimingInd = 0;
                if (RandomInt_Game(100) < batterAIChargeSwingProb[g_Batter.characterClass][g_AiLogic.aIBatterDifficulty]) {
                    g_AiLogic.batterAIPotentialSwingTypeForCurrentPitch = 1;
                    if (g_AiLogic.lastPitchFramesUntilPitchGetsToBatter != 0 &&
                        RandomInt_Game(100) < batterAIChargeTimingConsts[g_AiLogic.aIBatterDifficulty]) {
                        g_AiLogic.batterAIUseLastPitchTimingInd = 1;
                    }
                }
            }
            if (g_AiLogic.batterAIBuntRollPending != 0) {
                g_AiLogic.batterAIBuntRollPending = 0;
                g_AiLogic.batterAIBuntInd = 0;
                if (g_Scores._A6 <= 2 && g_Scores._pad_AC >= 2 && g_BallsStrikesOuts.outs <= 1 &&
                    (g_RunningLogic.runnersAtStartOfPlayMask == 0x11 || g_RunningLogic.runnersAtStartOfPlayMask == 0x111) &&
                    RandomInt_Game(100) < batterAIBuntProb[g_Batter.characterClass][g_AiLogic.aIBatterDifficulty]) {
                    g_AiLogic.batterAIBuntInd = 1;
                }
            }
            g_AiLogic.batterAIStealIndicator = 0;
            roll = RandomInt_Game(100);
            difficulty = g_GameLogic.AIDifficulty0Special3Weak[g_GameLogic.homeTeamBattingInd_fieldingTeam];
            if (roll < batterAIPerfectStealProb[difficulty]) {
                g_AiLogic.batterAIStealingStartFrame = perfectStealWindowFrames[2] - 1;
            } else {
                g_AiLogic.batterAIStealingStartFrame = perfectStealWindowFrames[3] - 1;
            }
            pitchCat = g_Pitcher.nPitchesThisAB;
            if (pitchCat > 2) {
                pitchCat = 2;
            }
            do {
                if (g_RunningLogic.runnersAtStartOfPlayMask & 0x100) {
                    if (g_RunningLogic.runnersAtStartOfPlayMask & 0x1000) {
                        break;
                    }
                    chance = batterAIStealProb[1][difficulty][pitchCat][g_Runners[2].characterClass];
                    runner = 2;
                } else if (g_RunningLogic.runnersAtStartOfPlayMask & 0x10) {
                    chance = batterAIStealProb[1][difficulty][pitchCat][g_Runners[1].characterClass];
                    runner = 1;
                } else {
                    break;
                }
                chance *= batterAIBatterClassMultOnStealing[g_Batter.characterClass];
                if (g_BallsStrikesOuts.balls == 3) {
                    chance *= batterAIBatterClassMultOnStealing[4];
                }
                if (g_Runners[runner].speed >= 50) {
                    chance *= batterAIBatterClassMultOnStealing[5] * (f32)((g_Runners[runner].speed - 50) / 10) + 1.0f;
                }
                if (RandomInt_Game(100) < (int)chance) {
                    g_AiLogic.batterAIStealIndicator = 1;
                }
            } while (0);
            buntIdx = 0;
            if (g_AiLogic.batterAIBuntInd == 1) {
                buntIdx = 1;
            }
            zspan = batterAIDecisionFrameRange[buntIdx][1] - batterAIDecisionFrameRange[buntIdx][0];
            g_AiLogic.batterAIDecisionFrame = (int)((f32)zspan * g_AiLogic.aIDifficultyMultiplierArray[g_GameLogic.homeTeamBattingInd_fieldingTeam]) + batterAIDecisionFrameRange[buntIdx][0];
            g_AiLogic.batterAIPitchReadFrame = batterAIPitchReadFrameRange[0] +
                (int)((f32)(batterAIPitchReadFrameRange[1] - batterAIPitchReadFrameRange[0]) *
                      g_AiLogic.aIDifficultyMultiplierArray[g_GameLogic.homeTeamBattingInd_fieldingTeam]);
            g_AiLogic.batterAIStartingBoxSpot = RandomIndexFromWeights(batterAIStartingBoxSpotWeights[g_Batter.characterClass], 3);
            g_AiLogic.batterAIBoxMoveState = 0;
            if (RandomInt_Game(100) < batterAIStayInPlaceProb[g_AiLogic.aIBatterDifficulty]) {
                g_AiLogic.batterAIBoxMoveState = 3;
            }
            if (g_d_GameSettings.GameModeSelected == GAME_TYPE_TOY_FIELD) {
                g_AiLogic.batterAIBoxMoveState = 3;
            }
            batterAIGuessPitchType();
        }
    }
    g_AiLogic.batterAIBoxPosXVelo = 0.0f;
    g_AiLogic.batterAIBoxPosZVelo = 0.0f;
    g_AiLogic.batterAISwingInd = 0;
    g_AiLogic.batterAITakePitchInd = 0;
    g_AiLogic.batterAIPulledBackBuntInd = 0;
    g_AiLogic.aIBatterTrackingCode = 0;
    g_AiLogic.batterAISwingEarly1OrLate2 = 0;
}

// .text:0x00020188 size:0x9C mapped:0x8065F21C
void batterAIGuessPitchType(void) {
    if (g_AiLogic.lastPitchType != 0xFF && RandomInt_Game(100) < batterAIGuessLastPitchTypeProb[g_AiLogic.aIBatterDifficulty]) {
        g_AiLogic.batterAIPitchGuessed = g_AiLogic.lastPitchType;
    } else {
        g_AiLogic.batterAIPitchGuessed = RandomIndexFromWeights(batterAIGuessPitchTypeWeights[g_Pitcher.charClass], 3);
    }
}

// .text:0x00020064 size:0x124 mapped:0x8065F0F8
void batterAISwingEarlyOrLate(void) {
    g_AiLogic.batterAITrackBallPoorlyOffset = 0.0f;
    if (g_Pitcher.starPitchType != 0) {
        return;
    }
    if (g_Pitcher.TypeOfPitch == 0) {
        g_AiLogic.batterAISwingEarly1OrLate2 = 0;
    } else if (g_AiLogic.batterAIPitchGuessed != g_Pitcher.TypeOfPitch) {
        if (g_Pitcher.TypeOfPitch == 1) {
            if (RandomInt_Game(100) < batterAIWrongGuessRecoverProb[0][g_Batter.characterClass][g_AiLogic.aIBatterDifficulty]) {
                g_AiLogic.batterAISwingEarly1OrLate2 = 0;
            } else {
                g_AiLogic.batterAISwingEarly1OrLate2 = 1;
            }
        } else {
            if (RandomInt_Game(100) < batterAIWrongGuessRecoverProb[1][g_Batter.characterClass][g_AiLogic.aIBatterDifficulty]) {
                g_AiLogic.batterAISwingEarly1OrLate2 = 0;
            } else {
                g_AiLogic.batterAISwingEarly1OrLate2 = 2;
            }
        }
    } else {
        g_AiLogic.batterAISwingEarly1OrLate2 = 0;
    }
}

// .text:0x0001FF48 size:0x11C mapped:0x8065EFDC
void batterAITrackLastPitch(void) {
    int zone;
    f32 step;
    f32 edge;
    if (g_Pitcher.starPitchType != 0) {
        return;
    }
    g_AiLogic.lastPitchFramesUntilPitchGetsToBatter = g_Pitcher.framesUntilPitchGetsToBatter;
    g_AiLogic.lastPitchType = g_Pitcher.TypeOfPitch;
    for (zone = 0; zone < 4; zone++) {
        if (g_Pitcher.pitchXPosition < batterAIPitchXZoneBounds[zone]) {
            break;
        }
    }
    if (g_Batter.batterHand != BATTING_HAND_RIGHT) {
        zone = 4 - zone;
    }
    g_AiLogic.lastPitchBallLocZone = zone;
    step = (lbl_3_data_4474[1] - lbl_3_data_4474[0]) / 5.0f;
    edge = lbl_3_data_4474[0];
    for (zone = 0; zone < 4; zone++) {
        edge += step;
        if (g_Pitcher.pitcher.x < edge) {
            break;
        }
    }
    g_AiLogic.lastPitchMoundZone = zone;
}

// .text:0x0001FD8C size:0x1BC mapped:0x8065EE20
void batterAIControlled(void) {
    BOOL bunt;
    if (g_Batter.swingInd == 0 && g_Batter.buntStatus == BUNT_STATUS_NONE) {
        if (batterAISwingInd() != 0) {
            g_Batter.swingInd = 1;
            g_Batter.framesSinceStartOfSwing = 0;
        }
    }
    if (g_Batter.swingInd == 0 && g_Batter.buntStatus != BUNT_STATUS_STRIKE) {
        batterAIMoveBatter();
    }
    if (g_Batter.swingInd == 0 && g_Batter.buntStatus != BUNT_STATUS_STRIKE && g_Batter.buntStatus != BUNT_STATUS_UNUSED_6) {
        if (g_GameLogic.secondaryGameMode == SECONDARY_GAME_MODE_PRACTICE_FIELDING) {
            if (batterAI_buntForPractice() != 0) {
                bunt = 1;
            } else {
                bunt = 0;
            }
        } else if (g_AiLogic.batterAIBuntInd != 1) {
            bunt = 0;
        } else if (g_AiLogic.batterAIPulledBackBuntInd != 0) {
            bunt = 0;
        } else if (g_Ball.pitchHangtimeCounter <= 0) {
            bunt = 1;
        } else if (g_Pitcher.framesUntilBallReachesBatterZ == g_AiLogic.batterAIDecisionFrame && batterAIRollSwingAtPitch() == 0) {
            g_AiLogic.batterAIPulledBackBuntInd = 1;
            bunt = 0;
        } else {
            bunt = 1;
        }
        if (bunt) {
            g_Batter.isBunting = 1;
            g_Batter.hitGeneralType = BAT_CONTACT_TYPE_BUNT;
            if (g_Batter.buntStatus == BUNT_STATUS_NONE) {
                g_Batter.buntStatus = BUNT_STATUS_STARTING;
                g_Batter.framesBuntHeld = 0;
            }
        } else {
            g_Batter.isBunting = 0;
        }
    }
}

// .text:0x0001F998 size:0x3F4 mapped:0x8065EA2C
void batterAIMoveBatter(void) {
    BatterReachStruct* hitbox = &BatterHitbox[g_Batter.charID];
    f32* veloLimits = batterAIBoxMoveConsts;
    if (g_GameLogic.secondaryGameMode == SECONDARY_GAME_MODE_PRACTICE_FIELDING) {
        return;
    }
    if (g_Pitcher.windupCountdownUntilBallReleased <= batterAIStartTrackingWindupFrames[g_AiLogic.aIBatterDifficulty]) {
        batterTrackBallInBox();
    } else {
        batterAIChooseBoxPosition();
    }
    if (g_AiLogic.batterAIDesiredXPosInBox < g_AiLogic.boxHorizontalPoint) {
        g_AiLogic.batterAIBoxPosXVelo -= veloLimits[1];
        if (g_AiLogic.batterAIBoxPosXVelo < -veloLimits[0]) {
            g_AiLogic.batterAIBoxPosXVelo = -veloLimits[0];
        }
        g_AiLogic.boxHorizontalPoint += g_AiLogic.batterAIBoxPosXVelo;
        if (g_AiLogic.batterAIDesiredXPosInBox > g_AiLogic.boxHorizontalPoint) {
            g_AiLogic.boxHorizontalPoint = g_AiLogic.batterAIDesiredXPosInBox;
        }
    } else if (g_AiLogic.batterAIDesiredXPosInBox > g_AiLogic.boxHorizontalPoint) {
        g_AiLogic.batterAIBoxPosXVelo += veloLimits[1];
        if (g_AiLogic.batterAIBoxPosXVelo > veloLimits[0]) {
            g_AiLogic.batterAIBoxPosXVelo = veloLimits[0];
        }
        g_AiLogic.boxHorizontalPoint += g_AiLogic.batterAIBoxPosXVelo;
        if (g_AiLogic.batterAIDesiredXPosInBox < g_AiLogic.boxHorizontalPoint) {
            g_AiLogic.boxHorizontalPoint = g_AiLogic.batterAIDesiredXPosInBox;
        }
    } else {
        g_AiLogic.batterAIBoxMoveState = 2;
        g_AiLogic.batterAIBoxPosXVelo = 0.0f;
    }
    if (g_AiLogic.boxHorizontalPoint < hitbox->HorizontalRangeNear) {
        g_AiLogic.boxHorizontalPoint = hitbox->HorizontalRangeNear;
    }
    if (g_AiLogic.boxHorizontalPoint > hitbox->HorizontalRangeFar) {
        g_AiLogic.boxHorizontalPoint = hitbox->HorizontalRangeFar;
    }
    if (g_AiLogic.batterAIDesiredZPosInBox < g_AiLogic.boxVerticalPoint) {
        g_AiLogic.batterAIBoxPosZVelo -= veloLimits[1];
        if (g_AiLogic.batterAIBoxPosZVelo < -veloLimits[0]) {
            g_AiLogic.batterAIBoxPosZVelo = -veloLimits[0];
        }
        g_AiLogic.boxVerticalPoint += g_AiLogic.batterAIBoxPosZVelo;
        if (g_AiLogic.batterAIDesiredZPosInBox > g_AiLogic.boxVerticalPoint) {
            g_AiLogic.boxVerticalPoint = g_AiLogic.batterAIDesiredZPosInBox;
        }
    } else if (g_AiLogic.batterAIDesiredZPosInBox > g_AiLogic.boxVerticalPoint) {
        g_AiLogic.batterAIBoxPosZVelo += veloLimits[1];
        if (g_AiLogic.batterAIBoxPosZVelo > veloLimits[0]) {
            g_AiLogic.batterAIBoxPosZVelo = veloLimits[0];
        }
        g_AiLogic.boxVerticalPoint += g_AiLogic.batterAIBoxPosZVelo;
        if (g_AiLogic.batterAIDesiredZPosInBox < g_AiLogic.boxVerticalPoint) {
            g_AiLogic.boxVerticalPoint = g_AiLogic.batterAIDesiredZPosInBox;
        }
    } else {
        g_AiLogic.batterAIBoxPosZVelo = 0.0f;
    }
    if (g_AiLogic.boxVerticalPoint < hitbox->VerticalRangeFront) {
        g_AiLogic.boxVerticalPoint = hitbox->VerticalRangeFront;
    }
    if (g_AiLogic.boxVerticalPoint > hitbox->VerticalRangeBack) {
        g_AiLogic.boxVerticalPoint = hitbox->VerticalRangeBack;
    }
    g_Batter.boxPosition.x = g_AiLogic.boxHorizontalPoint;
    g_Batter.boxPosition.z = g_AiLogic.boxVerticalPoint;
    g_Batter.batterPos.x = g_Batter.boxPosition.x + hitbox->batOffsetFromBatterX;
    g_Batter.batterPos.z = g_Batter.boxPosition.z + hitbox->batOffsetFromBatterZ;
    if (g_Batter.batterHand != BATTING_HAND_RIGHT) {
        g_Batter.batterPos.x = -g_Batter.batterPos.x;
    }
}

// .text:0x0001F478 size:0x520 mapped:0x8065E50C
void batterTrackBallInBox(void) {
    int downMiddle = 0;
    int prob;
    int zone;
    f32 pitchX;
    f32 step;
    f32 edge;
    if (g_Ball.pitchHangtimeCounter < g_AiLogic.batterAIPitchReadFrame) {
        batterAIGuessPitchLocation();
    } else if (g_Ball.pitchHangtimeCounter == g_AiLogic.batterAIPitchReadFrame) {
        if (g_Pitcher.starPitchType == 3 || g_Pitcher.starPitchType == 4) {
            g_AiLogic.batterAIGarlicPitchGuess = RandomInt_Game(2);
            prob = batterAIReadPitchProb[5][g_AiLogic.aIBatterDifficulty];
        } else if (g_Pitcher.starPitchType == 0xB || g_Pitcher.starPitchType == 0xC) {
            g_AiLogic.batterAITrackBallPoorlyOffset = RandomF32_Game_Range(-batterAIPrincessPitchMaxOffset, batterAIPrincessPitchMaxOffset);
            g_AiLogic.aIBatterTrackingCode = 2;
            return;
        } else if (g_Pitcher.pitchXPosition2 >= batterAIPitchXZoneBounds[1] && g_Pitcher.pitchXPosition2 < batterAIPitchXZoneBounds[2]) {
            downMiddle = 1;
            prob = batterAIReadPitchProb[4][g_AiLogic.aIBatterDifficulty];
        } else {
            prob = batterAIReadPitchProb[g_Batter.characterClass][g_AiLogic.aIBatterDifficulty];
        }
        if (RandomInt_Game(100) >= prob) {
            return;
        }
        step = (lbl_3_data_4474[1] - lbl_3_data_4474[0]) / 5.0f;
        edge = lbl_3_data_4474[0];
        for (zone = 0; zone < 4; zone++) {
            edge += step;
            if (g_Pitcher.pitcher.x < edge) {
                break;
            }
        }
        if (g_Pitcher.starPitchType == 3 || g_Pitcher.starPitchType == 4) {
            prob = batterAIMisreadPitchProb[0][g_Batter.characterClass][g_AiLogic.aIBatterDifficulty];
        } else if (downMiddle != 0) {
            prob = batterAIMisreadPitchProb[2][g_Batter.characterClass][g_AiLogic.aIBatterDifficulty];
        } else if (g_AiLogic.lastPitchMoundZone == zone) {
            prob = batterAIMisreadPitchProb[1][g_Batter.characterClass][g_AiLogic.aIBatterDifficulty];
        } else {
            prob = batterAIMisreadPitchProb[0][g_Batter.characterClass][g_AiLogic.aIBatterDifficulty];
        }
        if (RandomInt_Game(100) < prob) {
            g_AiLogic.batterAITrackBallPoorlyOffset = RandomF32_Game_Range(batterAIMisreadOffsetRange[g_AiLogic.aIBatterDifficulty][0], batterAIMisreadOffsetRange[g_AiLogic.aIBatterDifficulty][1]);
            if (RandomInt_Game(2) != 0) {
                g_AiLogic.batterAITrackBallPoorlyOffset = -g_AiLogic.batterAITrackBallPoorlyOffset;
            }
            g_AiLogic.aIBatterTrackingCode = 1;
        } else {
            g_AiLogic.aIBatterTrackingCode = 2;
            g_AiLogic.batterAITrackBallPoorlyOffset = 0.0f;
        }
    } else if (g_AiLogic.aIBatterTrackingCode != 0) {
        if (g_Pitcher.starPitchType == 0xB || g_Pitcher.starPitchType == 0xC) {
            g_AiLogic.batterAIDesiredXPosInBox = g_AiLogic.batterAITrackBallPoorlyOffset;
        } else {
            pitchX = g_Pitcher.pitchXPosition;
            if (g_Pitcher.starPitchType == 3 || g_Pitcher.starPitchType == 4) {
                if (g_Pitcher.warioWaluStarPitchRightLeft == 0) {
                    pitchX += lbl_3_data_5EB8[0];
                } else {
                    pitchX -= lbl_3_data_5EB8[0];
                }
                if (g_AiLogic.batterAIGarlicPitchGuess == 0) {
                    pitchX = -pitchX;
                }
            }
            if (g_Batter.batterHand != BATTING_HAND_RIGHT) {
                g_AiLogic.batterAIDesiredXPosInBox = -pitchX - g_AiLogic.batterAITrackBallPoorlyOffset;
            } else {
                g_AiLogic.batterAIDesiredXPosInBox = pitchX + g_AiLogic.batterAITrackBallPoorlyOffset;
            }
        }
    }
}

// .text:0x0001F350 size:0x128 mapped:0x8065E3E4
void batterAIGuessPitchLocation(void) {
    if (g_Pitcher.windupCountdownUntilBallReleased == batterAIStartTrackingWindupFrames[g_AiLogic.aIBatterDifficulty]) {
        if (g_AiLogic.lastPitchBallLocZone != 0xFF && RandomInt_Game(100) < batterAIGuessLastPitchZoneProb[g_Batter.characterClass]) {
            g_AiLogic.batterAI_GuessedPitchLocZone = g_AiLogic.lastPitchBallLocZone;
            if (g_AiLogic.batterAI_GuessedPitchLocZone == 0) {
                g_AiLogic.batterAI_GuessedPitchLocZone = 1;
            } else if (g_AiLogic.batterAI_GuessedPitchLocZone == 4) {
                g_AiLogic.batterAI_GuessedPitchLocZone = 3;
            }
        } else {
            g_AiLogic.batterAI_GuessedPitchLocZone = RandomIndexFromWeights(batterAIGuessPitchZoneWeights[g_Batter.characterClass], 5);
        }
        g_AiLogic.batterAIDesiredXPosInBox = RandomF32_Game_Range(batterAIBoxXRangeByZone[g_AiLogic.batterAI_GuessedPitchLocZone][0], batterAIBoxXRangeByZone[g_AiLogic.batterAI_GuessedPitchLocZone][1]);
        g_AiLogic.batterAIBoxMoveState = 1;
    }
}

// .text:0x0001F1CC size:0x184 mapped:0x8065E260
void batterAIChooseBoxPosition(void) {
    f32 amount;
    if (g_AiLogic.batterAIBoxMoveState == 3) {
        g_AiLogic.batterAIDesiredXPosInBox = g_AiLogic.boxHorizontalPoint;
    } else if (g_Batter.characterClass == CHARACTER_CLASS_SPEED) {
        if (g_AiLogic.batterAIBoxMoveState != 1) {
            if (g_AiLogic.batterAIBoxMoveState == 2 && g_AiLogic.batterAIBoxWaitFrames != 0) {
                g_AiLogic.batterAIBoxWaitFrames--;
            } else {
                g_AiLogic.batterAIDesiredXPosInBox = RandomF32_Game_Range(batterAIBoxXRangeByZone[0][0], batterAIBoxXRangeByZone[4][1]);
                amount = RandomF32_Game_Range(batterAIBoxFidgetConsts[1], batterAIBoxFidgetConsts[0] + batterAIBoxFidgetConsts[0]);
                if (RandomInt_Game(2) != 0) {
                    g_AiLogic.batterAIDesiredXPosInBox += amount;
                } else {
                    g_AiLogic.batterAIDesiredXPosInBox -= amount;
                }
                if (g_AiLogic.batterAIDesiredXPosInBox < -batterAIBoxFidgetConsts[0]) {
                    g_AiLogic.batterAIDesiredXPosInBox = -batterAIBoxFidgetConsts[0];
                } else if (g_AiLogic.batterAIDesiredXPosInBox > batterAIBoxFidgetConsts[0]) {
                    g_AiLogic.batterAIDesiredXPosInBox = batterAIBoxFidgetConsts[0];
                }
                g_AiLogic.batterAIBoxMoveState = 1;
                g_AiLogic.batterAIBoxWaitFrames = RandomInt_Game(0x2d) + 0xf;
            }
        }
    } else if (g_AiLogic.batterAIBoxMoveState == 0) {
        g_AiLogic.batterAIDesiredXPosInBox = RandomF32_Game_Range(batterAIBoxXRangeByZone[g_AiLogic.batterAIStartingBoxSpot + 1][0], batterAIBoxXRangeByZone[g_AiLogic.batterAIStartingBoxSpot + 1][1]);
        g_AiLogic.batterAIBoxMoveState = 1;
    }
}

// .text:0x0001EFE4 size:0x1E8 mapped:0x8065E078
BOOL batterAISwingInd(void) {
    int estFrames;
    int remaining;
    if (g_AiLogic.batterAIPotentialSwingTypeForCurrentPitch == 3) {
        return 0;
    }
    if (g_AiLogic.batterAIPotentialSwingTypeForCurrentPitch == 1) {
        if (g_AiLogic.batterAIUseLastPitchTimingInd != 0 && g_AiLogic.lastPitchType != 0xFF) {
            estFrames = (&g_Pitcher.windupCountdownUntilBallReleased)[2 - g_AiLogic.lastPitchType] + g_AiLogic.lastPitchFramesUntilPitchGetsToBatter;
            estFrames -= batterAIChargeTimingConsts[4];
        } else {
            estFrames = g_Pitcher.curvePitchWindupFrames + 20;
        }
        remaining = estFrames - g_Pitcher.pitchTotalTimeCounter;
        remaining -= g_Batter.frameFullyCharged;
        if (remaining <= 0 ||
            g_Pitcher.windupCountdownUntilBallReleased < 8) {
            g_Batter.chargeStatus = CHARGE_SWING_STAGE_CHARGEUP;
            g_Batter.hitGeneralType = BAT_CONTACT_TYPE_CHARGE;
        }
    }
    if (g_Ball.pitchHangtimeCounter <= 0) {
        return 0;
    }
    if (g_AiLogic.batterAISwingInd != 0) {
        return 0;
    }
    if (g_GameLogic.secondaryGameMode == SECONDARY_GAME_MODE_PRACTICE_FIELDING) {
        fieldingPracticeAISwingDecision();
    } else {
        if (g_AiLogic.batterAIPulledBackBuntInd != 0) {
            return 0;
        }
        if (g_Ball.pitchHangtimeCounter == 1) {
            batterAIFrameToSwingAndStickInput();
        }
        if (g_Pitcher.framesUntilBallReachesBatterZ == g_AiLogic.batterAIDecisionFrame && batterAIRollSwingAtPitch() == 0) {
            g_AiLogic.batterAITakePitchInd = 1;
        }
        if (g_Ball.pitchHangtimeCounter == g_AiLogic.frameToStartSwing + 1 && g_AiLogic.frameToStartSwing != 0 &&
            g_AiLogic.batterAITakePitchInd == 0) {
            g_AiLogic.batterAISwingInd = 1;
        }
    }
    return g_AiLogic.batterAISwingInd != 0;
}

// .text:0x0001EAA8 size:0x53C mapped:0x8065DB3C
void batterAIFrameToSwingAndStickInput(void) {
    int idx;
    int flag;
    int adj;
    if (g_AiLogic.batterAIPotentialSwingTypeForCurrentPitch == BAT_CONTACT_TYPE_BUNT) {
        return;
    }
    if (g_AiLogic.batterAIPotentialSwingTypeForCurrentPitch == BAT_CONTACT_TYPE_SLAP) {
        idx = RandomIndexFromWeights(batterAISwingTimingWeights[g_AiLogic.aIBatterDifficulty][0], 9);
        flag = 0;
    } else {
        idx = RandomIndexFromWeights(batterAISwingTimingWeights[g_AiLogic.aIBatterDifficulty][1], 9);
        flag = 1;
    }
    g_AiLogic.aIDesiredFrameToSwing = g_AiLogic.frameToStartSwing = g_Pitcher.framesUntilBallReachesBatterZ + g_Ball.pitchHangtimeCounter - swingSoundFrame[flag][1];
    g_AiLogic.frameToStartSwing = idx - 4 + g_AiLogic.aIDesiredFrameToSwing;
    if (g_Pitcher.starPitchType == CAPTAIN_STAR_TYPE_BOWSER || g_Pitcher.starPitchType == CAPTAIN_STAR_TYPE_BOWSERJR) {
        if (RandomInt_Game(100) >= batterAIIgnoreBulletLoopProb[g_AiLogic.aIBatterDifficulty]) {
            g_AiLogic.frameToStartSwing += g_Pitcher.bulletPitchLoopFrames;
        }
    }
    if (g_Pitcher.starPitchType == CAPTAIN_STAR_TYPE_MARIO || g_Pitcher.starPitchType == CAPTAIN_STAR_TYPE_LUIGI) {
        adj = RandomInt_Game_Range(batterAIFireballPitchTimingRange[g_AiLogic.aIBatterDifficulty][0], batterAIFireballPitchTimingRange[g_AiLogic.aIBatterDifficulty][1]);
        if (adj > 5) {
            adj = 5;
        }
        g_AiLogic.frameToStartSwing += adj;
    } else if (g_Pitcher.starPitchType == CAPTAIN_STAR_TYPE_PEACH ||
               g_Pitcher.starPitchType == CAPTAIN_STAR_TYPE_DAISY) {
        g_AiLogic.frameToStartSwing += RandomInt_Game_Range(batterAIPrincessPitchTimingRange[g_AiLogic.aIBatterDifficulty][0], batterAIPrincessPitchTimingRange[g_AiLogic.aIBatterDifficulty][1]);
    } else if (g_Pitcher.starPitchType == CAPTAIN_STAR_TYPE_YOSHI ||
               g_Pitcher.starPitchType == CAPTAIN_STAR_TYPE_BIRDO) {
        g_AiLogic.frameToStartSwing += RandomInt_Game_Range(batterAIEggPitchTimingRange[g_AiLogic.aIBatterDifficulty][0], batterAIEggPitchTimingRange[g_AiLogic.aIBatterDifficulty][1]);
    } else if (g_AiLogic.batterAISwingEarly1OrLate2 == 0) {
        if (RandomInt_Game(100) < batterAITimingSlipProb[g_Batter.characterClass][g_AiLogic.aIBatterDifficulty]) {
            g_AiLogic.frameToStartSwing += batterAITimingSlipFrames[g_AiLogic.aIBatterDifficulty];
        }
    } else {
        s8 (*ranges)[2] = batterAIFooledTimingRange[g_AiLogic.batterAISwingEarly1OrLate2 != 1];

        adj = RandomInt_Game_Range(ranges[g_AiLogic.aIBatterDifficulty][0], ranges[g_AiLogic.aIBatterDifficulty][1]);
        g_AiLogic.frameToStartSwing += adj;
    }
    g_AiLogic.batterAILeftRightInput = RandomIndexFromWeights(batterAILeftRightWeights[g_Batter.characterClass], 3);
    if (g_d_GameSettings.GameModeSelected == GAME_TYPE_TOY_FIELD) {
        int ia = ((s8*)g_Minigame.minigameFielderIndex)[(s8)g_Minigame.minigameControlStruct[1].aIStrength[3]];
        int ib = ((s8*)g_Minigame.minigameFielderIndex)[(s8)g_Minigame.minigameControlStruct[1].aIStrength[4]];
        if (g_Fielders[ia].pos.x < 0.0f && g_Fielders[ib].pos.x < 0.0f) {
            if (g_Batter.batterHand != BATTING_HAND_RIGHT) {
                g_AiLogic.batterAILeftRightInput = 0;
            } else {
                g_AiLogic.batterAILeftRightInput = 2;
            }
        } else if (g_Fielders[ia].pos.x > 0.0f && g_Fielders[ib].pos.x > 0.0f) {
            if (g_Batter.batterHand != BATTING_HAND_RIGHT) {
                g_AiLogic.batterAILeftRightInput = 2;
            } else {
                g_AiLogic.batterAILeftRightInput = 0;
            }
        } else {
            int r = fn_3_E587C();
            if (r >= 4) {
                if (g_Batter.batterHand != BATTING_HAND_RIGHT) {
                    g_AiLogic.batterAILeftRightInput = 0;
                } else {
                    g_AiLogic.batterAILeftRightInput = 2;
                }
            } else if (r != 3 && r >= 0) {
                if (g_Batter.batterHand != BATTING_HAND_RIGHT) {
                    g_AiLogic.batterAILeftRightInput = 2;
                } else {
                    g_AiLogic.batterAILeftRightInput = 0;
                }
            }
        }
    } else if (g_BallsStrikesOuts.outs <= 1 && (g_RunningLogic.runnersAtStartOfPlayMask & 0x1000) && g_AiLogic.aIBatterDifficulty >= 1) {
        if (g_Batter.characterClass == CHARACTER_CLASS_POWER) {
            g_AiLogic.batterAIUpDownInput = RandomIndexFromWeights(batterAIUpDownWeightsRunnerOnThird[0][g_AiLogic.aIBatterDifficulty], 3);
        } else {
            g_AiLogic.batterAIUpDownInput = RandomIndexFromWeights(batterAIUpDownWeightsRunnerOnThird[1][g_AiLogic.aIBatterDifficulty], 3);
        }
    } else {
        g_AiLogic.batterAIUpDownInput = RandomIndexFromWeights(batterAIUpDownWeights[g_Batter.characterClass], 3);
    }
}

// .text:0x0001E7F4 size:0x2B4 mapped:0x8065D888
BOOL batterAIRollSwingAtPitch(void) {
    int zone;
    int fromMid;
    int prob;
    if (g_Pitcher.starPitchType == 3 || g_Pitcher.starPitchType == 4) {
        fromMid = 0;
    } else if (g_Pitcher.starPitchType == 11 || g_Pitcher.starPitchType == 12) {
        fromMid = 0;
    } else if (g_Pitcher.starPitchType == 1 || g_Pitcher.starPitchType == 2) {
        fromMid = 0;
    } else {
        for (zone = 0; zone < 4; zone++) {
            if (g_Pitcher.pitchXPosition < batterAIPitchXZoneBounds[zone]) {
                break;
            }
        }
        if (g_Batter.batterHand != BATTING_HAND_RIGHT) {
            zone = 4 - zone;
        }
        if (zone == 1 || zone == 3) {
            fromMid = 1;
        } else if (zone == 2) {
            fromMid = 0;
        } else {
            fromMid = 2;
        }
        if (g_AiLogic.batterAIBuntInd != 1) {
            if (g_AiLogic.aIBatterTrackingCode != 0 || fromMid == 0 || g_AiLogic.lastPitchBallLocZone == zone) {
                if (g_AiLogic.batterAISwingEarly1OrLate2 == 0) {
                    prob = batterAIConsiderSwingProb[1][g_AiLogic.aIBatterDifficulty];
                } else {
                    prob = batterAIConsiderSwingProb[3][g_AiLogic.aIBatterDifficulty];
                }
            } else if (g_AiLogic.batterAISwingEarly1OrLate2 == 0) {
                prob = batterAIConsiderSwingProb[0][g_AiLogic.aIBatterDifficulty];
            } else {
                prob = batterAIConsiderSwingProb[2][g_AiLogic.aIBatterDifficulty];
            }
            if (RandomInt_Game(100) >= prob) {
                return 0;
            }
        }
    }
    if (g_d_GameSettings.GameModeSelected == GAME_TYPE_TOY_FIELD) {
        fromMid = batterAISwingProbByZone[fromMid + 3][g_Batter.characterClass][g_AiLogic.aIBatterDifficulty];
    } else {
        fromMid = batterAISwingProbByZone[fromMid][g_Batter.characterClass][g_AiLogic.aIBatterDifficulty];
    }
    if (g_AiLogic.batterAIBuntInd == 1) {
        fromMid += batterAISwingProbBonus[0];
    } else if (g_AiLogic.batterAIPotentialSwingTypeForCurrentPitch == 2) {
        fromMid += batterAISwingProbBonus[1];
    }
    return RandomInt_Game(100) < fromMid;
}

// .text:0x0001E724 size:0xD0 mapped:0x8065D7B8
BOOL batterAIBuntDecision(void) {
    if (g_GameLogic.secondaryGameMode == SECONDARY_GAME_MODE_PRACTICE_FIELDING) {
        return batterAI_buntForPractice() != 0;
    }
    if (g_AiLogic.batterAIBuntInd != 1) {
        return FALSE;
    }
    if (g_AiLogic.batterAIPulledBackBuntInd != 0) {
        return FALSE;
    }
    if (g_Ball.pitchHangtimeCounter <= 0) {
        return TRUE;
    }
    if (g_Pitcher.framesUntilBallReachesBatterZ == g_AiLogic.batterAIDecisionFrame && batterAIRollSwingAtPitch() == 0) {
        g_AiLogic.batterAIPulledBackBuntInd = TRUE;
        return FALSE;
    }
    return TRUE;
}

// .text:0x0001E4B8 size:0x26C mapped:0x8065D54C
void batterAIRollSteal(void) {
    int roll;
    u32 difficulty;
    int pitches;
    int runner;
    f32 chance;
    g_AiLogic.batterAIStealIndicator = 0;
    roll = RandomInt_Game(100);
    difficulty = g_GameLogic.AIDifficulty0Special3Weak[g_GameLogic.homeTeamBattingInd_fieldingTeam];
    if (roll < batterAIPerfectStealProb[difficulty]) {
        g_AiLogic.batterAIStealingStartFrame = perfectStealWindowFrames[2] - 1;
    } else {
        g_AiLogic.batterAIStealingStartFrame = perfectStealWindowFrames[3] - 1;
    }
    pitches = g_Pitcher.nPitchesThisAB;
    if (pitches > 2) {
        pitches = 2;
    }
    if (g_RunningLogic.runnersAtStartOfPlayMask & 0x100) {
        if (g_RunningLogic.runnersAtStartOfPlayMask & 0x1000) {
            return;
        }
        chance = batterAIStealProb[1][difficulty][pitches][g_Runners[2].characterClass];
        runner = 2;
    } else if (g_RunningLogic.runnersAtStartOfPlayMask & 0x10) {
        chance = batterAIStealProb[1][difficulty][pitches][g_Runners[1].characterClass];
        runner = 1;
    } else {
        return;
    }
    chance *= batterAIBatterClassMultOnStealing[g_Batter.characterClass];
    if (g_BallsStrikesOuts.balls == 3) {
        chance *= batterAIBatterClassMultOnStealing[4];
    }
    if (g_Runners[runner].speed >= 50) {
        chance *= batterAIBatterClassMultOnStealing[5] * (f32)((g_Runners[runner].speed - 50) / 10) + 1.0f;
    }
    if (RandomInt_Game(100) < (int)chance) {
        g_AiLogic.batterAIStealIndicator = 1;
    }
}

// .text:0x0001E3EC size:0xCC mapped:0x8065D480
void batterAIRollBuntIntent(void) {
    g_AiLogic.batterAIBuntRollPending = 0;
    g_AiLogic.batterAIBuntInd = FALSE;
    if (g_Scores._A6 <= 2 && g_Scores._pad_AC >= 2 && g_BallsStrikesOuts.outs <= 1 &&
        (g_RunningLogic.runnersAtStartOfPlayMask == 0x11 || g_RunningLogic.runnersAtStartOfPlayMask == 0x111)) {
        if (RandomInt_Game(100) < batterAIBuntProb[g_Batter.characterClass][g_AiLogic.aIBatterDifficulty]) {
            g_AiLogic.batterAIBuntInd = TRUE;
        }
    }
}
