/*   -*- mode: c++ -*-   */
#ifndef akwLayup2SecPtMap_h
#define akwLayup2SecPtMap_h

// Includes

// Begin local includes
#include <cowListString.h>
#include <cowMapString2ListString.h>
#include <cowMapString2String.h>
#include <cowMapString2ListInt.h>

// Forward declarations

// bit-flags for sectionPoint position
#define akw_SECTIONPOINT_NONE  	(0)
#define akw_SECTIONPOINT_TOP	(1<<0)
#define akw_SECTIONPOINT_BOTTOM	(1<<1)
#define akw_SECTIONPOINT_MIDDLE	(1<<2)
#define akw_SECTIONPOINT_ALL	(1<<3)

// Class definition
class akwLayup2SecPtMap
{
public:
    akwLayup2SecPtMap();

    void AddSection(const QString& instName, const QString& partName,
        const QString& layupName, const QString& elsetName,
        const cowListInt& numSectionPts);

    void CloneLayupData(const QString& instName, const QString& partName);

    void RewireSet(const QString& instName, const QString& origSetName,
        const QString& newSetName);

    cowMapString2ListInt ElsetsAndSectionPoints(const QString& instName,
        const QString& layupName, int position) const;
    cowListString writtenSections; // 0

private:
    QString Concat(const QString& instName, const QString& name) const;
    cowListInt SectionPoints(int position, const cowListInt& numSecPts) const;

    cowMapString2ListString layup2Elsets; // 32
    cowMapString2ListInt elset2NumSecPts; // 56
    cowMapString2ListString origSet2NewSets; // 80

    cowMapString2String part2OrigInst; // 104
    cowMapString2String newInst2OrigInst; // 128
};

#endif /* akw_Layup2SecPtMap_h */