/* -*- mode: c++ -*- */
#ifndef gnwPinSet_h
#define gnwPinSet_h

#ifdef InterfacePragma
#pragma interface
#endif

//
// Includes
//

// begin local includes
#include <gnwTypes.h>

//
// Forward declarations
//

//
// Class definition
//


class gnwPinSet
{
public:

    gnwPinSet();
    gnwPinSet(const gnwPinSet&);
    ~gnwPinSet();

    gnwPinSet& operator=(const gnwPinSet&);
    int operator==(const gnwPinSet&) const;
    int operator!=(const gnwPinSet&) const;

    void Add(gnwPin, gnwDataStreamEnum);
    void Remove(gnwPin, gnwDataStreamEnum);
    void Clear();

    bool IsMember(gnwPin p, gnwDataStreamEnum s) const { return table[s][p]; }
    int GetNumMembers() const { return n; }
    gnwPin GetPin(int i) const { return list[i].pin; }
    gnwDataStreamEnum GetStream(int i) const { return list[i].stream; }

private:

    //////////////////////
    // Two representations of the set of active pins are kept here so that
    // maximum access performance can be obtained for the necessary operations

    bool table[gnwNumDataStreams][gnwMaxPins];

    enum { sz = gnwNumDataStreams * gnwMaxPins };
    
    struct 
    {
        gnwDataStreamEnum stream;
        gnwPin            pin;
    } list[sz]; // 24

    int n; // 216, 54
};


#endif  // #ifdef gnwPinSet_h