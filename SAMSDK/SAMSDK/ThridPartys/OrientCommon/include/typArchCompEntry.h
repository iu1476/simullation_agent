#ifndef typArchCompEntry_h
#define typArchCompEntry_h

/* -*- mode: c++ -*- */
#ifdef InterfacePragma
#pragma interface
#endif

//
// Forward Declarations
//

class ipc_buf_iFilter;
class ipc_buf_oFilter;


// Begin local includes
#include <typTypeTag.h>
#include <typEntry.h>
class aioostream;

class typArchCompEntry
{
    friend class typArchCompTable;
    const typEntry* entries;
    uint           size;

public:
    typArchCompEntry();
    typArchCompEntry(const typEntry* en, uint sz);
    typArchCompEntry(const typArchCompEntry& ace);

    typArchCompEntry& operator=(const typArchCompEntry&);
};

/*todo
aioostream& operator<<(aioostream&, const typArchCompEntry&);
*/

#endif  // #ifdef typArchCompEntry_h