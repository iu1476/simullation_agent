#ifndef clsClassMetadata_h
#define clsClassMetadata_h

// Begin local includes

#include <typTypeTag.h>

#include <QString>

#include <clsFieldHandle.h>
#include <clsCtorDtorDefs.h>
#include <clsAttributeType.h>
#include <clsAttributeMetadata.h>
#include <clsMapName2AttrMD.h>
#include <clsIntCOW.h>
#include <clsCollectionType.h>
// End local includes

// Forward declarations
template <class A>
class omiBlockedArray;


#define CLS_ATTR_CHAR(MEMBER) AddAttribute(#MEMBER,cls_CharT)
#define CLS_ATTR_CHAR_I(MEMBER) AddAttribute(clsFieldHandle(#MEMBER,e_ ## MEMBER),cls_CharT,typNONE)

#define CLS_ATTR_UCHAR(MEMBER) AddAttribute(#MEMBER,cls_UCharT)
#define CLS_ATTR_UCHAR_I(MEMBER) AddAttribute(clsFieldHandle(#MEMBER,e_ ## MEMBER),cls_UCharT,typNONE)

#define CLS_ATTR_SHORT(MEMBER) AddAttribute(#MEMBER,cls_ShortT)
#define CLS_ATTR_SHORT_I(MEMBER) AddAttribute(clsFieldHandle(#MEMBER,e_ ## MEMBER),cls_ShortT,typNONE)

#define CLS_ATTR_USHORT(MEMBER) AddAttribute(#MEMBER,cls_UShortT)
#define CLS_ATTR_USHORT_I(MEMBER) AddAttribute(clsFieldHandle(#MEMBER,e_ ## MEMBER),cls_UShortT,typNONE)

#define CLS_ATTR_INT(MEMBER) AddAttribute(#MEMBER,cls_IntT)
#define CLS_ATTR_INT_I(MEMBER) AddAttribute(clsFieldHandle(#MEMBER,e_ ## MEMBER),cls_IntT,typNONE)

#define CLS_ATTR_INT64(MEMBER) AddAttribute(#MEMBER,cls_Int64T)
#define CLS_ATTR_INT64_I(MEMBER) AddAttribute(clsFieldHandle(#MEMBER,e_ ## MEMBER),cls_Int64T,typNONE)

#define CLS_ATTR_UINT(MEMBER) AddAttribute(#MEMBER,cls_UIntT)
#define CLS_ATTR_UINT_I(MEMBER) AddAttribute(clsFieldHandle(#MEMBER,e_ ## MEMBER),cls_UIntT,typNONE)

#define CLS_ATTR_UINT64(MEMBER) AddAttribute(#MEMBER,cls_UInt64T)
#define CLS_ATTR_UINT64_I(MEMBER) AddAttribute(clsFieldHandle(#MEMBER,e_ ## MEMBER),cls_UIntT,typNONE)

#define CLS_ATTR_FLOAT(MEMBER) AddAttribute(#MEMBER,cls_FloatT)
#define CLS_ATTR_FLOAT_I(MEMBER) AddAttribute(clsFieldHandle(#MEMBER,e_ ## MEMBER),cls_FloatT,typNONE)

#define CLS_ATTR_DOUBLE(MEMBER) AddAttribute(#MEMBER,cls_DoubleT)
#define CLS_ATTR_DOUBLE_I(MEMBER) AddAttribute(clsFieldHandle(#MEMBER,e_ ## MEMBER),cls_DoubleT,typNONE)

#define CLS_ATTR_STRING(MEMBER) AddAttribute(#MEMBER,cls_StringT)
#define CLS_ATTR_STRING_I(MEMBER) AddAttribute(clsFieldHandle(#MEMBER,e_ ## MEMBER),cls_StringT,typNONE)

#define CLS_ATTR_TRSTRING(MEMBER) AddAttribute(#MEMBER,cls_TRStringT)
#define CLS_ATTR_TRSTRING_I(MEMBER) AddAttribute(clsFieldHandle(#MEMBER,e_ ## MEMBER),cls_TRStringT,typNONE)

#define CLS_ATTR_BOOL(MEMBER) AddAttribute(#MEMBER,cls_BoolT)
#define CLS_ATTR_BOOL_I(MEMBER) AddAttribute(clsFieldHandle(#MEMBER,e_ ## MEMBER),cls_BoolT,typNONE)

#define CLS_ATTR_ENUM(MEMBER) AddAttribute(#MEMBER,cls_EnumT)
#define CLS_ATTR_ENUM_I(MEMBER) AddAttribute(clsFieldHandle(#MEMBER,e_ ## MEMBER),cls_EnumT,typNONE)

#define CLS_ATTR_ENUM_AS_INT(MEMBER) CLS_ATTR_INT(MEMBER)
#define CLS_ATTR_ENUM_AS_INT_I(MEMBER) CLS_ATTR_INT_I(MEMBER)

#define CLS_ATTR_OBJ(MEMBER,CLASS) AddAttribute(#MEMBER,cls_ObjectT,CLASS::TypeId())
#define CLS_ATTR_OBJ_I(MEMBER,CLASS) AddAttribute(clsFieldHandle(#MEMBER,e_ ## MEMBER),cls_ObjectT,CLASS::TypeId())

#define CLS_ATTR_OBJP(MEMBER,CLASS) CLS_ATTR_OBJ(MEMBER,CLASS)
#define CLS_ATTR_OBJP_I(MEMBER,CLASS) CLS_ATTR_OBJ_I(MEMBER,CLASS)

#define CLS_ATTR_COLOBJ(MEMBER,CLASS,COLTYPE) AddAttribute(#MEMBER,cls_ObjectT,CLASS::TypeId(),COLTYPE)
#define CLS_ATTR_COLOBJ_I(MEMBER,CLASS,COLTYPE) AddAttribute(clsFieldHandle(#MEMBER,e_ ## MEMBER),cls_ObjectT,CLASS::TypeId(),COLTYPE)

#define CLS_ATTR_COW(MEMBER,CLASS) AddAttribute(#MEMBER,cls_ObjectT,CLASS::TypeId())
#define CLS_ATTR_COW_I(MEMBER,CLASS) AddAttribute(clsFieldHandle(#MEMBER,e_ ## MEMBER),cls_ObjectT,CLASS::TypeId())

#define CLS_ATTR_BLOB(MEMBER) AddAttribute(#MEMBER,cls_BlobT,TYP_TIX_clsBlob,cls_ColBlobT)
#define CLS_ATTR_BLOB_I(MEMBER) AddAttribute(clsFieldHandle(#MEMBER,e_ ## MEMBER),cls_BlobT,TYP_TIX_clsBlob,cls_ColBlobT)

class clsAttributeMetadata;
class clsReadVisitor;
class clsWriteVisitor;

class clsClassMetadata
{
    friend class omiBlockedArray<clsClassMetadata>;
public:

    clsClassMetadata(const QString& name,
        typTypeTag cid, int version = 1,
        clsCtor ctor = NULL,
        typTypeTag bcid = typNONE);

    virtual ~clsClassMetadata();

    clsClassMetadata& AddAttribute(const clsFieldHandle& fieldHandle,
        clsAttributeType type,
        typTypeTag cid = typNONE,
        clsCollectionType colType = cls_ColNotACollectionT);

    clsClassMetadata& AddDtor(clsDtor dtor);
    clsClassMetadata& AddTableExtentQuantum(int extentQuantum);

    inline typTypeTag ClassID() const { return m_ClassID; };
    inline typTypeTag BaseClassID() const { return m_BaseClassID; };
    inline int TableExtentQuantum() const { return m_ExtentQuantum; };
    inline const QString& Name() const { return m_Name; };
    inline int GetVersion() const { return m_Version; };
    inline bool HasDtor() const { return m_Dtor != NULL; };

    inline const clsMapName2AttrMD& AttrMDMap(void) const { return m_Map; };

    int MaxFieldID() const;

    // virtual methods to enable template derivation for type safe method forwarding
    virtual void DBWrite(const void* ptr, const clsWriteVisitor& wv) const;
    virtual void Delete(void* ptr) const;
    virtual void DeleteCow(clsIntCOW*) const;
    virtual void* Ctor(const clsReadVisitor& rv) const;


private:
    // Disabled.
    clsClassMetadata& operator= (const clsClassMetadata&);
    clsClassMetadata(const clsClassMetadata&);
    clsClassMetadata();

    QString m_Name; // 8, 1;16, 2
    typTypeTag m_ClassID; // 24, 6
    typTypeTag m_BaseClassID; // 28,7
    clsCtor m_Ctor; // 32, 4
    clsDtor m_Dtor; // 40, 5

    int m_ExtentQuantum; // 48, 12

    int m_Version; // 52, 13
    clsMapName2AttrMD m_Map; // 56
};

#endif