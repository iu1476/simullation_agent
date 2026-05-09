/* -*- mode: c++ -*- */
#ifndef expLeaf_h
#define expLeaf_h

//
// Begin local includes
//

#include <QString>

#include <expEnums.h>

#include <omuShortcut.h>

//
// SECTION: Forward declarations
//
class expLeafState;
class gdyCompositeHitSet;
class omuPrimitive;

//
// SECTION: Class definition
//

class expLeaf
{
public:
    virtual ~expLeaf();

    // Needed to support copying of expression trees
    virtual expLeaf* Copy() const = 0;

    virtual bool operator==(const expLeaf& rhs) = 0;

    virtual omuPrimitive* AsPrim() const = 0;

    virtual void Process(expLeafState* leafState, expActionEnm) = 0;

    expDgTypeEnm GetDgType() const { return dgType; }

    virtual bool CheckNameValidity(const QString&) const;

    const omuShortcut& ModelSC() const { return modelSC; }
    const omuShortcut& Owner() const { return owner; }

    bool IsChangeable() const { return isChangeable; }
    bool IsDefault() const { return isDefault; }
    bool IsEnumLeaf() const { return isEnumLeaf; }
    bool IsDatumLeaf() const { return isDatumLeaf; }
    bool IsRefPtLeaf() const { return isRefPtLeaf; }
    bool IsElemLeaf()const { return isElemLeaf; }
    bool IsGeomLeaf()const { return isGeomLeaf; }
    virtual bool Update(double current_timestamp,
        expActionEnm action,
        bool allow_update);
    virtual bool UpdateForCsys(const QString& name);

    virtual bool StatusChanged(double current_timestamp) { return false; }

    const QString& Repr() const;
    void SetRepr(const QString& val) { repr = val; }

    virtual void PopulateHitSet(expLeafState*, gdyCompositeHitSet&);

protected:
    // Constructor is protected, so that it can only be called from
    // derived classes.
    expLeaf();
    expLeaf(expDgTypeEnm);
    expLeaf(const expLeaf&);

    expDgTypeEnm dgType; // 8, 2

    // Owner Identifiers
    omuShortcut modelSC; // 16
    omuShortcut owner; // 40

    bool isChangeable; // 64
    bool isDefault; // 65
    bool isEnumLeaf; // 66
    bool isDatumLeaf; // 67
    bool isRefPtLeaf; // 68
    bool isElemLeaf; // 69
    bool isGeomLeaf; // 70
    QString repr; // 72, 9; 80, 10
    QString defaultRepr; // 88, 11; 96, 12

private:
};

#endif // #ifndef expLeaf_h
