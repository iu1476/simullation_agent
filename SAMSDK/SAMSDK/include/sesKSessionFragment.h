/* -*- mode: c++ -*- */
#ifndef sesKSessionFragment_h
#define sesKSessionFragment_h

//
// Begin Local Includes
//
#include <omuFragment.h>
#include <sesKSessionIntObj.h>

// Class definition
//

class sesKSessionFragment : public omuFragment<sesKSessionIntObj>
{
public:
    sesKSessionFragment();
    virtual const omuShortcut& BaseShortcut() const { return ssc; }

protected:
    virtual ~sesKSessionFragment();

    //
    // Set the id of the viewport.
    //
    void SetSessionID(int _id) { id = _id; };
    int id;

private:

    // We don't want anybody calling the Copy method. We define it at
    // this level so that the leaf classes will not be abstract by
    // default. But the leaf classes really should provide an override.
    //
    virtual omuPrimitive* Copy() const;
    omuShortcut ssc; // used for Path only

};

#endif  // #ifdef sesK_SessionFragment_h
