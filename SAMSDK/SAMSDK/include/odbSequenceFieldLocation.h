/* -*- mode: c++ -*- */
#ifndef odbSequenceFieldLocation_h
#define odbSequenceFieldLocation_h

// Begin local includes
#include <odbFieldLocation.h>
#include <cowList.h>
// End local includes

COWLIST_DECL(odbFieldLocation, odbFieldLocationList);

class odbSequenceFieldLocation
{
public:
    int size() const;
    const odbFieldLocation& constGet(uint index) const;
    odbFieldLocation& get(uint index);

    const odbFieldLocation& operator[](uint index) const;

private:
    odbFieldLocationList m_locList;

public:    // undocumented and unsupported
    odbSequenceFieldLocation();

    void append(const odbFieldLocation& val);
    void append(const odbSequenceFieldLocation& vals);
    void append(odbEnum::odbResultPositionEnum position);
    void append(odbEnum::odbResultPositionEnum position,
                const odbSectionPoint& sectionPoint);
    void append(odbEnum::odbResultPositionEnum position,
                const odbSequenceSectionPoint& sectionPoint);

    bool isMember(const odbFieldLocation& loc) const;
};

#endif // #ifndef odbSequenceFieldLocation_h
