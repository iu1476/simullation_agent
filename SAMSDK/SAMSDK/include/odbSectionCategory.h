#ifndef odbSectionCategory_h
#define odbSectionCategory_h

// Begin local includes
#include <odbSectionPoint.h>
#include <odbSequenceSectionPoint.h>
// End local includes


// Forward declarations
class ddbElementClass;
class bmeElementClass;

class odbSectionCategory
{
public:
    // members
    QString name() const { return m_name; }
    QString description() const { return m_description; }

    // sectionPoints
    odbSectionPoint& SectionPoint(
        int number,
        const QString& desc
    );
    const odbSectionPoint& sectionPoints(int index) const;
    odbSequenceSectionPoint& sectionPoints();
    const odbSequenceSectionPoint& sectionPoints() const;

private:
    QString m_name; // 0
    QString m_description; // 16
    odbSequenceSectionPoint m_spCon; // 32

public:    // undocumented and unsupported
    odbSectionCategory();
    odbSectionCategory(const ddbElementClass& elClass,
        const QString& desc = "");
    odbSectionCategory(const bmeElementClass& elClass,
        const QString& desc = "");
    odbSectionCategory(const QString& name,
        const QString& desc);

    void setDescription(const QString&);

    void summaryValue1(QString&) const {};
    void summaryValue2(QString&) const {};
};

#endif // odbSectionCategory_h