/*   -*- mode: c++ -*-   */
#ifndef korCOdbRequestTable_h
#define korCOdbRequestTable_h

///////////////////////////////////////////////////////////////////////////////
//
// File Name: korCOdbRequestTable.h
// 
// Description:  Class used to hold the valid odb output requests.  There 
//               should only be one instance of this class, so the singleton
//               pattern was used to make sure of it.
//

// Includes

// Begin local includes

#include <korCOdbChannel.h>
#include <korCOdbRequest.h>
#include <korCOdbRequestSpec.h>
#include <korCDomainTypes.h>
#include <cowMapString2ListString.h>
#include <thrThreadSingleton.h>
#include <BasicConstants.h>

// Forward declarations


COWMAP_ITER_DECL(QString, korCListOdbRequestSpec, korCMapString2ListOdbRequestSpec);

// Class definition

class korCOdbRequestTable : public thrThreadSingleton<korCOdbRequestTable>
{
    friend class thrThreadSingleton<korCOdbRequestTable>;
    friend class thrThrSingletonRegistry;

public:

    static int Finalize();
    ~korCOdbRequestTable();

    // Static data members

    static inline int    everyIncrement();
    static inline int    lastIncrementDef();
    static inline int    fieldFrequencyDef();
    static inline int    implicitFrequencyDef();
    static inline int    historyFrequencyDef();
    static inline int    fieldNumberIntervalDef();
    static inline int    historyNumberIntervalDef();
    static inline double timeIntervalDef();

    // Filtering methods

    // Get the active labels given the region, channel and procedure type

    korCListOdbRequestLabelEnm Labels(
        korCOdbChannel::TypeEnm channel,
        typTypeTag procedure,
        korCDomainTypeEnm domainType = korC_DOMAIN_TYPE_NONE,
        uint region = 0) const;

    // Get the all active labels for the channel

    korCListOdbRequestLabelEnm Labels(
        korCOdbChannel::TypeEnm channel) const;

    // Get the output requests for the given region and procedure

    korCListOdbRequestSpec Requests(
        korCOdbRequestSpec::LabelEnm label,
        korCOdbChannel::TypeEnm channel,
        typTypeTag procedure,
        korCDomainTypeEnm domainType = korC_DOMAIN_TYPE_NONE,
        uint region = 0) const;

    // Get the output request label given:
    //   a) the output request identifier
    //   b) an output request identifier component

    korCOdbRequestSpec::LabelEnm Label(
        const QString&, typTypeTag procedure) const;
    korCOdbRequestSpec::LabelEnm LabelFromComponent(
        const QString&, typTypeTag procedure) const;
    bool ComponentHasLabel(const QString&, typTypeTag procedure) const;

    // Get the output request print value given:
    //   a) the output request identifier
    //   b) an output request identifier component
    korCOdbRequestSpec::PrintEnm Print(
        const QString&, typTypeTag procedure) const;
    korCOdbRequestSpec::PrintEnm PrintFromComponent(
        const QString&, typTypeTag procedure) const;
    korCOdbRequestSpec::PrintEnm Print(
        const QString&) const;
    korCOdbRequestSpec::PrintEnm PrintFromComponent(
        const QString&) const;

    // Get the location given the ID
    korCOdbRequestSpec::LocationEnm Location(
        const QString& id, typTypeTag procedure) const;

    // Get the output request id given the component

    const QString& RequestFromComponent(
        const QString& id, typTypeTag procedure) const;

    const korCOdbRequestSpec& RequestSpecFromComponent(
        const QString& id, typTypeTag procedure) const;

    // Get the output request spec

    const korCOdbRequestSpec& Request(
        const QString& id, typTypeTag procedure) const;

    // Determine whether a given string is in the request map
    bool IsParentRequest(const QString& id) const;
    bool IsParentRequest(const QString& id, typTypeTag procedure) const;

    // Determine which given identifiers are invalid for a procedure type
    cowListString GetInvalidFieldIdentifiers(
        const cowListString&,
        typTypeTag procType,
        korCDomainTypeEnm domainType = korC_DOMAIN_TYPE_NONE) const;

    cowListString GetInvalidHistoryIdentifiers(
        const cowListString&,
        typTypeTag procType,
        korCDomainTypeEnm domainType = korC_DOMAIN_TYPE_NONE) const;

    cowListString GetInvalidPrintIdentifiers(
        const cowListString&,
        typTypeTag procType,
        korCOdbRequestSpec::PrintEnm printValue,
        korCOdbRequestSpec::PrintEnm printValueAlt,
        korCOdbChannel::TypeEnm,
        korCDomainTypeEnm domainType = korC_DOMAIN_TYPE_NONE) const;

    cowListString GetInvalidPrintIdentifiers(
        const cowListString& ll,
        typTypeTag procType,
        korCOdbRequestSpec::PrintEnm printValue,
        korCOdbChannel::TypeEnm ch,
        korCDomainTypeEnm domainType = korC_DOMAIN_TYPE_NONE) const {

        return GetInvalidPrintIdentifiers(ll, procType, printValue, printValue,
            ch,
            domainType);
    }

    cowListString GetInvalidLabelIdentifiers(
        const cowListString&,
        typTypeTag,
        korCOdbRequestSpec::LabelEnm labelValue,
        korCOdbChannel::TypeEnm,
        korCDomainTypeEnm domainType = korC_DOMAIN_TYPE_NONE) const;

    cowListString GetInvalidPrintIdentifiersWithExclusion(
        const cowListString&,
        typTypeTag procType,
        korCOdbRequestSpec::PrintEnm printValue,
        korCOdbRequestSpec::AdditionalPrintEnm printAdditional,
        korCOdbChannel::TypeEnm,
        korCDomainTypeEnm domainType = korC_DOMAIN_TYPE_NONE) const;

    cowListString GetInvalidPrintIdentifiersWithInclusion(
        const cowListString&,
        typTypeTag procType,
        korCOdbRequestSpec::PrintEnm printValue,
        korCOdbRequestSpec::AdditionalPrintEnm printAdditional,
        korCOdbChannel::TypeEnm,
        korCDomainTypeEnm domainType = korC_DOMAIN_TYPE_NONE) const;


    // Determine whether a request is a parent or component

    bool IsComponentRequest(const QString& idComp, typTypeTag proc) const;
    bool IsComponentRequest(const QString& idComp) const;

    // Get the desciption for the id
    // QString to QString
    const QString& Description(
        const QString&, typTypeTag procedure) const;

    // Get the list of components for an output request

    const cowListString& Components(
        const QString& id, typTypeTag procedure) const;

    // Get the list of identifiers that are generated automatically

    cowListString SpawnedIdentifiers(
        const QString& id, typTypeTag procType) const;

    // Methods for returning the defaults for a procedure type

    cowListString Defaults(
        korCOdbChannel::TypeEnm,
        typTypeTag procedure,
        bool simBased,
        korCDomainTypeEnm domainType = korC_DOMAIN_TYPE_NONE,
        uint region = 0
    ) const;

    // Methods for returning all variables for a procedure type

    cowListString All(korCOdbChannel::TypeEnm,
        typTypeTag procedure,
        korCDomainTypeEnm domainType = korC_DOMAIN_TYPE_NONE,
        uint region = 0) const;

    // Filter existing requests for channel, region and procedure

    cowListString Filter(const cowListString& ids,
        korCOdbChannel::TypeEnm,
        typTypeTag procedure,
        korCDomainTypeEnm domainType = korC_DOMAIN_TYPE_NONE,
        uint region = 0
    ) const;

    // Default generation functions for kernel
    korCListOdbRequest
        DefaultRequests(korCOdbChannel::TypeEnm channel,
            typTypeTag proc,
            korCDomainTypeEnm domainType = korC_DOMAIN_TYPE_NONE) const;

private:

    korCOdbRequestTable();

    korCListOdbRequestSpec requests; // 0
    korCMapString2ListOdbRequestSpec requestNameMap; // 32
    cowMapString2ListString spawnedRequestListMap; // 56
};

inline int korCOdbRequestTable::everyIncrement()
{
    return 1;
}

inline int korCOdbRequestTable::lastIncrementDef()
{
    return 99999;
}

inline int korCOdbRequestTable::fieldFrequencyDef()
{
    return 1;
}

inline int korCOdbRequestTable::implicitFrequencyDef()
{
    return 10;
}

inline int korCOdbRequestTable::historyFrequencyDef()
{
    return 1;
}

inline int korCOdbRequestTable::fieldNumberIntervalDef()
{
    return 20;
}

inline int korCOdbRequestTable::historyNumberIntervalDef()
{
    return 200;
}

inline double korCOdbRequestTable::timeIntervalDef()
{
    return 1.0e-100;
}

#endif /* korCOdbRequestTable_h */