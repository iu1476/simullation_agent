#ifndef resEnumeration_h
#define resEnumeration_h

// Begin local includes
#include <resField.h>
#include <resTypes.h>
#include <typTypeTag.h>

#include <clsUid.h>

// Forward declarations
class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;

class resEnumeration : public resField
{
public:
    resEnumeration(const resFieldDescriptionShortcut& description);
    resEnumeration(const resFieldDescriptionShortcut& description,
        resFieldDataEnm fieldData);

    resEnumeration(resFieldDescription* description);
    resEnumeration(resFieldDescription* description,
        resFieldDataEnm fieldData);

    resEnumeration();
    ~resEnumeration();

    void Allocate();

    resResultEnm& operator[](const int i);
    resResultEnm  operator[](const int i) const;

    resResultEnm& Get(const int i);
    resResultEnm ConstGet(const int i) const;

    void SetEnumeration(resFieldDataEnm fieldData);
    inline const resFieldDataEnm& ConstEnumeration() const;

    virtual resField* Copy() const;
    virtual typTypeTag DynTypeId() const;
    static typTypeTag TypeId();

    // Database interface
    static void* Ctor(clsReadVisitor& rv);
    resEnumeration(const clsReadVisitor& rv);
    virtual void DBWrite(const clsWriteVisitor& wv) const;
    static void InitializeMetadata(clsClassRegistrar& reg);

    bool operator== (const resEnumeration& rhs) const;
    bool operator== (const odiKFieldData& rhs) const;

    resField* UnaryNegative() const;
    resField* opPower(const float exponent) const;
    resField* opAbs() const;
    resField* opAmplitude() const;
    resField* opPhase() const;
    resField* opReal() const;
    resField* opImag() const;

    resField* ComplexAtPhase(const float phaseAngle) const;

private:
    resFieldDataEnm Enumeration();

    resEnumeration& operator=(const resEnumeration&);

    resFieldDataEnm fieldData;

    clsUid m_ClsUid;
};

inline const resFieldDataEnm&
resEnumeration::ConstEnumeration() const
{
    return fieldData;
}

#endif