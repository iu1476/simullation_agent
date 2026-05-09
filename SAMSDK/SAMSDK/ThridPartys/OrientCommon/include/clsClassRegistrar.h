#ifndef clsClassRegistrar_h
#define clsClassRegistrar_h

/* -*- mode: c++ -*- */

//
// Includes
//

// Begin local includes

#include <cowCountedHld.h>
#include <cowList.h>

//#include <cow_Map.h>
//#include <cio_Map.h>
//#include <cowList.h>

#include <omiBtree.h>

//#include <cow_MapString2Uint.h>
#include <cowBtreeStringUint.h>

#include <qstring.h>
#include <clsClassMetadata.h>
#include <clsMapClassID2ClassMD.h>

// End local includes

// Forward declarations

//typedef clsClassMetadata* cls_ClassMetadataPtr;
class clsClassMetadataHld : public cowCountedHld<clsClassMetadata>
{
public:
    inline clsClassMetadataHld() : cowCountedHld<clsClassMetadata>(0) {};
    inline clsClassMetadataHld(clsClassMetadata* md) : cowCountedHld<clsClassMetadata>(md) {};
};

COWLIST_DECL(clsClassMetadataHld, clsClassMetadataHldList);

class clsCIDVersion
{
public:
    inline clsCIDVersion() : m_ClassID(typNONE), m_Version(0) {};
    inline clsCIDVersion(typTypeTag cid, int version) : m_ClassID(cid), m_Version(version) {};

    int CompareTo(const clsCIDVersion& other) const;
    typTypeTag GetClassID() { return m_ClassID; }
    int GetVersion() { return m_Version; }
private:
    typTypeTag m_ClassID;
    int m_Version;
};

//COW_MAP_SORTED_ITER_DECL(int, cls_ClassMetadataPtr, cls_MapVersion2ClassMD);
//COW_MAP_ITER_DECL(typTypeTag, cls_MapVersion2ClassMD, cls_MapClassID2MapVersion2ClassMD);

OMIBTREE_DECL(clsCIDVersion, clsClassMetadataHld, clsCIDVersion2ClassMetadataHld);
OMIBTREE_DECL(typTypeTag, clsClassMetadataHld, clsCID2ClassMetadataHld);

//typedef cow_MapString2Uint clsMapClassName2ClassID;
typedef cowBtreeStringUint clsMapClassName2ClassID;

// function pointers for verification functions
class clsClassRegistrar;
typedef void (*clsVerifyIDPtr)(const clsClassRegistrar* reg, const typTypeTag& cid);
typedef void (*clsVerifyIDVerPtr)(const clsClassRegistrar* reg, const typTypeTag& cid, int version);
typedef void (*clsVerifyNamePtr)(const clsClassRegistrar* reg, const QString& name);

class clsClassRegistrar
{
public:
    clsClassRegistrar() {};

    clsClassMetadata& CreateClassMD(const QString& name,
        typTypeTag cid,
        int version,
        clsCtor ctor = NULL,
        typTypeTag bcid = typNONE);

    clsClassMetadata& AddClassMD(clsClassMetadata* md);

    bool ClassIsPresent(const typTypeTag& cid) const;
    const clsClassMetadata& ConstGet(const typTypeTag& cid) const;

    bool ClassVersionIsPresent(typTypeTag cid, int version) const;
    const clsClassMetadata& GetClassMetadata(typTypeTag cid, int version) const;

    bool ClassNameIsPresent(const QString&) const;
    typTypeTag GetClassID(const QString&) const;

    bool InheritanceCheck(const typTypeTag& child_id, const typTypeTag& parent_id) const;
    clsClassMetadataHldList GetMDList() const;
    clsClassMetadataHldList GetHistoryMDList() const;

    // call DeleteCow on metadata within inheriance chain having dtor
    bool  DeleteCow(typTypeTag classID, clsIntCOW*) const;

    //inline const clsMapClassID2ClassMD& Map(void) const { return m_Map; };
    //inline const cls_MapClassID2MapVersion2ClassMD& MapHistory(void) const { return m_MapHistory; };

    int GetLastClassVersionNumber(const typTypeTag& cid) const;

    int GetFirstClassVersionNumberGREQ(const typTypeTag& cid, int versionNumber) const; //look for first version number greater or equal than versionNumber

    int GetPreviousClassVersionNumber(const typTypeTag& cid, int versionNumber) const;

    void DeleteClass(const QString& className, const typTypeTag cid);

    static void SetIDVerificationFunction(clsVerifyIDPtr fnptr);
    static void SetIDVersionVerificationFunction(clsVerifyIDVerPtr fnptr);
    static void SetNameVerificationFunction(clsVerifyNamePtr fnptr);

private:
    clsCID2ClassMetadataHld m_CIDMap; // 0, 0

    clsCIDVersion2ClassMetadataHld m_CIDVerMap; // 32, 4

    clsMapClassName2ClassID m_MapName2ID; // 64, 8

    // Disabled
    clsClassRegistrar(const clsClassRegistrar&);
    clsClassRegistrar& operator=(const clsClassRegistrar&);

    // Verification function pointers, these allow exceptions to be thrown
    static clsVerifyIDPtr cidVerifier;
    static clsVerifyIDVerPtr cidVerVerifier;
    static clsVerifyNamePtr nameVerifier;
};

#endif