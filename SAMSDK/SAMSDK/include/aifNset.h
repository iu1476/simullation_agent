/*   -*- mode: c++ -*-   */
#ifndef aifNset_h
#define aifNset_h

///////////////////////////////////////////////////////////////////////////////
//
// File Name: aifNset.h
//
// Description:  Converter for *Nset
//

// Includes

// Begin local includes

#include <akwKeyword.h>
#include <aifSet.h>
#include <akwModelInfo.h>
#include <cowListInt.h>
#include <cowListString.h>
#include <cowMapInt2ListInt.h>

// Forward declarations


class rgnFSet;
class rgnCRegion;
class rgnKRegion;
class asoFPartInstance;
class asoKAssembly;
class gmlGeometricComponent;

// Class definition

class aifNset : public akwKeyword
{
    enum NsetErrorFlagEnm {
        aifNO_ERROR,
        aifINTERNAL_CONNECTOR_NSET
    };

public:

    enum NsetFilterEnm {
        aifALL,
        aifATTACHMENT_LINE_ENDPOINTS,
        aifEXCLUDE_ATTACHMENT_LINE_ENDPOINTS
    };

    // Assembly Sets
    aifNset(const rgnCRegion&,
        const akwModelInfo& modelInfo,
        const asoKAssembly&,
        const QString& setName, const bool forInternalWires = false,
        NsetFilterEnm filter = aifALL);

    // Part Sets
    aifNset(const akwModelInfo& modelInfo,
        const rgnCRegion&,
        const asoKAssembly& assy,
        const asoFPartInstance& inst,
        const QString& setName);

    // Nset from other nsets
    aifNset(QString setName,
        const cowListString& nsets,
        const akwModelInfo& modelInfo);

    // Nset from a user defined set of nodes
    aifNset(const akwModelInfo& modelInfo,
        QString setName,
        const cowMapInt2ListInt& nodes,
        bool isAssyScope);

    virtual void Write(QTextStream&) const;
    virtual akwKeyword* Copy() const;

    bool IsEmpty() const { return setFromSets.Length() == 0 && nsetMap.Size() == 0; }

private:

    void GenerateSet(const rgnKRegion&, int instId);
    bool isAssyScope; // 40
    bool isAssySet; // 41

    aifNset::NsetErrorFlagEnm
        AddConnectorWires(const gmlGeometricComponent* gc,
            const akwModelInfo& mInfo,
            const QString& setName,
            bool forceInternalNset);

    aifNset::NsetErrorFlagEnm
        AddAttachmentLines(const gmlGeometricComponent* gc,
            const akwModelInfo& mInfo,
            uint gcInstId);

    aifNset::NsetErrorFlagEnm
        AddAttachmentPoints(const gmlGeometricComponent* gc,
            const akwModelInfo& mInfo,
            uint gcInstId);

protected:

    QString nsetName; // 48, 6; 56, 7
    cowMapInt2ListInt nsetMap; // 64
    cowListString setFromSets; // 88

    const akwModelInfo& modelInfo;

    void CheckSetUniqueness() const;

    void WriteMap(QTextStream& output, const QString& kwd) const;
    virtual void WriteList(QTextStream& output, const QString& kwd) const;
};

#endif /* aifNset_h */
