#ifndef SND_SNDCOBJECTVARTYPES_HPP
#define SND_SNDCOBJECTVARTYPES_HPP

#include "SND/sndvar.hpp"
#include "SND/sndrestype.hpp"

namespace usnd
{
inline void ReadFromFlow(CSrcFlow &ro_Flow, CUUID &ro_Id)
{
    ro_Id.f_vReadFromFlow(ro_Flow);
}

inline void WriteToFlow(CDestFlow &ro_Flow, const CUUID &ro_Id)
{
    ro_Id.f_vWriteToFlow(ro_Flow);
}

class CObjectVarData : public CVarData
{
public:
    CObjectVarData(const CSndVarType *po_Type);
    CUUID m_oId;
};

class CObjectVarType : public CSndVarType
{
public:
    CObjectVarType(const char *cz_ObjectTypeName);
    SND_M_UsndNewDelete
    const char *f_czGetObjectTypeName(void) const;
    virtual CVarData *fv_poCreateVarData(void) const;
    virtual void fv_vWriteVarDataToFlow(const CVarData &ro_Data, CDestFlow &ro_Flow) const;
    virtual void fv_vReadVarDataFromFlow(CVarData &ro_Data, CSrcFlow &ro_Flow) const;
    virtual CVar *fv_poCreateVar(const char *sz_Name, const CVarData *po_Data) const;
    virtual void fv_vWriteVarValueToFlow(const CVar &ro_Var, CDestFlow &ro_Flow) const;
    virtual void fv_vWriteToFlow(CDestFlow &ro_Flow) const;
    sstring m_oObjectTypeName;
};

typedef smap<const char *, CObjectVarType *, CStringIsLess> CObjectVarTypeMap;

class CObjectVarTypes : public CObjectVarTypeMap
{
public:
    CObjectVarTypes(void);
    ~CObjectVarTypes();
    iterator find(const char *const &cz_Name) { return CObjectVarTypeMap::find(cz_Name); }
    spair<iterator, bool> insert(const char *cz_Name, CObjectVarType *po_Type) { return _Tr.insert(V(cz_Name, po_Type)); }
    static CObjectVarTypes &fs_roGetInst(void);
    const CObjectVarType &f_roGetObjectVarType(const char *cz_Name);
};

class CResIdVarData : public CVarData
{
public:
    CResIdVarData(const CSndVarType *po_Type);
    const CUUID &f_oGetValue(void) const;
    CUUID m_oValue;
};

class CResIdVar : public CVar
{
public:
    CResIdVar(const char *sz_Name);
    const CUUID &f_roGetValue(void) const;
    void f_vSetValue(const CUUID &ro_Value);
    CUUID m_oValue;
};

class CResIdVarType : public CSndVarType
{
public:
    CResIdVarType(void);
    static CResIdVarType &fs_roGetInst(void);
    virtual CVarData *fv_poCreateVarData(void) const;
    virtual void fv_vWriteVarDataToFlow(const CVarData &ro_Data, CDestFlow &ro_Flow) const;
    virtual void fv_vReadVarDataFromFlow(CVarData &ro_Data, CSrcFlow &ro_Flow) const;
    virtual CVar *fv_poCreateVar(const char *sz_Name, const CVarData *po_Data) const;
    virtual void fv_vWriteVarValueToFlow(const CVar &ro_Var, CDestFlow &ro_Flow) const;
};

class CEnumVarData : public CVarData
{
public:
    CEnumVarData(const CSndVarType *po_Type);
    unsigned short f_uwGetValue(void) const;
    unsigned short m_uwValue;
};

class CEnumVar : public CVar
{
public:
    CEnumVar(const char *sz_Name);
    void f_vSetValue(unsigned short uwValue);
    unsigned short m_uwValue;
};

class CEnumVarType : public CSndVarType
{
public:
    CEnumVarType(const char *cz_EnumName);
    SND_M_UsndNewDelete
    const char *f_czGetEnumName(void) const { return m_oEnumName.c_str(); }
    virtual CVarData *fv_poCreateVarData(void) const;
    virtual void fv_vWriteVarDataToFlow(const CVarData &ro_Data, CDestFlow &ro_Flow) const;
    virtual void fv_vReadVarDataFromFlow(CVarData &ro_Data, CSrcFlow &ro_Flow) const;
    virtual CVar *fv_poCreateVar(const char *sz_Name, const CVarData *po_Data) const;
    virtual void fv_vWriteVarValueToFlow(const CVar &ro_Var, CDestFlow &ro_Flow) const;
    virtual void fv_vWriteToFlow(CDestFlow &ro_Flow) const;
    sstring m_oEnumName;
};

typedef smap<const char *, CEnumVarType *, CStringIsLess> CEnumVarTypeMap;

class CEnumVarTypes : public CEnumVarTypeMap
{
public:
    CEnumVarTypes(void);
    ~CEnumVarTypes();
    iterator find(const char *const &cz_Name) { return CEnumVarTypeMap::find(cz_Name); }
    spair<iterator, bool> insert(const char *cz_Name, CEnumVarType *po_Type) { return _Tr.insert(V(cz_Name, po_Type)); }
    static CEnumVarTypes &fs_roGetInst(void);
    const CEnumVarType &f_roGetEnumVarType(const char *cz_Name);
};
}

#endif
