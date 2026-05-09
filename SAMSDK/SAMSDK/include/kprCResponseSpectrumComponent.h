#ifndef kprCResponseSpectrumComponent_h
#define kprCResponseSpectrumComponent_h

// Begin local includes
#include <clsxo1DArrayList.h>
#include <cowArrayCOW.h>
#include <clsUid.h>
#include <clsIntCOW.h>
#include <omnFixedString.h>
#include <cowListString.h>

// Forward declarations
class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;

// Class definition

class kprCResponseSpectrumComponent
{
public:

    kprCResponseSpectrumComponent();
    kprCResponseSpectrumComponent* Copy() const;

    void AssertValid() const;

    // Data members
    QString spectrum;
    double x;
    double y;
    double z;
    double scale;
	double timeDuration;

    clsUid m_ClsUid;

    // Static data members
    static inline double scaleDef();
	static inline double timeDurationDef();

	static const char* spectrumCmd();
	static const char* xCmd();
	static const char* yCmd();
	static const char* zCmd();
	static const char* scaleCmd();
	static const char* timeDurationCmd();
	

    // Database interface
    kprCResponseSpectrumComponent(const clsReadVisitor& rv);
    static void* Ctor(clsReadVisitor& rv);
    static void CowDtor(clsIntCOW* cow);
    virtual void DBWrite(const clsWriteVisitor& wv) const;
    static void InitializeMetadata(clsClassRegistrar& reg);

    // Messaging/database interface
    virtual typTypeTag     DynTypeId() const;
    static typTypeTag      TypeId();

};

CLSxo1DARRAYLIST_DECL(kprCResponseSpectrumComponent, kprCResponseSpectrumComponentList)

COWARRAYCOW2_DECL(kprCResponseSpectrumComponent,cowVirtual);

inline double kprCResponseSpectrumComponent::scaleDef() {
    return 1.0;
}


inline double kprCResponseSpectrumComponent::timeDurationDef() {
	return 0.0;
}

#endif
