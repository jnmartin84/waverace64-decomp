#include "common.h"

/*
 * What the four riders and their craft can do, read by main/C6C0. Data only. Each array has one number
 * for each rider. Where two or three arrays belong together, the settings of the craft from 0 to 11 choose
 * between the first two (names in 0 and 11), and the third (Ai) holds if unk16CE of the craft is set, as it is
 * for every craft of a computer rider.
 */

/* Craft_UpdateParams. A contact stronger than this throws the rider off (state 0x17); above 40 km/h, or at any
 * speed against another craft. */
f32 gThrowImpactFloat[4] = { 10.0f, 10.5f, 9.5f, 10.0f };
f32 gThrowImpactPost[4] = { 9.5f, 10.0f, 9.0f, 8.0f };
f32 gThrowImpactCraft[4] = { 9.5f, 10.0f, 9.0f, 8.0f };
f32 gThrowImpactWall[4] = { 8.5f, 9.0f, 8.0f, 8.0f };
f32 gThrowImpactBox[4] = { 8.5f, 9.0f, 8.0f, 8.0f };
f32 gThrowImpactGround[4] = { 8.5f, 9.5f, 8.0f, 9.0f };

/* Rider_Update. Tilt: the rider goes when the y of the up vector is below it. Slip: weaker contacts, the rider
 * is left hanging at the back (state 0x18). */
f32 gThrowTilt[4] = { 0.38f, 0.43f, 0.43f, 0.4f };
f32 gSlipImpactFloat[4] = { 5.0f, 6.0f, 5.9f, 5.5f };
f32 gSlipImpactPost[4] = { 4.0f, 4.0f, 3.0f, 3.3f };
f32 gSlipImpactCraft[4] = { 5.0f, 6.0f, 5.0f, 5.5f };
f32 gSlipImpactWall[4] = { 4.0f, 4.0f, 3.0f, 3.3f };
f32 gSlipImpactBox[4] = { 4.0f, 4.0f, 3.0f, 4.0f };
f32 gSlipImpactGround[4] = { 5.0f, 7.0f, 4.0f, 6.0f };
f32 gSlipTilt[4] = { 0.48f, 0.53f, 0.53f, 0.5f };

/* Craft_LoadStats, except gRollForce, gFlipForce and gSlowTurnForce: Craft_UpdateParams. gWakeDepth is
 * indexed by unkB68 of the player, the others by unkB64. */
f32 D_800D93D0[4] = { 0.7f, 0.7f, 0.7f, 0.8f };
f32 gPitchForceForward[4] = { 0.002f, 0.002f, 0.002f, 0.0018f };
f32 gPitchForceBack[4] = { 0.001f, 0.001f, 0.001f, 0.0008f };
f32 gRollForce[4] = { 0.72f, 0.75f, 0.63f, 0.63f };
f32 gFlipForce[4] = { 0.55f, 0.55f, 0.55f, 0.53f };
f32 D_800D9420[4] = { 0.67f, 0.59f, 0.7f, 0.63f };
f32 D_800D9430[4] = { 0.57f, 0.49f, 0.6f, 0.71f };
f32 D_800D9440[4] = { 0.67f, 0.59f, 0.7f, 0.58f };
f32 D_800D9450[4] = { 0.57f, 0.49f, 0.6f, 0.61f };
f32 gSlowSteerSpeed[4] = { 41.7f, 50.0f, 39.0f, 27.8f };
f32 gSlowSteerBoost[4] = { 0.3f, 0.4f, 0.2f, 0.05f };
f32 gSlowTurnForce[4] = { 0.002f, 0.0027f, 0.0021f, 0.002f };
f32 gWakeDepth[4] = { 10.0f, 15.0f, 7.0f, 10.0f };
f32 gSteerAngle0[4] = { 28.0f, 27.0f, 32.0f, 33.0f };
f32 gSteerAngle11[4] = { 22.0f, 21.0f, 26.0f, 27.0f };
f32 gSteerAngleAi[4] = { 30.0f, 27.455f, 29.273f, 30.0f };
f32 gStartThrust0[4] = { 0.45f, 0.4f, 1.2f, 0.7f };
f32 gStartThrust11[4] = { 0.35f, 0.3f, 1.0f, 0.4f };
f32 gStartThrustAi[4] = { 0.6f, 0.28f, 1.2f, 0.7f };
f32 gTopThrust0[4] = { 0.95f, 0.94f, 0.95f, 0.95f };
f32 gTopThrust11[4] = { 1.0f, 1.0f, 1.0f, 1.0f };
f32 gTopThrustAi[4] = { 0.95f, 0.94f, 0.95f, 0.95f };
f32 gFullThrustSpeed[4] = { 30.0f, 80.0f, 99.0f, 30.0f };
f32 gFullThrustSpeedAi[4] = { 30.0f, 80.0f, 99.0f, 30.0f };
f32 gSideSlip0[4] = { 0.92f, 0.95f, 0.89f, 0.91f };
f32 gSideSlip11[4] = { 0.8109f, 0.8409f, 0.5627f, 0.8f };
f32 gSideSlipAi[4] = { 0.72f, 0.75f, 0.5627f, 0.75f };
f32 gThrust0[4] = { 0.589f, 0.5722f, 0.5127f, 0.575f };
f32 gThrust11[4] = { 0.556f, 0.5472f, 0.4827f, 0.545f };
f32 gThrustAi[4] = { 0.5f, 0.605f, 0.4827f, 0.545f };
f32 gPowerThrust[4] = { 0.1f, 0.16f, 0.09f, 0.11f };
f32 gPowerThrustAi[4] = { 0.1f, 0.1f, 0.09f, 0.11f };
f32 gCraftLean0[4] = { 0.023f, 0.008f, 0.017f, 0.009f };
f32 gCraftLean11[4] = { 0.0317f, 0.024f, 0.0431f, 0.019f };
f32 gCraftLeanAi[4] = { 0.027f, 0.03f, 0.0431f, 0.019f };
f32 gRiderLean0[4] = { 0.033f, 0.027f, 0.033f, 0.032f };
f32 gRiderLean11[4] = { 0.0515f, 0.0546f, 0.067f, 0.044f };
f32 gRiderLeanAi[4] = { 0.066f, 0.065f, 0.067f, 0.044f };

/* a factor for unkBBC of all players in Craft_StepPhysics; Course_Load (main/2C670) sets it */
f32 gGroundThrust = 1.0f;
