/*   -*- mode: c++ -*-   */
#ifndef kseCLabels_h
#define kseCLabels_h

// Includes

// Begin local includes

#include <kseCSolidSection.h>
#include <kseCShellSection.h>
#include <kseCGeometryShellSection.h>
#include <kseCBeamSection.h>
#include <utiTranslationMap.h>
#include <omiSingleton.h>

///////////////////////////////////////////////////////////////////////////////
//
// File Name: kseCLabels.h
//
// Description: Definition of the category/type label strings.
//


class kseCSectionLabelMap : public utiTranslationMap,
    public omiSingleton<kseCSectionLabelMap>
{
    friend class omiSingleton<kseCSectionLabelMap>;
    kseCSectionLabelMap();

};


class kseCSolidSectionLabelMap :public utiTranslationMap,
    public omiSingleton<kseCSolidSectionLabelMap>
{
    friend class omiSingleton<kseCSolidSectionLabelMap>;
    kseCSolidSectionLabelMap();

};


class kseCFluidSectionLabelMap :public utiTranslationMap,
    public omiSingleton<kseCFluidSectionLabelMap>
{
    friend class omiSingleton<kseCFluidSectionLabelMap>;
    kseCFluidSectionLabelMap();

};

class kseCShellSectionLabelMap :public utiTranslationMap,
    public omiSingleton<kseCShellSectionLabelMap>
{
    friend class omiSingleton<kseCShellSectionLabelMap>;
    kseCShellSectionLabelMap();
};


class kseCGeometryShellSectionLabelMap :public utiTranslationMap,
    public omiSingleton<kseCGeometryShellSectionLabelMap>
{
    friend class omiSingleton<kseCGeometryShellSectionLabelMap>;
    kseCGeometryShellSectionLabelMap();

};


class kseCSectionDescriptionMap :public utiTranslationMap,
    public omiSingleton<kseCSectionDescriptionMap>
{
    friend class omiSingleton<kseCSectionDescriptionMap>;
    kseCSectionDescriptionMap();
};

class kseCAssmTypeLabelMap :public utiTranslationMap,
    public omiSingleton<kseCAssmTypeLabelMap>
{
    friend class omiSingleton<kseCAssmTypeLabelMap>;
    kseCAssmTypeLabelMap();

};

class kseCTransTypeLabelMap :public utiTranslationMap,
    public omiSingleton<kseCTransTypeLabelMap>
{
    friend class omiSingleton<kseCTransTypeLabelMap>;
    kseCTransTypeLabelMap();

};

class kseCRotTypeLabelMap :public utiTranslationMap,
    public omiSingleton<kseCRotTypeLabelMap>
{
    friend class omiSingleton<kseCRotTypeLabelMap>;
    kseCRotTypeLabelMap();

};

// Utility functions that generate type strings for connector sections.

class kseCConnectorSection;

QString kseCgetConnectionTypeAsString(const kseCConnectorSection& section);
QString kseCgetConnectionTypeAsTranslatedString(const kseCConnectorSection& section);

#endif 
// kseCLabels_h
