/* -*- mode: c++ -*- */
#ifndef sesGOdbDictProxy_h
#define sesGOdbDictProxy_h

// Includes

// Begin Local Includes

#include <qryGInclusiveDictProxy.h>

// Forward declarations

// Class definition

class sesGOdbDictProxy : public qryGInclusiveDictProxy
{
public:

    sesGOdbDictProxy();
    ~sesGOdbDictProxy();

    // Returns true if the ODB database of the given path is currently open.
    // On Windows platforms file name comparison is case-insensitive.
    bool IsOdbOpen(const QString& odbPath);

    // Returns the key index to the ODB database of the given path or -1 if no
    // match is found.  On Windows platforms file name comparison is case-
    // insensitive.
    int GetOdbIndex(const QString& odbPath);
    void SetOdbContext();

    void RegisterSessionProxy();
    void UnregisterSessionProxy();
    //cowListString Keys();
private:
    static void SessionCB(void* clientData, bool);

    // Copy constructor and operators with no definitions:
    sesGOdbDictProxy(const sesGOdbDictProxy&);
    sesGOdbDictProxy& operator=(const sesGOdbDictProxy&);
    int operator==(const sesGOdbDictProxy&) const;
    int operator!=(const sesGOdbDictProxy&) const;

};

#endif  // #ifdef sesGOdbDictProxy_h