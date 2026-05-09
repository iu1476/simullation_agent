#ifndef odbFieldLocation_h
#define odbFieldLocation_h

// Begin local includes
#include <odbEnum.h>
#include <odbSequenceSectionPoint.h>
// End local includes

//
// Forward declarations
//
class ddbFieldDescription;
class resFieldDescription;

class odbFieldLocation
{
public:
    // member access
    odbEnum::odbResultPositionEnum position() const { return m_position; }
    const odbSequenceSectionPoint& sectionPoint() const
    {
        return m_sectionPointCon;
    }
    const odbSectionPoint& sectionPoint(int index) const
    {
        return m_sectionPointCon.constGet(index);
    }

    //
    bool operator== (const odbFieldLocation& rhs) const;
    bool operator!= (const odbFieldLocation& rhs) const;

private:
    odbEnum::odbResultPositionEnum    m_position; // 0
    odbSequenceSectionPoint  m_sectionPointCon; // 8

public:   // undocumented and unsupported
    odbFieldLocation();
    odbFieldLocation(const odbEnum::odbResultPositionEnum position);
    odbFieldLocation(const odbEnum::odbResultPositionEnum position,
        const odbSectionPoint& sectionPoint);
    odbFieldLocation(const odbEnum::odbResultPositionEnum position,
        const odbSequenceSectionPoint& sectionPoint);
    odbFieldLocation(const ddbFieldDescription& fieldD);
    odbFieldLocation(const resFieldDescription& fieldD);

    void Append(const odbSectionPoint& sp);
    void Append(const odbSequenceSectionPoint& spCon);

};

#endif // odbFieldLocation_h