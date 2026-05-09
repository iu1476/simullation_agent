/*   -*- mode: c++ -*-   */
#ifndef cnvCCreateViewData_h
#define cnvCCreateViewData_h

// Begin local includes

#include <cnvCPostingData.h>
#include <clsxpListInt.h>
#include <cnvCListWindow.h>
#include <typTypeTag.h>
#include <clsTypeAdapter.h>
#include <clsUid.h>

//
// Forward Declarations.
//
class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;


class cnvCCreateViewData
{

public:

    // Constructor 
    cnvCCreateViewData(int _id ,double _winID ,cnvCViewData* _post)
        : vid(_id), wind(_winID), post(_post)
    { 
	m_ClsUid = clsUid::AllocateUid();
	}


    // Destructor 
    ~cnvCCreateViewData() { }

    // get data functions
    int Vid() const { return vid; }
	double winID() const { return wind; }

    const cnvCViewData* Post() const { return post; }

    // set data functions
    void SetVid(int _id) { vid = _id; }
	void SetWinID(double _wind) { wind = _wind; }


    // Messaging/database interface
    cnvCCreateViewData(bioIfilter&);

    virtual typTypeTag DynTypeId() const;
    static typTypeTag TypeId();
    bool IsA(typTypeTag) const;



private:
	double wind;
    int vid;
    cnvCViewData* post;
public:

    // Messaging/Database interface
    cnvCCreateViewData(const clsReadVisitor&);
    virtual void DBWrite(const clsWriteVisitor&) const;
    static void InitializeMetadata(clsClassRegistrar&);

private:

    clsUid m_ClsUid;
};

CLSTYPEADAPTER_DECL(cnvCCreateViewData, cnvCCreateViewDataAdapter);

#endif /* cnvCCreateViewData_h */