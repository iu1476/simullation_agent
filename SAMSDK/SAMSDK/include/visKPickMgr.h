/* -*- mode: c++ -*- */
#ifndef visKPickMgr_h
#define visKPickMgr_h

// Begin local includes
#include <bmgPickMgr.h>

// Forward declarations
class dtuDatumCsys;

class visKPickMgr : public bmgPickMgr
{
public:
    visKPickMgr();
    ~visKPickMgr();

private:
    virtual void PickDatumCsys();
    void RenderCsys(const dtuDatumCsys&, float triadSize);
};

#endif