/*   -*- mode: c++ -*-   */
#ifndef aifInstanceBuilder_h
#define aifInstanceBuilder_h

// Begin local includes
#include <akwBuilderComponent.h>
#include <cowListString.h>
#include <cowBtreeStringInt.h>
// Forward declarations
class aifModelInfo;
class asoFPartInstance;
class bmeElementClass;
class bmeMesh;
class kseCSection;
class ptoKPart;
class rgnCRegion;
class rgnKRegion;
class kseCConnectorSection;

class aifInstanceBuilder: public akwBuilderComponent
{
public:
    aifInstanceBuilder(aifModelInfo&);

    virtual void Build();
    virtual akwBuilderComponent* Copy() const;
    const cowBtreeStringInt& ActiveSections() const { return activeSections; }

private:
    void CreateInstance(const asoFPartInstance* pi);
    void CreateSystem(const asoFPartInstance* pi,bool& isIdentity);
    void CreateNodes(const asoFPartInstance* pi);

    void CreateElements(const ptoKPart& part, const QString& partInstanceName,
                                                        uint id, const bmeMesh*);
    void CreateSpecialElements(const ptoKPart& part,const QString& partInstanceName,
                                                                            uint partId);
    void CreateMassRotaryInertiaElements(const QString& partInstanceName,
        const kseCSection& section, QString setName,uint partInstId,
        const ptoKPart& part,const rgnKRegion &pointRegion);
    void CreateRotaryIOrientation(QString& moName, const QString& piName,
                            const ptoKPart& part, const rgnKRegion& pointRegion);
    void CreateRefPoints(const asoFPartInstance* pi, const bmeMesh* mesh);
    void CreateAttachmentPoints(const asoFPartInstance* pi, const bmeMesh* mesh, uint instId);
    void CreateAssyRefPoints();
    void CreateAssyAttachmentPoints();
    void CreateAssyMesh();
    void CreateConnectorBehaviors(const QString& sectionName,
                                                const kseCConnectorSection&);
    void FindInitialStates();
    cowListString initialStateInstances;
    cowBtreeStringInt activeSections;
};
#endif /* aifInstanceBuilder_h */
