/* -*- mode: c++ -*- */
#ifndef odiKPretensionSection_h
#define odiKPretensionSection_h

// Begin Local includes
#include <rgnCRegion.h>
#include <clsxp1DArrayListDouble.h>

class odiKPretensionSection
{
public:
    odiKPretensionSection();
    void AssertValid() const;//consistency check
    ~odiKPretensionSection();
    odiKPretensionSection* Copy() const;
    // ODB database interface
    odiKPretensionSection(const clsReadVisitor& rv);
    static void CowDtor(clsIntCOW* cow);
    static void InitializeMetadata(clsClassRegistrar& reg);
    virtual void DBWrite(const clsWriteVisitor& wv) const;

    virtual typTypeTag DynTypeId() const;
    static typTypeTag TypeId();

    // Data members
    rgnCRegion node;
    rgnCRegion element;
    rgnCRegion surface;
    clsxp1DArrayListDouble normal;
private:

    clsUid m_ClsUid;
};

COWCOW_DECL(odiKPretensionSection);

#endif // #ifndef odiKPretensionSection_h
