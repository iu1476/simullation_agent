#ifndef odbSequenceSectionAssignment_h
#define odbSequenceSectionAssignment_h

// Begin local includes
#include <ddrShortcut.h>
// End local includes

// Forward declarations
class odiKModel;
class odbSectionAssignment;
class ptoCPartAttributeList;
typedef ddrShortcut<ptoCPartAttributeList> ptoCPartAttributeListShortcut;
typedef ddrShortcut<odiKModel> odiKModelShortcut;

// Class definition

class odbSequenceSectionAssignment
{
public:
    int size() const;
    odbSectionAssignment constGet(int index) const;
    odbSectionAssignment operator[](int index) const;

private:

    ptoCPartAttributeListShortcut m_partAttributeListShortcut; // 0
    odiKModelShortcut m_modelShortcut; // 32, 4

public: // Undocumented and unsupported

    odbSequenceSectionAssignment(
        const ptoCPartAttributeListShortcut& sc,
        const odiKModelShortcut& model
    );
};

#endif // odbSequenceSectionAssignment_h