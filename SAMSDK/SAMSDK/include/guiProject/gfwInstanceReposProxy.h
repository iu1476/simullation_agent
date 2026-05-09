/* -*- mode: c++ -*- */
#ifndef gfwInstanceReposProxy_h
#define gfwInstanceReposProxy_h

// Includes

// Begin Local Includes
#include <qryGInclusiveDictProxy.h>

// Forward declarations
class QString;

/**
 *  This class provide a query proxy for the instance repository.
 *  Clients can construct this class and register callbacks that
 *  are triggered when the part repository changes.
 */


class gfwInstanceReposProxy : public qryGInclusiveDictProxy
{
public:

    /// Constructor for the current model's part repository.
    gfwInstanceReposProxy();

    /// Constructor for the given model's part repository.
    ///< Model whose part repository is to be monitored.
    gfwInstanceReposProxy(const QString& model);

    /// Destructor.
    ~gfwInstanceReposProxy();

private:

};

#endif  // #ifdef gfwInstanceReposProxy_h