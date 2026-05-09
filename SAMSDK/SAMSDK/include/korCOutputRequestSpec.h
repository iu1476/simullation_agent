#ifndef korCOutputRequestSpec_h
#define korCOutputRequestSpec_h

/* Begin local includes */
#include <korCElementRequestTable_id.h>
#include <korCOutputTypes.h>
#include <korCOutputKey_gen.h>
#include <korCOutputKeys_gen.h>
#include <korCOutputDesc_gen.h>
#include <QString>
#include <cowListString.h>
/* End local includes */


class korCOutputRequestSpec
{
public:

    enum LabelEnm
    {
        STRESS,
        STRESSVAVG,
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
        STATE_FIELD_USER_TIME,
        VOLUME_FRACTION,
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
        INTEGRATED_OUTPUT,
        INVALID_PRINT
    };

    korCOutputRequestSpec(OutputTypeEnm t, int id,
        QString nm,
        korCDescriptionEnum desc, korCDescriptionEnum desc2,
        QString comp, LocationEnm l, int componentIndex,
        const korCRequestKey&,
        const korCProcedureKey&,
        const korCElementKey&,
        const korCProcedureKey& preselect,
        const korCComponentKey&,
        const korCAttributesKey&);
    virtual ~korCOutputRequestSpec();

    // construct a copy
    korCOutputRequestSpec(const korCOutputRequestSpec&);

    const korCRequestKey& GetRequestKey() const { return m_iValidRequestKey; }
    const korCProcedureKey& GetProcedureKey() const { return m_iValidProcedureKey; }
    const korCElementKey& GetElementKey() const { return m_iValidElementKey; }
    const korCComponentKey& GetComponentKey() const { return m_iComponentsKey; }
    const korCAttributesKey& GetAttributesKey() const { return m_iAttributesKey; }
    const korCProcedureKey& GetPreselectKey() const { return m_iFieldPreselect; }

    bool IsInternal() const { return m_bInternal; }
    bool IsNodeVariable() const { return m_iAttributesKey.IsSet(korC_attNodalTable); }
    bool IsElementVariable() const { return !IsNodeVariable(); }

    int Id() const { return m_iVarId; }
    int ParentId() const
    {
        return (m_iVarId > 1000000 ? m_iVarId / 1000000 : (m_iVarId > 1000 ? m_iVarId / 1000 : m_iVarId));
    }
    bool IsComponent() const { return m_iComponentIndex == -1 ? false : true; }
    LocationEnm Location() const { return m_eLocation; }
    const OutputTypeEnm& Type() const { return m_eType; }
    const QString& Name(int index = 0) const;
    const QString Description(int index = 0) const
    {
        if (index)
            return QString(desctable[m_description2].description);
        else
            return QString(desctable[m_description].description);
    }
    int Ncomp() const { return m_components.Length(); }
    const QString& Getcomp(int index) const;

    LabelEnm Label() const { return m_eLabel; }
    PrintEnm Print() const { return m_ePrint; }

    int ComponentMask() const
    {
        return (m_iAttributesKey.IsSet(korC_attBigMask) ? korC_eidBigMask : korC_eidMask);
    }
    void SetAttribute(int key) { m_iAttributesKey.Set(key); }


private:

    korCRequestKey m_iValidRequestKey;
    korCProcedureKey m_iValidProcedureKey;
    korCProcedureKey m_iFieldPreselect;
    korCElementKey m_iValidElementKey;
    korCComponentKey m_iComponentsKey;
    korCAttributesKey m_iAttributesKey;

    bool m_bInternal;
    int m_iComponentIndex;
    OutputTypeEnm m_eType;
    int m_iVarId;
    korCDescriptionEnum m_description;
    korCDescriptionEnum m_description2;
    LocationEnm m_eLocation;
    cowListString m_names;
    cowListString m_components;

    LabelEnm m_eLabel;
    PrintEnm m_ePrint;
};

#endif // korCOutputRequestSpec_h