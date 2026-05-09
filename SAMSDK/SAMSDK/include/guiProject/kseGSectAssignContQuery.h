/* -*- mode: c++ -*- */
#ifndef kseGSectAssignContQuery_h
#define kseGSectAssignContQuery_h


// Includes

// Begin Local Includes

#include <kseGSectAssignContProxy.h>

// Forward declarations

// Class definition

class kseGSectAssignContQuery
{
  public:

    static void Finalize();

    void Register(QryCBProc, void*);
    void UnRegister(QryCBProc, void*);

    static kseGSectAssignContProxy* Proxy();

  protected:

    kseGSectAssignContQuery();
   ~kseGSectAssignContQuery();

  private:

    static kseGSectAssignContQuery* theInstance;
    kseGSectAssignContProxy* containerProxy;
};

#endif  // #ifdef kseG_SectAssignContQuery_h



