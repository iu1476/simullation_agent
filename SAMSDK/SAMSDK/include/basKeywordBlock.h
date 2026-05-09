/* -*- mode: c++ -*- */
#ifndef basKeywordBlock_h         
#define basKeywordBlock_h

// Includes

// Begin local includes 

#include <omuPrimEnum.h>
#include <cowCOW.h>
#include <typTypeTag.h>
#include <clsxpListString.h>
#include <mdlExtension.h>
#include <clsIntCOW.h>
#include <clsUid.h>

// Forward declarations

class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;

// Class definition

class basKeywordBlock : public mdlExtension
{
public:

    // Enums
    basKeywordBlock();
    ~basKeywordBlock();

    virtual mdlExtension* Copy() const;

    //  Methods  

    virtual void AssertValid() const;      // Consistency checking

    // Data members

    QString aifText;
    clsxpListString sieBlocks;
    clsxpListString aifBlocks;
    double lastSynchCount;
    bool edited;

    // Default data

    // Command strings for data members

    static const char* keywordBlockCmd();
    static const char* aifTextCmd();
    static const char* sieBlocksCmd();
    static const char* aifBlocksCmd();
    static const char* lastSynchCountCmd();
    static const char* editedCmd();

    // Messaging/database interface
    virtual typTypeTag     DynTypeId() const;
    static typTypeTag      TypeId();

public:

    // Messaging/Database interface
    static void CowDtor(clsIntCOW*);
    basKeywordBlock(const clsReadVisitor&);
    virtual void DBWrite(const clsWriteVisitor&) const;
    static void InitializeMetadata(clsClassRegistrar&);
    void NewUid();

private:

    clsUid m_ClsUid;
};

COWCOW2_DECL(basKeywordBlock, cowVirtual);

#endif