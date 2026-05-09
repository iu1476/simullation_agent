/* -*- mode: c++ -*- */
#ifndef gtkGFeatListProxy_h
#define gtkGFeatListProxy_h


//
// SECTION: System includes
//

//
// Begin Local Includes
//
#include <qryGInclusiveDictProxy.h>
#include <cowListInt.h>
//
// SECTION: Forward Declarations
//

//
// SECTION: Class definition
//

class gtkGFeatListProxy : public qryGInclusiveDictProxy
{

public:
    gtkGFeatListProxy();

    ~gtkGFeatListProxy();

    void ResetProxy();

    virtual cowListString Keys();
    virtual cow2DArrayString Summary();
    //    virtual void SplitPath(cow_String &containerPath, 
    //			   cow_String &containerName) const;

    bool DisplayPart() const { return displayPart; }
    bool DisplayAssembly() const { return displayAssembly; }


    /// Called when displayedObject changes
    static void ContextChangeCB(void* clientData, bool isDictValid);

private:

    // Copy constructor and operators with no definitions:
    gtkGFeatListProxy(const gtkGFeatListProxy&);
    gtkGFeatListProxy& operator=(const gtkGFeatListProxy&);
    int operator==(const gtkGFeatListProxy&) const;
    int operator!=(const gtkGFeatListProxy&) const;


    bool displayPart; // 704
    bool displayAssembly; // 705

};

#endif  // #ifdef gtkGFeatListProxy_h