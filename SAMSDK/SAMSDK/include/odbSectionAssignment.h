#ifndef odbSectionAssignment_h
#define odbSectionAssignment_h

// Begin local includes
#include <odbTypes.h>
#include <ddrShortcut.h>

// Forward declarations
class odbSection;
class odbSet;
class odiKModel;
class ptoCPartAttribute;
typedef ddrShortcut<odiKModel> odiKModelShortcut;
typedef ddrShortcut<ptoCPartAttribute> ptoCPartAttributeShortcut;

// Class definition

class odbSectionAssignment
{
public:
    odbSet region() const;
    QString sectionName() const;
    double  offset() const;
private:
    ptoCPartAttributeShortcut m_partAttributeShortcut; // 0, 0
    odiKModelShortcut m_modelShortcut; // 32, 4

public: // Undocumented - internal stuff
    odbSection section() const;
    odbSectionAssignment(); // required for sequence
    odbSectionAssignment(
        const ptoCPartAttributeShortcut& pas,
        const odiKModelShortcut& ms
    );
};

#endif // odbSectionAssignment_h