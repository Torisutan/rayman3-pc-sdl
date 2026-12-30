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

class CPulledBox
{
public:
    virtual void fv_vPull(CWaveBlock &ro_Data, unsigned int uiUnknown, int *pi_End) = 0;
};

class CPullingBox
{
public:
    void f_vConnect(CPulledBox *po_Source) { fv_vConnectIn(po_Source, 0, 0); }
    virtual void fv_vConnectIn(CPulledBox *po_Source, unsigned int uiUnknown, unsigned int uiUnknown2) = 0;
};

class CUnknownSmp13 : public CPulledBox, public CPullingBox
{
public:
    CUnknownSmp13(unsigned int uiNbSamples) : m_uiUnknown8(0xFFFFFFFF), m_uiNbSamples(uiNbSamples), m_poSource(NULL) {}
    ~CUnknownSmp13() {}
    virtual void fv_vPull(CWaveBlock &ro_Data, unsigned int uiUnknown, int *pi_End);
    virtual void fv_vConnectIn(CPulledBox *po_Source, unsigned int uiUnknown, unsigned int uiUnknown2);
    unsigned int  m_uiUnknown8;
    unsigned int  m_uiNbSamples;
    CPulledBox *m_poSource;
};

class CUnknownSmp14 : public CPullingBox, public CPulledBox
{
public:
    CUnknownSmp14(unsigned int uiNbSamples) : m_uiUnknown8(0xFFFFFFFF), m_uiNbSamples(uiNbSamples), m_bDone(false), m_poSource(NULL) {}
    ~CUnknownSmp14();

    void f_vUnknownReset(unsigned int uiNbSamples)
    {
        m_uiNbSamples = uiNbSamples;
        m_bDone = false;
    }
    virtual void fv_vConnectIn(CPulledBox *po_Source, unsigned int uiUnknown, unsigned int uiUnknown2);
    virtual void fv_vPull(CWaveBlock &ro_Data, unsigned int uiUnknown, int *pi_End);
    unsigned int  m_uiUnknown8;
    unsigned int  m_uiNbSamples;
    bool          m_bDone;
    CPulledBox *m_poSource;
};

class CUnknownSmp3 : public CPulledBox, public CPullingBox
{
public:
    CUnknownSmp3(const sSampleFormat &ro_Format, unsigned int uiNbSamples, unsigned int uiNbBlocks);
    ~CUnknownSmp3();
    virtual void fv_vPull(CWaveBlock &ro_Data, unsigned int uiUnknown, int *pi_End);
    virtual void fv_vConnectIn(CPulledBox *po_Source, unsigned int uiUnknown, unsigned int uiUnknown2);
    void FUN_0042bdc0(CWaveBlock &ro_Data, unsigned int uiSize);
    bool FUN_0042be40(void);

    void f_vUnknownReset(void)
    {
        m_p_ucRead = m_p_ucBuffer;
        m_p_ucWrite = m_p_ucBuffer;
        m_uiNbBytes = 0;
        m_bEnd = false;
    }
    unsigned int      m_uiUnknown8;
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

class CUnknownMpeg0
{
public:
    virtual ~CUnknownMpeg0() {}
    virtual unsigned int fv_uiRead(void *pv_Data, unsigned int uiSize) = 0;
};

class CUnknownMpeg1 : public CUnknownMpeg0
{
public:
    SND_M_UsndNewDelete
    CUnknownMpeg1(CSrcFlow *po_Flow);
    virtual unsigned int fv_uiRead(void *pv_Data, unsigned int uiSize);
    CSrcFlow *m_poFlow;
};

class CUnknownMpeg2
{
public:
    SND_M_UsndNewDelete
    CUnknownMpeg2(void);
    ~CUnknownMpeg2();
    bool FUN_00433450(CUnknownMpeg0 *po_Reader, unsigned int uiUnknown);
    unsigned int FUN_004335d0(void *pv_Data, unsigned int uiNbChannels);
    void FUN_00433a40(void);
    bool              m_bOpen;
    int               m_iUnknown4;
    Crc16 *m_poCrc;
    SynthesisFilter *m_poFilter1;
    SynthesisFilter *m_poFilter2;
    Obuffer *m_poBuffer;
    LayerIII_Decoder *m_poLayer3;
    e_mode               m_iMode;
    unsigned int      m_uiLayer;
    Ibitstream *m_poStream;
    Header *m_poHeader;
    e_channels               m_iChannels;
    bool              m_bEnd;
    MPEG_Args  m_oArgs;
    MPEG_Args *m_poArgs;
};

class CUnknownMpeg3 : public CPulledBox
{
public:
    SND_M_UsndNewDelete
    CUnknownMpeg3(CSrcFlow *po_Flow, const sSampleFormat &ro_Format, unsigned int uiNbSamples);
    virtual ~CUnknownMpeg3();
    void FUN_0042bc80(CSrcFlow *po_Flow, unsigned int uiNbSamples);
    virtual void fv_vPull(CWaveBlock &ro_Data, unsigned int uiUnknown, int *pi_End);
    CUnknownMpeg2 *m_poDecoder;
    CUnknownMpeg1 *m_poReader;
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
    virtual void fv_vPull(CWaveBlock &ro_Data, unsigned int uiUnknown, int *pi_End);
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
    virtual void fv_vPull(CWaveBlock &ro_Data, unsigned int uiUnknown, int *pi_End);
    virtual unsigned int fv_uiSetPos(unsigned int uiPos);
    CAdpcmDecoder *m_poDecoder;
    unsigned int    m_uiNbSamples;
    unsigned int    m_uiPos;
    sSampleFormat    m_oFormat;
    CAdpcmReader *m_poReader;
    CSrcFlow       *m_poFlow;
};

class CUnknownMpeg4 : public CBaseSource
{
public:
    CUnknownMpeg4(CSrcFlow *po_Flow, const sSampleFormat &ro_Format, unsigned int uiNbSamples, unsigned int uiSkip);
    virtual ~CUnknownMpeg4();
    virtual void fv_vPull(CWaveBlock &ro_Data, unsigned int uiUnknown, int *pi_End);
    virtual unsigned int fv_uiSetPos(unsigned int uiPos);
    unsigned int  m_uiNbSamples;
    unsigned int  m_uiSkip;
    unsigned int  m_uiStart;
    CUnknownSmp3  m_oBuffer;
    CUnknownSmp14 m_oSkip;
    CUnknownSmp13 m_oBlocks;
    CUnknownMpeg3 m_oMpeg;
    CSrcFlow     *m_poFlow;
};

class CMpegSource : public CBaseSource
{
public:
    CMpegSource(const sSampleFormat &ro_Format, CSrcFlow *po_Flow, unsigned int uiNbSamples, unsigned int uiPos, unsigned int uiSkip);
    virtual ~CMpegSource();
    virtual void fv_vPull(CWaveBlock &ro_Data, unsigned int uiUnknown, int *pi_End);
    virtual unsigned int fv_uiSetPos(unsigned int uiPos);
    unsigned int   m_uiNbSamples;
    unsigned int   m_uiSkip;
    unsigned int   m_uiPos;
    CSrcFlow      *m_poFlow;
    sSampleFormat   m_oFormat;
    CUnknownMpeg4 *m_poDecoder;
};

class CUnknownSmp8 : public CPullingBox, public CPulledBox
{
public:
    SND_M_UsndNewDelete
    CUnknownSmp8(const sSampleFormat &ro_Format, unsigned int uiNbSamples);
    ~CUnknownSmp8();
    virtual void fv_vConnectIn(CPulledBox *po_Source, unsigned int uiUnknown, unsigned int uiUnknown2);
    virtual void fv_vPull(CWaveBlock &ro_Data, unsigned int uiUnknown, int *pi_End);
    static void FUN_00419e30(void);
    static void FUN_0041a1a0(void);
    static void FUN_0041a1b0(void);
    void FUN_00419ee0(void);
    void f_vStartReadAhead(void);
    unsigned int FUN_0041a000(void);
    bool FUN_0041a030(void);
    void FUN_0041a060(unsigned char *p_ucDest, unsigned int uiSize);
    void FUN_0041a0c0(unsigned int uiSize);
    unsigned int   m_uiUnknown8;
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
    CUnknownSmp8  *m_poNext;
    static unsigned int  ms_uiCritSect;
    static CUnknownSmp8 *ms_poNew;
    static CUnknownSmp8 *ms_poFirst;
};

class CUnknownSmp9 : public CBaseSource
{
public:
    CUnknownSmp9(const sSampleFormat &ro_Format, unsigned int uiNbSamples, CBaseSource *po_Source);
    virtual void fv_vPull(CWaveBlock &ro_Data, unsigned int uiUnknown, int *pi_End);
    virtual ~CUnknownSmp9();
    virtual unsigned int fv_uiSetPos(unsigned int uiPos);
    void FUN_0041a350(void);
    const sSampleFormat &FUN_0041a450(void);
    bool FUN_0041a520(void);
    void FUN_0041a550(unsigned char *p_ucDest, unsigned int uiSize);
    void FUN_0041a5b0(unsigned int uiSize);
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
    CUnknownSmp9  *m_poNext;
    static unsigned int  ms_uiCritSect;
    static CUnknownSmp9 *ms_poNew;
    static CUnknownSmp9 *ms_poFirst;
    static bool          ms_bThread;
};

class CSimpleTriggerBox : public CPullingBox, public CPulledBox
{
public:
    SND_M_UsndNewDelete
    CSimpleTriggerBox(void);
    ~CSimpleTriggerBox();
    virtual void fv_vConnectIn(CPulledBox *po_Source, unsigned int uiUnknown, unsigned int uiUnknown2);
    virtual void fv_vPull(CWaveBlock &ro_Data, unsigned int uiUnknown, int *pi_End);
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
    unsigned int  m_uiUnknown;
    unsigned int  m_uiMarkerPos;
    void         *m_pvMarkerParam;
    void         *m_pvEndParam;
};

class CReadAheadBox : public CPullingBox, public CPulledBox
{
public:
    unsigned int f_uiGetNbSamplesAhead(void) { return m_poBuffer->FUN_0041a000(); }
    SND_M_UsndNewDelete
    CReadAheadBox(const sSampleFormat &ro_Format, unsigned int uiNbSamples) : m_poBuffer(new CUnknownSmp8(ro_Format, uiNbSamples)) {}
    ~CReadAheadBox() { m_poBuffer->FUN_00419ee0(); }
    virtual void fv_vConnectIn(CPulledBox *po_Source, unsigned int uiUnknown, unsigned int uiUnknown2) { m_poBuffer->fv_vConnectIn(po_Source, uiUnknown, uiUnknown2); }
    virtual void fv_vPull(CWaveBlock &ro_Data, unsigned int uiUnknown, int *pi_End) { m_poBuffer->fv_vPull(ro_Data, uiUnknown, pi_End); }
    CUnknownSmp8 *m_poBuffer;
};

class CReadAheadSource : public CBaseSource
{
public:
    CReadAheadSource(const sSampleFormat &ro_Format, unsigned int uiNbSamples, CBaseSource *po_Source) : m_poBuffer(new CUnknownSmp9(ro_Format, uiNbSamples, po_Source)) {}
    virtual ~CReadAheadSource() { m_poBuffer->FUN_0041a350(); }
    virtual void fv_vPull(CWaveBlock &ro_Data, unsigned int uiUnknown, int *pi_End) { m_poBuffer->fv_vPull(ro_Data, uiUnknown, pi_End); }
    virtual unsigned int fv_uiSetPos(unsigned int uiPos) { return m_poBuffer->fv_uiSetPos(uiPos); }
    const sSampleFormat &f_roGetFormat(void) { return m_poBuffer->FUN_0041a450(); }
    CUnknownSmp9 *m_poBuffer;
};

void FUN_00433320(short *p_wDest, const float *p_fSource, unsigned int uiNb);
void FUN_00433390(short *p_wDest, const float *p_fSource, unsigned int uiNb);
}

inline bool Ibitstream::read(void *pv_Data, unsigned int uiSize, unsigned int *p_uiNbRead)
{
    if (!m_poReader)
        return false;
    *p_uiNbRead = m_poReader->fv_uiRead(pv_Data, uiSize);
    return *p_uiNbRead == uiSize;

}

#endif
