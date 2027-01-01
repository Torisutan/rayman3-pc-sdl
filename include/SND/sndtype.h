#ifndef __SND_SNDTYPE_H__
#define __SND_SNDTYPE_H__

#include "SND/sndids.h"

#define SND_CALL __stdcall

typedef long SndReal;
typedef long SndBool;
typedef unsigned long tdxId;

typedef struct _SND_tdstBlockEvent SND_tdstBlockEvent;
typedef struct _SndVector SndVector;
typedef struct _RollOffParam RollOffParam;
typedef union _SND_tduRefEvt SND_tduRefEvt;
typedef struct _tdstAllRetObjectSound tdstAllRetObjectSound;
typedef struct _tdstAllRetMicroSound tdstAllRetMicroSound;

struct _stVector
{
    float f32x;
    float f32y;
    float f32z;
};

union _SND_tduRefEvt
{
    tdxId Id;
    SND_tdstBlockEvent *pstPtr;
};

struct _SndVector
{
    SndReal x;
    SndReal y;
    SndReal z;
};

struct _RollOffParam
{
    SndReal rDistSatur;
    SndReal rDistBackGround;
    unsigned char ucBackgroundVol;
};

typedef void (SND_CALL *SND_td_pfn_vSoundCallback)(long par);

typedef SndReal (*td_pfn_rRetSoundCoord)(SND_tdxObjectId obj);
typedef unsigned char (*td_pfn_ucRetSoundMidi)(SND_tdxObjectId obj);
typedef void (*td_pfn_vRetSoundExtraCoef)(SND_tdxObjectId obj, SND_tduRefEvt evt, SndReal *pitch, SndReal *pan, SndReal *vol);
typedef long (*td_pfn_lRetSoundLong)(SND_tdxObjectId obj);
typedef long (*td_pfn_lRetSoundSwitch)(SND_tdxObjectId obj, long type_switch);
typedef SndBool (*td_pfn_bRetSoundLink)(SND_tdxObjectId obj, long micro);

struct _tdstAllRetObjectSound
{
    td_pfn_rRetSoundCoord X, Y, Z, VX, VY, VZ;
    td_pfn_ucRetSoundMidi REVERB;
    td_pfn_vRetSoundExtraCoef ExtraCoef;
    td_pfn_lRetSoundSwitch Switch;
    td_pfn_bRetSoundLink MicroLink;
    int (*pfnPosition)(SND_tdxObjectId, SND_tdxObjectId, struct _stVector *);
    int (*pfnVelocity)(SND_tdxObjectId, SND_tdxObjectId, struct _stVector *);
    int (*pfnMicroLink)(SND_tdxObjectId, SND_tdxObjectId, int);
    int (*pfnRollOff)(SND_tdxObjectId, SND_tdxObjectId, struct _RollOffParam *);
    int (*pfnInfo)(SND_tdxObjectId, SND_tdxObjectId, char *, int);
};

struct _tdstAllRetMicroSound
{
    td_pfn_rRetSoundCoord X, Y, Z, VX, VY, VZ;
    td_pfn_rRetSoundCoord DNX, DNY, DNZ, DTX, DTY, DTZ;
    td_pfn_lRetSoundLong Filtre;
    int (*pfnPosition)(int, struct _stVector *);
    int (*pfnVelocity)(int, struct _stVector *);
    int (*pfnNormal)(int, struct _stVector *);
    int (*pfnTangent)(int, struct _stVector *);
};

union _tduRefRes {
    unsigned int Id;
    struct _tdstBlockResourceMem* pstPtr;
};

struct _SND_tdstBlockEvent {
    unsigned int Id;
    int eType;
    union {
        struct {
            union _tduRefRes uResource;
            struct {
                int rDelta;
            } stDeTune;
        } stPlay;
        struct {
            union _SND_tduRefEvt uEvt;
        } stStop;
        struct {
            union _SND_tduRefEvt uEvtStop;
            union _SND_tduRefEvt uEvtGo;
        } stStopNGo;
        struct {
            union _SND_tduRefEvt uEvtStop;
            union _SND_tduRefEvt uEvtGo;
            int iTime;
        } stStopNGoFade;
        struct {
            union _tduRefRes uResource;
            int CoefA;
            int CoefB;
            struct {
                int rDelta;
            } stDeTune;
        } stExtraParam;
        struct {
            union _tduRefRes uResource;
            int rtCoefPitch;
            int rtCoefVol;
            int rtCoefPan;
        } stExtraAll;
        struct {
            int iIdEffect;
        } stEffect;
        struct {
            int bConcernWithObjectType;
            int lNewVolume;
        } stChangeVolume;
    } uParams;
    int bStopable : 1;
    int bDynamic : 1;
};

struct stMusicMarkerSlot {
    char szName[32];
    char *szBuffer;
    int iBufferSize;
};

/* answer of SND_fn_iInitSound: whether the sound programs (Drivers\themeprog.hxc) are there */
#define C_iSoundIsInit    3
#define C_iSoundIsNotInit -1

#endif
