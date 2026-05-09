/* -*- mode: c++ -*- */
#ifndef gfwPartReposProxy_h
#define gfwPartReposProxy_h

// Includes

// Begin Local Includes
#include <qryGInclusiveDictProxy.h>

// Forward declarations
class QString;

/**
 *  This class provide a query proxy for the part repository.
 *  Clients can construct this class and register callbacks that
 *  are triggered when the part repository changes.
 */


class gfwPartReposProxy : public qryGInclusiveDictProxy
{
public:

    /// Constructor for the current model's part repository.
    gfwPartReposProxy();

    /// Constructor for the given model's part repository.
    ///< Model whose part repository is to be monitored.
    gfwPartReposProxy(const QString& model);

    /// Destructor.
    ~gfwPartReposProxy();

private:

};

#endif  // #ifdef gfwPartReposProxy_h