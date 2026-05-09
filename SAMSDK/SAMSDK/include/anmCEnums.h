/*   -*- mode: c++ -*-   */
#ifndef anmCEnums_h
#define anmCEnums_h

//
// Animation enums
//

enum anmCAnimState
{
    anmC_Stop = 0,
    anmC_Play,
    anmC_AnimStateEndOfEnum
};

enum anmCAnimMode
{
    anmC_Once = 0,
    anmC_Loop,
    anmC_LoopBackward,
    anmC_Swing,
    anmC_AnimModeEndEnum
};

enum anmCAnimType
{
    anmC_ScaleFactor = 0,
    anmC_TimeHistory,
    anmC_HarmonicAnim,
    anmC_AnimTypeEndEnum
};

enum anmCAnimRelativeScaling
{
    anmC_FullCycle = 0,
    anmC_HalfCycle,
    anmC_AnimRelativeScalingEndEnum
};

enum anmCTimeHistoryModeEnm
{
    anmC_FrameBased = 0,
    anmC_TimeBased,
    anmC_TimeHistoryModeEndEnum
};

enum anmCMovieCompressionEnm
{
    anmC_Raw8 = 0,
    anmC_Raw24,
    anmC_Raw32,
    anmC_Rle8,
    anmC_Rle24,
    anmC_CODEC
};

enum anmCMovieCompletenessEnm
{
    anmC_UNDETERMINED_FRAME = 0,
    anmC_FULL_FRAME,
    anmC_INCOMPLETE_FRAME
};

enum anmCSizeDefinitionEnm
{
    anmC_SizeOnScreen = 0,
    anmC_Dimensions
};

enum anmCPlayerCommandEnm
{
    anmC_PlayCmd = 0,
    anmC_StopCmd,
    anmC_FrameIncCmd,
    anmC_FrameDecCmd,
    anmC_FrameFirstCmd,
    anmC_FrameLastCmd
};

enum anmCPlayDurationEnm
{
    anmC_UNLIMITED = 0,
    anmC_LIMITED
};

enum anmCAllVPEnm
{
    anmC_ALLVP = 0
};

enum anmCEndFrameTimeEnm
{
    anmC_EndFrameTime = 0
};

#endif /* anmCEnums_h */