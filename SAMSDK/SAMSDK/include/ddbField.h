#ifndef ddbField_h
#define ddbField_h

// Begin local includes
#include <resFieldShortcut.h>
#include <resField.h>
#include <QString>
#include <cowCOW.h>
#include <utfResEnum.h>


// Forward declarations
class ddbFieldDescription;
class ddbScalarFloat;
class ddbScalarDouble;
class ddbVectorFloat;
class ddbVectorDouble;
class ddbMatrixFloat;
class ddbMatrixDouble;
class ddbTensorFloat;
class ddbTensorDouble;
class ddbQuaternionFloat;
class ddbQuaternionDouble;
class ddbScalarBool;
class ddbScalarInt;
class odiKFieldData;
class dtuDatumCsys;

class ddbField
{
public:
    ddbField(const resFieldShortcut& shortcut);
    ddbField(resField* field);
    ddbField(const resField& field);
    ddbField(const resFieldCOW& obj);
    ddbField();

    ddbFieldDescription fieldDescription() const;
    resStorageTypeEnm storageType() const;

    void setStorageType(resStorageTypeEnm type);
    int key() const;

    resFieldShortcut Shortcut() const;
    resFieldCOW Object() const;

    void setOrientation(const ddbField& orientation);
    ddbField getOrientation() const;
    // casting operators
    operator ddbScalarFloat() const;
    operator ddbScalarDouble() const;
    operator ddbVectorFloat() const;
    operator ddbVectorDouble() const;
    operator ddbMatrixFloat() const;
    operator ddbMatrixDouble() const;
    operator ddbTensorFloat() const;
    operator ddbTensorDouble() const;
    operator ddbQuaternionFloat() const;
    operator ddbQuaternionDouble() const;
    operator ddbScalarBool() const;
    operator ddbScalarInt() const;

    bool isPair() const;
    ddbField unaryNegative() const;
    ddbField opAbs() const;
    ddbField opAmplitude() const;
    ddbField opPhase() const;
    ddbField opReal() const;
    ddbField opImag() const;

    ddbField getTransformed(const dtuDatumCsys&,
        unsigned int projected22Axis,
        double projectionTolCosine) const;
    ddbField getTransformed(const dtuDatumCsys&,
        const ddbField& partDeformartions,
        unsigned int projected22Axis,
        double projectionTolCosine) const;

protected:

    resFieldShortcut shortcut; // 0
    resFieldCOW field; // 32
    bool persistent; // 48
};

// Define class handler
COWCOW_DECL(ddbField);

#endif