#ifndef ddbFieldDescription_h
#define ddbFieldDescription_h

#include <resFieldDescriptionShortcut.h>
#include <resFieldDescription.h>
#include <resTypes.h>
#include <resInvariant.h>
#include <cowListString.h>

#include <cowCOW.h>

// Forward declarations
class ddbElementClass;
class ddbSet;
class ddbPartInstance;
class ddbAssembly;

// Class definition

class ddbFieldDescription
{
public:
    ddbFieldDescription(const resFieldDescriptionShortcut& shortcut);
    ddbFieldDescription();
    ddbFieldDescription(const resFieldDescription& desc);
    ddbFieldDescription(resFieldDescription* desc);

    void setType(resDataTypeEnm);
    void setPosition(resOutputPositionEnm);
    void setLocationIndex(int);
    void setVariableLabel(const QString&);
    void setVariableDescription(const QString&);
    void setInvariants(resInvariant);
    void setNumInvariants(int);
    void setMaxClamp(float);
    void setMinClamp(float);
    void expandSet();
    void setLoadCoordSystem(resCoordSystemEnm);
    void setFieldCompleteness(resFieldCompletenessEnm);
    void setEngineeringTensor();
    void setAsComponents();
    void setOrientation(const ddbFieldDescription&);
    void setAssociation(const ddbFieldDescription&);
    void mapComponent(const QString&, resComponentEnm);
    void setInternal();
    void setPair(resPairEnm);
    void setSurface(const ddbSet& surf);

    //    void setSurfaceOutput(const ddbSet&, const kinC_Interaction&);
    //    void appendInteraction(const kinC_Interaction&);

        // Access methods
    bool  isInternal() const;
    resPairEnm isPair() const;
    int numInvariants() const;
    resOutputPositionEnm position() const;
    int key() const;
    const QString& label() const;
    const QString& description() const;
    int locationIndex() const;
    ddbFieldDescription orientation() const;
    ddbFieldDescription association() const;
    resDataTypeEnm dataType() const;
    const cowListString& componentLabels() const;
    const resComponentMap& componentMap() const;
    resComponentEnm  getComponent(const QString&) const;
    const resInvariant& invariants() const;
    const resFieldDescription& fieldDescription() const;
    ddbPartInstance partInstance() const;
    ddbAssembly rootAssembly() const;
    ddbSet set() const;
    ddbElementClass elementClass() const;

    ddbAssembly parentAssembly() const;

    resClampTypeEnm clampType() const;
    int numClamps() const;
    float maxClampValue() const;
    float minClampValue() const;

    resCoordSystemEnm loadCoordSystem() const;
    resFieldCompletenessEnm fieldCompleteness() const;

    bool engineeringTensor() const;
    bool surfaceVariable() const;
    bool hasOrientation() const;
    bool hasAssociation() const;
    bool asPrincipal() const;

    int length() const;
    int width() const;
    int quatWidth() const;
    ddbSet surface() const;
    //    ddbInteractionList interaction() const;

    resFieldDescriptionShortcut Shortcut() const { return shortcut; }
    resFieldDescriptionCOW Object() const { return desc; }

private:
    resFieldDescriptionShortcut shortcut; // 0
    resFieldDescriptionCOW desc; // 32
    bool persistent; // 48
};

// Define class handler
COWCOW_DECL(ddbFieldDescription);

#endif // ddbFieldDescription