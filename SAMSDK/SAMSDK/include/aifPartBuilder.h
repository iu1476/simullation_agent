/*   -*- mode: c++ -*-   */
#ifndef aifPartBuilder_h
#define aifPartBuilder_h

///////////////////////////////////////////////////////////////////////////////
// File Name: aifPartBuilder.h
//
// Description:  Builder component for converting parts.  This builder
//               generates the *System, *Node, *Element and
//               *[Solid, Shell, Beam, etc...] Section converters.
//

// Includes

// Begin local includes
#include <akwBuilderComponent.h>
#include <cowListString.h>

// Forward declarations
class aifModelInfo;
class asoFPartInstance;
class rgnCRegion;
class rgnKRegion;
class ptoKPart;
class bmeMesh;
class kseCSection;

// Class definition
class aifPartBuilder : public akwBuilderComponent
{
public:
    aifPartBuilder(aifModelInfo&);

    virtual void Build();
    virtual akwBuilderComponent* Copy() const;

    const cowListString& GetInstancedParts()const
    {
        return instancedParts;
    }
private:
    void CreatePart(const asoFPartInstance* pi,const bool isAcoustics);
    void CreateOrphanNodes(const asoFPartInstance* pi);
    void CreateOrphanElements(const asoFPartInstance* pi, int instId);
    void CreateSpecialElements(const ptoKPart& part, const QString& partInstanceName, uint partId);
    void CreateElements(const ptoKPart& part, const QString& partInstanceName, uint instId, const bmeMesh* mesh);
    void CreateNodes(const asoFPartInstance* pi);
    void CreateRefPoints(const asoFPartInstance* pi, const bmeMesh* mesh);
    void CreateAttachmentPoints(const asoFPartInstance* pi, const bmeMesh* mesh, uint instId);
    void CreateRotaryIOrientation(QString& moName, const QString& piName, const ptoKPart& part, const rgnKRegion& pointRegion);
    void CreateMassRotaryInertiaElements(const QString& partInstanceName,
        const kseCSection& section, QString setName, uint partInstId,
        const ptoKPart& part, const rgnKRegion& pointRegion);

    cowListString instancedParts;
};

#endif /* aifPartBuilder_h */