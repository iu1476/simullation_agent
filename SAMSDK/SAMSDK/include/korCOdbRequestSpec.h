/*   -*- mode: c++ -*-   */
#ifndef korCOdbRequestSpec_h
#define korCOdbRequestSpec_h

///////////////////////////////////////////////////////////////////////////////
//
// File Name: korCOdbRequestSpec.h
//
// Description:  This file contains the definition of the odb output request
//               specification class.
//

// Includes

// Begin local includes
#include <korCOdbChannel.h>
#include <korCDomainTypes.h>

#include <cowList.h>
#include <QString>
#include <cowListString.h>
#include <cowMapString2String.h>


// Forward declarations

// Class definiton

class korCOdbRequestSpec
{
public:

    // Enums

    enum LocationEnm
    {
        NODE,
        ELEMENT_INT_PT,
        ELEMENT_SECTION_PT,
        WHOLE_ELEMENT,
        WHOLE_MODEL,
        SURFACE,
        ELEMENT_REBAR,
        ELEMENT_INT_PT_OR_SPRING,
        ELEMENT_FACE,
        INVALID_LOC
    };

    enum LabelEnm
    {
        STRESS,
        STRAIN,
        DISP_VEL_ACCEL,
        FORCES_REACTIONS,
        CONTACT,
        CONNECTOR,
        ENERGY,
        FAILURE_FRACTURE,
        THERMAL,
        ELECTRICAL,
        POROUS_MEDIA_FLUIDS,
        ACOUSTICS,
        MASS_DIFFUSION,
        VOLUMES_THICK_COORD,
        MASS_CENTER_KINEMATICS,
        ERROR_ESTIMATES,
        STATE_FIELD_USER_TIME,
        VOLUME_FRACTION,
        FLUID,
        INVALID_LABEL
    };

    enum PrintEnm
    {
        NODE_OUTPUT,
        ELEMENT_OUTPUT,
        MODAL_OUTPUT,
        SURFACE_OUTPUT,
        CONTACT_OUTPUT,
        RADIATION_OUTPUT,
        INCREMENTATION_OUTPUT,
        ENERGY_OUTPUT,
        CONTACT_OR_ELEMENT_OUTPUT,
        INTEGRATED_OUTPUT,
        INVALID_PRINT
    };

    enum AdditionalPrintEnm
    {
        ELEMENT_INTEGRATED_OUTPUT,
        CONNECTOR_OUTPUT,
        ADDITIONAL_ELEMENT_OUTPUT,
        NONE
    };

    ~korCOdbRequestSpec();

    korCOdbRequestSpec();

    korCOdbRequestSpec(const QString& name,
        const QString& description,
        LocationEnm location,
        LabelEnm label,
        PrintEnm v5Print,
        const QString& components,
        const QString& superType,
        int validProcedures,
        int validChannels,
        int fieldDefaults,
        int historyDefaults,
        const QString& alternateNames,
        const QString& defaultComponents,
        AdditionalPrintEnm additionalPrint);

    // Data member accessors

    const QString& Name() const { return name; }
    const QString& Description() const { return description; }
    LocationEnm Location() const { return location; }
    LabelEnm Label() const { return label; }
    PrintEnm Print() const { return print; }
    AdditionalPrintEnm AdditionalPrint() const { return additionalPrint; }
    const cowListString& Components() const { return components; }
    const QString& SuperType() const { return superType; }

    const QString& InputFileIdentifier(const QString& localId) const 
    {
        if (alternateNamesMap.Size() == 0)
            return localId;
        else
            return alternateNamesMap.ConstGet(localId);
    }

    const cowListString& DefaultComponents() const 
    {
        if (defaultComponents.Length() == 0)
            return Components();
        else
            return defaultComponents;
    }

    // Utility functions

    bool IsActive(typTypeTag) const;
    bool IsActiveDomain(korCOdbChannel::TypeEnm, korCDomainTypeEnm) const;
    bool IsActiveChannel(korCOdbChannel::TypeEnm) const;
    bool IsFieldDefault(typTypeTag, korCDomainTypeEnm = korC_DOMAIN_TYPE_NONE) const;
    bool IsHistoryDefault(typTypeTag, korCDomainTypeEnm = korC_DOMAIN_TYPE_NONE) const;

    // Handle the two kinds of integrated output
    bool IsSectionBasedIntegratedOutput() const 
    {
        return Print() == INTEGRATED_OUTPUT && Location() == SURFACE;
    }

    bool IsElementBasedIntegratedOutput() const 
    {
        return (Print() == INTEGRATED_OUTPUT && Location() != SURFACE)
            || AdditionalPrint() == ELEMENT_INTEGRATED_OUTPUT;
    }


private:

    QString name; // 0
    QString description;// 16 
    LocationEnm location;// 32, 8
    LabelEnm label; //36, 9
    PrintEnm print; //40, 10
    AdditionalPrintEnm additionalPrint; // 44, 11
    cowListString components; // 48
    QString superType; // 80
    int validProcedures; // 96£¬24
    int validChannels;  // 100£¬25
    int fieldDefaults;  // 104£¬26
    int historyDefaults; // 108£¬27
    cowMapString2String alternateNamesMap; // 112
    cowListString defaultComponents; //136
};

typedef omuPrimEnum<korCOdbRequestSpec::LabelEnm, 1> korCOdbRequestLabelConst;
typedef omuPrimEnum<korCOdbRequestSpec::PrintEnm, 1> korCOdbRequestPrintConst;
typedef omuPrimEnum<korCOdbRequestSpec::AdditionalPrintEnm, 1> korCOdbRequestAdditionalPrintConst;
typedef omuPrimEnum<korCOdbRequestSpec::LocationEnm, 1> korCOdbRequestLocationConst;
typedef korCOdbRequestSpec::LabelEnm korCLabelEnum;
typedef korCOdbRequestSpec::PrintEnm korCPrintEnum;
typedef korCOdbRequestSpec::AdditionalPrintEnm korCAdditionalPrintEnum;

COWLIST_ITER_DECL(korCLabelEnum, korCListOdbRequestLabelEnm);
COWLIST_ITER_DECL(korCPrintEnum, korCListOdbRequestPrintEnm);
COWLIST_ITER_DECL(korCOdbRequestSpec, korCListOdbRequestSpec);

#endif
