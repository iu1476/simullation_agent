/* -*- mode: c++ -*- */
#ifndef kseGSectAssignContProxy_h
#define kseGSectAssignContProxy_h

// Includes

// Begin Local Includes

#include <qryGInclusiveDictProxy.h>
#include <kseGSectionAssignmentProxy.h>

// Forward declarations

class kseGSectionContainerProxy;

// Class definition

class kseGSectAssignContProxy : public qryGInclusiveDictProxy
{
public:
    kseGSectAssignContProxy(const qryGContext& ctx, bool trackRenames = false);
    kseGSectAssignContProxy();
    ~kseGSectAssignContProxy();

    kseGSectionAssignmentProxy* GetSectionAssignment(int i) const;

    /// Called when displayedObject changes
    static void ContextChangeCB(void* clientData, bool isDictValid);

    QString PrimaryObjectPath() const;

    virtual bool IsValid();

    virtual void CheckDict();

protected:

    virtual void SynchRegister();

    virtual void QryHandler(const omuQueryPathMsg*);

    bool MySetValues(const omuPrimitive*);

    void SectionsChanged();

private:
    void ResetProxy();

    static void SectionsCB(void* clientData, bool isDictValid);

    QString primObjPath; // 704, 88; 712, 89
    kseGSectionContainerProxy* sectionsProxy; // 720, 90
    bool sectionProxyRegistered; // 728
};

#endif  // #ifdef kseGSectAssignContProxy_h