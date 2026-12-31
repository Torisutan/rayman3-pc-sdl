#ifndef SND_SNDSAMPLEDATA_HPP
#define SND_SNDSAMPLEDATA_HPP

#include "SND/maplay.hpp"
#include "SND/sndflow.hpp"

namespace usnd
{
class CNotifTarget;

struct sSampleFormat
{
    sSampleFormat(void) : m_iFormat(0), m_uiNbChannels(0), m_uiFrequency(0), m_ucNbBits(0), m_uwNbBlockBytes(0) {}
    sSampleFormat(int iFormat, unsigned char ucNbChannels, unsigned int uiFrequency, unsigned char ucNbBits, unsigned short uwNbBlockBytes)
        : m_iFormat(iFormat), m_uiNbChannels(ucNbChannels), m_uiFrequency(uiFrequency), m_ucNbBits(ucNbBits), m_uwNbBlockBytes(uwNbBlockBytes) {}
    static const int ms_iFormatPcm;
    static const int ms_iFormatAdpcm;
    static const int ms_iFormatMpeg;
    int            m_iFormat;
    unsigned int   m_uiNbChannels;
    unsigned int   m_uiFrequency;
    unsigned char  m_ucNbBits;
    unsigned short m_uwNbBlockBytes;
};

struct CWaveBlock
{
    void                   *m_pvData;
    unsigned int            m_uiNbSamples;
    unsigned int f_uiGet(void) { return m_uiNbSamples; }
    void *f_pvGetData(void) const { return m_pvData; }
    void *f_pvGetSample(unsigned int uiSample) const { return (unsigned char *)m_pvData + m_p_stFormat->m_uwNbBlockBytes * uiSample; }
    const sSampleFormat &f_roGetFormat(void) const { return *m_p_stFormat; }
    CWaveBlock(void) {}
    CWaveBlock(void *pv_Data, const sSampleFormat &ro_Format, unsigned int uiNbSamples)
        : m_pvData(pv_Data), m_uiNbSamples(uiNbSamples), m_p_stFormat(&ro_Format) {}
    const sSampleFormat *m_p_stFormat;
};

/* The samples of a stream go through a chain of boxes: each pulls them from the one it is connected to. A box may have
 * several outputs and inputs; none has. */

/* pi_End */
enum
{
    E_PullMore = 0,
    E_PullEnd = 1,          /* these were the last samples */
    E_PullLate = 2          /* the samples that come next are not read yet */
};

class CPulledBox
{
public:
    virtual void fv_vPull(CWaveBlock &ro_Data, unsigned int uiOutput, int *pi_End) = 0;
};

#define C_uiNoOutput 0xFFFFFFFFU

class CPullingBox
{
public:
    void f_vConnect(CPulledBox *po_Source) { fv_vConnectIn(po_Source, 0, 0); }
    virtual void fv_vConnectIn(CPulledBox *po_Source, unsigned int uiOutput, unsigned int uiInput) = 0;
};

/* pulls no more than a given number of samples at once */
class CBlockBox : public CPulledBox, public CPullingBox
{
public:
    CBlockBox(unsigned int uiNbSamples) : m_uiSourceOutput(C_uiNoOutput), m_uiNbSamples(uiNbSamples), m_poSource(NULL) {}
    ~CBlockBox() {}
    virtual void fv_vPull(CWaveBlock &ro_Data, unsigned int uiOutput, int *pi_End);
    virtual void fv_vConnectIn(CPulledBox *po_Source, unsigned int uiOutput, unsigned int uiInput);
    unsigned int  m_uiSourceOutput;
    unsigned int  m_uiNbSamples;
    CPulledBox *m_poSource;
};

/* leaves out the first samples */
class CSkipBox : public CPullingBox, public CPulledBox
{
public:
    CSkipBox(unsigned int uiNbSamples) : m_uiSourceOutput(C_uiNoOutput), m_uiNbSamples(uiNbSamples), m_bDone(false), m_poSource(NULL) {}
    ~CSkipBox();

    void f_vUnknownReset(unsigned int uiNbSamples)
    {
        m_uiNbSamples = uiNbSamples;
        m_bDone = false;
    }
    virtual void fv_vConnectIn(CPulledBox *po_Source, unsigned int uiOutput, unsigned int uiInput);
    virtual void fv_vPull(CWaveBlock &ro_Data, unsigned int uiOutput, int *pi_End);
    unsigned int  m_uiSourceOutput;
    unsigned int  m_uiNbSamples;
    bool          m_bDone;
    CPulledBox *m_poSource;
};

/* a few blocks, filled when they are needed */
class CBufferBox : public CPulledBox, public CPullingBox
{
public:
    CBufferBox(const sSampleFormat &ro_Format, unsigned int uiNbSamples, unsigned int uiNbBlocks);
    ~CBufferBox();
    virtual void fv_vPull(CWaveBlock &ro_Data, unsigned int uiOutput, int *pi_End);
    virtual void fv_vConnectIn(CPulledBox *po_Source, unsigned int uiOutput, unsigned int uiInput);
    void FUN_0042bdc0(CWaveBlock &ro_Data, unsigned int uiSize);
    bool FUN_0042be40(void);

    void f_vUnknownReset(void)
    {
        m_p_ucRead = m_p_ucBuffer;
        m_p_ucWrite = m_p_ucBuffer;
        m_uiNbBytes = 0;
        m_bEnd = false;
    }
    unsigned int      m_uiSourceOutput;
    unsigned int      m_uiNbSamples;
    unsigned int      m_uiNbBlocks;
    unsigned char    *m_p_ucBuffer;
    unsigned char    *m_p_ucEnd;
    unsigned char    *m_p_ucRead;
    unsigned char    *m_p_ucWrite;
    unsigned int      m_uiNbBytes;
    bool              m_bEnd;
    sSampleFormat  m_oFormat;
    CPulledBox *m_poSource;
};

class CMpegInput
{
public:
    virtual ~CMpegInput() {}
    virtual unsigned int fv_uiRead(void *pv_Data, unsigned int uiSize) = 0;
};

class CMpegFlowInput : public CMpegInput
{
public:
    SND_M_UsndNewDelete
    CMpegFlowInput(CSrcFlow *po_Flow);
    virtual unsigned int fv_uiRead(void *pv_Data, unsigned int uiSize);
    CSrcFlow *m_poFlow;
};

/* samples of a frame; of MPEG 2 with its low frequencies it is half */
#define SND_C_uiNbMpegFrameSamples 1152

class CMpegDecoder
{
public:
    SND_M_UsndNewDelete
    CMpegDecoder(void);
    bool f_bOpenStream(CMpegInput *po_Input, unsigned int uiNbSamples);
    unsigned int f_uiDecodeFrame(void *pv_Data, unsigned int uiNbChannels);
    void f_vCloseStream(void);

private:
    void f_vSetLayer(unsigned int uiLayer);
    void f_vDecodeSubbands(void);

    Crc16            *m_poCrc;
    SynthesisFilter  *m_poFilter1;
    SynthesisFilter  *m_poFilter2;      /* of the right channel */
    Obuffer          *m_poBuffer;
    LayerIII_Decoder *m_poLayer3;
    unsigned int      m_uiLayer;
    Ibitstream       *m_poStream;
    Header           *m_poHeader;
    e_channels        m_iChannels;
    bool              m_bEnd;
};

class CMpegBox : public CPulledBox
{
public:
    SND_M_UsndNewDelete
    CMpegBox(CSrcFlow *po_Flow, const sSampleFormat &ro_Format, unsigned int uiNbSamples);
    virtual ~CMpegBox();
    void f_vRestart(CSrcFlow *po_Flow, unsigned int uiNbSamples);
    virtual void fv_vPull(CWaveBlock &ro_Data, unsigned int uiOutput, int *pi_End);
    CMpegDecoder *m_poDecoder;
    CMpegFlowInput *m_poReader;
    unsigned int      m_uiNbSamples;
    unsigned int      m_uiPos;
};

class CBaseSource : public CPulledBox
{
public:
    SND_M_UsndNewDelete
    virtual ~CBaseSource() {}
    virtual unsigned int fv_uiSetPos(unsigned int uiPos) { return 0; }
};

class CPcmSource : public CBaseSource
{
public:
    CPcmSource(const sSampleFormat &ro_Format, CSrcFlow *po_Flow, unsigned int uiNbSamples, unsigned int uiPos);
    virtual ~CPcmSource();
    virtual void fv_vPull(CWaveBlock &ro_Data, unsigned int uiOutput, int *pi_End);
    virtual unsigned int fv_uiSetPos(unsigned int uiPos);
    unsigned int m_uiNbSamples;
    unsigned int m_uiPos;
    sSampleFormat m_oFormat;
    CSrcFlow    *m_poFlow;
};

class CAdpcmReader
{
public:
    SND_M_UsndNewDelete
    CAdpcmReader(CSrcFlow *po_Flow, unsigned int uiSize);
    ~CAdpcmReader();
    unsigned int f_uiReadData(void *pv_Data, unsigned int uiSize);
    unsigned int f_uiGetDataSize(void);
    unsigned int f_uiGetDataPos(void);
    unsigned int f_uiSetDataPos(unsigned int uiPos);
    CSrcFlow    *m_poFlow;
    unsigned int m_uiStart;
    unsigned int m_uiSize;
    unsigned int m_uiPos;
};

struct sAdpcmFormat
{
    unsigned short m_uwNbBits;
    unsigned short m_uwNbChannels;
    unsigned int   m_uiFrequency;
};

struct sAdpcmSamples
{
    unsigned int m_uiNb;
    void        *m_pvData;
};

struct sAdpcmHeader
{
    unsigned int m_uiVersion;
    unsigned int m_uiNbSamples;
    unsigned int m_uiNbBlocks;
    unsigned int m_uiNbLastValues;
    unsigned int m_uiNbBlockValues;
    unsigned int m_uiNbStateBlocks;
    unsigned int m_uiFrequency;
    unsigned int m_uiStereoMode;
    unsigned int m_uiNotUsed;
    unsigned int m_uiNbBits;
    unsigned int m_uiType;
    unsigned int m_uiNbChannels;
};

struct sAdpcmParams
{
    unsigned int m_uiVersion;
    unsigned int m_uiType;
    unsigned int m_uiNbValues;
    unsigned int m_uiNbChannels;
    unsigned int m_uiStereoMode;
    unsigned int m_uiNbBits;
    unsigned int m_uiNbBlockValues;
    unsigned int m_uiNbStateBlocks;
};

struct sAdpcmState
{
    int   m_iNotUsed0;
    int   m_iStep;
    int   m_iLastZeros;
    int   m_iLastZeros2;
    short m_wPoleCoef1;
    short m_wPoleCoef2;
    int   m_iNotUsed14;
    short m_a4_wZeroCoef[4];
    short m_a4_wReconstructed[4];
    short m_a5_wDifference[5];
};

struct sAdpcmBlock
{
    unsigned int m_uiSize;
    void        *m_pvData;
};

class CAdpcmDecoder
{
public:
    /* what f_iReadBlock and f_iDecodeSamples return; m_iState is E_Ok, E_Paused or E_Finished */
    enum eResult
    {
        E_Error = -1,
        E_Ok = 0,
        E_Paused = 1,
        E_Finished = 2,
        E_End = 4,
        E_NearEnd = 5,
        E_NoData = 6
    };
    /* m_uiType */
    enum eType
    {
        E_4Bits = 1,
        E_6Bits = 3
    };
    /* m_uiStereoMode */
    enum eStereoMode
    {
        E_LeftRight = 0,
        E_SumDifference = 1
    };
    enum
    {
        E_Version = 8
    };
    SND_M_UsndNewDelete
    CAdpcmDecoder(CAdpcmReader *po_Reader);
    ~CAdpcmDecoder();
    bool f_bSetFormat(sAdpcmFormat *p_stFormat);
    void f_vResetDecoder(void);
    bool f_bStartDecoding(void);
    void f_vSetSamplePos(unsigned int uiPos);
    unsigned int f_uiGetSamplePos(void);
    unsigned int f_uiSetBytePos(unsigned int uiPos);
    int f_iReadBlock(sAdpcmBlock *p_stDest, unsigned int *p_uiNbRead, void *pv_NotUsed);
    int f_iDecodeSamples(sAdpcmSamples *p_stDest, unsigned int *p_uiNbDone, int iNotUsed);
    bool f_bDecodeBlock(unsigned int uiSize);
    CAdpcmReader *m_poReader;
    sAdpcmHeader  m_stHeader;
    sAdpcmParams *m_p_stParams;
    sAdpcmState *m_p_stStates;
    bool            m_bNotUsed;
    sAdpcmBlock  m_stBlock;
    unsigned int    m_uiNbSamples;
    void           *m_pvSamples;
    int             m_iState;
    sAdpcmFormat  m_stFormat;
    void           *m_pvDecoded;
    unsigned int    m_uiDecodedSize;
    void           *m_pvCodes;
    unsigned int    m_uiCodesSize;
    unsigned int    m_uiNbPartBytes;
    unsigned char  *m_p_ucPart;
    unsigned int    m_uiNbSampleBytes;
    bool            m_bHeaderRead;
    bool            m_bStateRead;
    unsigned int    m_uiBlock;
    unsigned int    m_uiStateBlock;
    char            m_a48_cNotUsed[48];
    unsigned int    m_uiPos;
    bool            m_bPosSet;
    int             m_iNbSkip;
    int             m_iResultAtEnd;
};

class CAdpcmSource : public CBaseSource
{
public:
    CAdpcmSource(const sSampleFormat &ro_Format, CSrcFlow *po_Flow, unsigned int uiNbSamples, unsigned int uiNotUsed, int iDataSize);
    virtual ~CAdpcmSource();
    virtual void fv_vPull(CWaveBlock &ro_Data, unsigned int uiOutput, int *pi_End);
    virtual unsigned int fv_uiSetPos(unsigned int uiPos);
    CAdpcmDecoder *m_poDecoder;
    unsigned int    m_uiNbSamples;
    unsigned int    m_uiPos;
    sSampleFormat    m_oFormat;
    CAdpcmReader *m_poReader;
    CSrcFlow       *m_poFlow;
};

class CMpegChain : public CBaseSource
{
public:
    CMpegChain(CSrcFlow *po_Flow, const sSampleFormat &ro_Format, unsigned int uiNbSamples, unsigned int uiSkip);
    virtual ~CMpegChain();
    virtual void fv_vPull(CWaveBlock &ro_Data, unsigned int uiOutput, int *pi_End);
    virtual unsigned int fv_uiSetPos(unsigned int uiPos);
    unsigned int  m_uiNbSamples;
    unsigned int  m_uiSkip;
    unsigned int  m_uiStart;
    CBufferBox  m_oBuffer;
    CSkipBox m_oSkip;
    CBlockBox m_oBlocks;
    CMpegBox m_oMpeg;
    CSrcFlow     *m_poFlow;
};

class CMpegSource : public CBaseSource
{
public:
    CMpegSource(const sSampleFormat &ro_Format, CSrcFlow *po_Flow, unsigned int uiNbSamples, unsigned int uiPos, unsigned int uiSkip);
    virtual ~CMpegSource();
    virtual void fv_vPull(CWaveBlock &ro_Data, unsigned int uiOutput, int *pi_End);
    virtual unsigned int fv_uiSetPos(unsigned int uiPos);
    unsigned int   m_uiNbSamples;
    unsigned int   m_uiSkip;
    unsigned int   m_uiPos;
    CSrcFlow      *m_poFlow;
    sSampleFormat   m_oFormat;
    CMpegChain *m_poDecoder;
};

/* a ring of samples, filled ahead by fs_vReadAheadAll; m_bToDelete: its owner is gone, fs_vReadAheadAll deletes it */
class CReadAheadBuffer : public CPullingBox, public CPulledBox
{
public:
    SND_M_UsndNewDelete
    CReadAheadBuffer(const sSampleFormat &ro_Format, unsigned int uiNbSamples);
    ~CReadAheadBuffer();
    virtual void fv_vConnectIn(CPulledBox *po_Source, unsigned int uiOutput, unsigned int uiInput);
    virtual void fv_vPull(CWaveBlock &ro_Data, unsigned int uiOutput, int *pi_End);
    static void fs_vReadAheadAll(void);
    static void fs_vInitReadAhead(void);
    static void fs_vDesInitReadAhead(void);
    void f_vDeleteLater(void);
    void f_vStartReadAhead(void);
    unsigned int f_uiGetNbBufferedSamples(void);
    bool f_bReadAhead(void);
    void f_vCopyOut(unsigned char *p_ucDest, unsigned int uiSize);
    void f_vFill(unsigned int uiSize);
    unsigned int   m_uiSourceOutput;
    unsigned char *m_p_ucBuffer;
    unsigned char *m_p_ucEnd;
    unsigned char *m_p_ucRead;
    unsigned char *m_p_ucWrite;
    unsigned int   m_uiNbBytes;
    bool           m_bEnd;
    bool           m_bToDelete;
    unsigned int   m_uiCritSect;
    sSampleFormat   m_oFormat;
    CPulledBox  *m_poSource;
    CReadAheadBuffer  *m_poNext;
    static unsigned int  ms_uiCritSect;
    static CReadAheadBuffer *ms_poNew;
    static CReadAheadBuffer *ms_poFirst;
};

#define C_uiNoNewPos 0xFFFFFFFFU     /* m_uiPos */

class CReadAheadThreadBuffer : public CBaseSource
{
public:
    CReadAheadThreadBuffer(const sSampleFormat &ro_Format, unsigned int uiNbSamples, CBaseSource *po_Source);
    virtual void fv_vPull(CWaveBlock &ro_Data, unsigned int uiOutput, int *pi_End);
    virtual ~CReadAheadThreadBuffer();
    virtual unsigned int fv_uiSetPos(unsigned int uiPos);
    void f_vAskToDelete(void);
    const sSampleFormat &f_roGetBufferFormat(void);
    bool f_bUpdateBuffer(void);
    void f_vTakeBytes(unsigned char *p_ucDest, unsigned int uiSize);
    void f_vFillBytes(unsigned int uiSize);
    unsigned int   m_uiCritSect;
    unsigned char *m_p_ucBuffer;
    unsigned char *m_p_ucEnd;
    unsigned char *m_p_ucRead;
    unsigned char *m_p_ucWrite;
    unsigned int   m_uiNbBytes;
    bool           m_bEnd;
    bool           m_bToDelete;
    unsigned int   m_uiPos;
    CBaseSource  *m_poSource;
    sSampleFormat   m_oFormat;
    CReadAheadThreadBuffer  *m_poNext;
    static unsigned int  ms_uiCritSect;     /* of the list */
    static CReadAheadThreadBuffer *ms_poNew;
    static CReadAheadThreadBuffer *ms_poFirst;
    static bool          ms_bThread;
};

class CSimpleTriggerBox : public CPullingBox, public CPulledBox
{
public:
    SND_M_UsndNewDelete
    CSimpleTriggerBox(void);
    ~CSimpleTriggerBox();
    virtual void fv_vConnectIn(CPulledBox *po_Source, unsigned int uiOutput, unsigned int uiInput);
    virtual void fv_vPull(CWaveBlock &ro_Data, unsigned int uiOutput, int *pi_End);
    void f_vSetCurPos(unsigned int uiPos);
    unsigned int f_uiGetCurPos(void);
    unsigned int f_uiGetPulledSamples(void);
    void f_vSetEndNotif(CNotifTarget *po_Target, void *pv_Param);
    void f_vSetNotifPos(unsigned int uiPos, CNotifTarget *po_Target, void *pv_Param);
    CNotifTarget *m_poEndTarget;
    CNotifTarget *m_poMarkerTarget;
    CPulledBox *m_poSource;
    unsigned int  m_uiPos;
    unsigned int  m_uiNbGiven;
    unsigned int  m_uiSourceOutput;
    unsigned int  m_uiMarkerPos;
    void         *m_pvMarkerParam;
    void         *m_pvEndParam;
};

class CReadAheadBox : public CPullingBox, public CPulledBox
{
public:
    unsigned int f_uiGetNbSamplesAhead(void) { return m_poBuffer->f_uiGetNbBufferedSamples(); }
    SND_M_UsndNewDelete
    CReadAheadBox(const sSampleFormat &ro_Format, unsigned int uiNbSamples) : m_poBuffer(new CReadAheadBuffer(ro_Format, uiNbSamples)) {}
    ~CReadAheadBox() { m_poBuffer->f_vDeleteLater(); }
    virtual void fv_vConnectIn(CPulledBox *po_Source, unsigned int uiOutput, unsigned int uiInput) { m_poBuffer->fv_vConnectIn(po_Source, uiOutput, uiInput); }
    virtual void fv_vPull(CWaveBlock &ro_Data, unsigned int uiOutput, int *pi_End) { m_poBuffer->fv_vPull(ro_Data, uiOutput, pi_End); }
    CReadAheadBuffer *m_poBuffer;
};

class CReadAheadSource : public CBaseSource
{
public:
    CReadAheadSource(const sSampleFormat &ro_Format, unsigned int uiNbSamples, CBaseSource *po_Source) : m_poBuffer(new CReadAheadThreadBuffer(ro_Format, uiNbSamples, po_Source)) {}
    virtual ~CReadAheadSource() { m_poBuffer->f_vAskToDelete(); }
    virtual void fv_vPull(CWaveBlock &ro_Data, unsigned int uiOutput, int *pi_End) { m_poBuffer->fv_vPull(ro_Data, uiOutput, pi_End); }
    virtual unsigned int fv_uiSetPos(unsigned int uiPos) { return m_poBuffer->fv_uiSetPos(uiPos); }
    const sSampleFormat &f_roGetFormat(void) { return m_poBuffer->f_roGetBufferFormat(); }
    CReadAheadThreadBuffer *m_poBuffer;
};

}

inline bool Ibitstream::read(void *pv_Data, unsigned int uiSize, unsigned int *p_uiNbRead)
{
    if (!m_poReader)
        return false;
    *p_uiNbRead = m_poReader->fv_uiRead(pv_Data, uiSize);
    return *p_uiNbRead == uiSize;

}

#endif
