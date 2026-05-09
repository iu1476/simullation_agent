/* -*- mode: c++ -*- */
#ifndef gfwInstancePartProxy_h
#define gfwInstancePartProxy_h

// Includes

// Begin Local Includes
#include <qryGProxy.h>

// Forward declarations
class QString;

/**
 *  This class provide a query proxy for the part repository.
 *  Clients can construct this class and register callbacks that
 *  are triggered when the part repository changes.
 */


class gfwInstancePartProxy : public qryGProxy
{
  public:

	  gfwInstancePartProxy();

    /// Constructor for the given model's instance repository.
    gfwInstancePartProxy(
		const QString &model,	///< Model whose instance repository is to be monitored.
		const QString &instName
    );

	QString registerNewPath(
		const QString& model,
		const QString& instName);

    void UnRegister();

    /// Destructor.
   ~gfwInstancePartProxy();

  private:

};

#endif  // #ifdef gfwInstancePartProxy_h
