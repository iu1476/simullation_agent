/* -*- mode: c++ -*- */
#ifndef basKeywordBlockIntObj_h
#define basKeywordBlockIntObj_h

// Forward declarations

class basKeywordBlock;

// Begin local includes 

#include <basKeywordBlockShortcut.h>
#include <omuInterfaceObj.h>

// Class definition

class basKeywordBlockIntObj : public omuInterfaceObj
{
public:

    basKeywordBlockIntObj(const basKeywordBlockShortcut&);
    virtual omuPrimitive* Copy() const;
    //virtual omuPrimWrapper* ConstGetWrapper() const;
    virtual ~basKeywordBlockIntObj();

    // Methods

    omuPrimitive* SynchVersions(omuArguments&);
    omuPrimitive* SetParameters(omuArguments&);
    omuPrimitive* Insert(omuArguments&);
    omuPrimitive* Replace(omuArguments&);

    // Members

    omuPrimitive* GetSieBlocksCmd() const;
    omuPrimitive* GetAifBlocksCmd() const;
    omuPrimitive* GetAifTextCmd() const;
    omuPrimitive* GetLastSynchCountCmd() const;
    omuPrimitive* GetEdited() const;

    const basKeywordBlockShortcut& Shortcut() const { return shortcut; }
    const omuShortcut& BaseShortcut() const { return shortcut; }
    static const char* TypeName();

protected:

    // Data members
    basKeywordBlockShortcut shortcut;

private:

    static omuInterfaceObj::methodTable amethods[5];
    static omuInterfaceObj::memberTable amembers[6];
};

#endif