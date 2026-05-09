#ifndef clsAgentRequestListObj_h
#define clsAgentRequestListObj_h

///////////////////////////////////////////////////////////////////////////////
//
//
// Description:
//
//
// Modification history:
//      Rob deFriesse 4/2000 original
//
////////////////////////////////////////////////////////////////////////// */

// Begin local includes

#include <typTypeTag.h>

#include <clsAgentRequest.h>

// End local includes

class clsUid;
class clsAgentListObj;

class clsAgentRequestListObj : public clsAgentRequest
{
public:
  clsAgentRequestListObj(clsAgentListObj* agent, int index);

  virtual ~clsAgentRequestListObj();

  virtual clsMementoWrite* MakeWriteObj(typTypeTag cid, const clsUid& uid) const;
  virtual clsMementoWrite* MakeWriteObjWithPtr(typTypeTag cid, const clsUid& uid, const void* objPtr) const;

private:
  clsAgentListObj* m_Agent;
  int m_Index;
};

#endif
