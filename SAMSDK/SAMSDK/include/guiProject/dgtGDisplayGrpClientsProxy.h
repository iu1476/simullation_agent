#ifndef dgtGDisplayGrpClientsProxy_h
#define dgtGDisplayGrpClientsProxy_h

// Begin local includes
#include <qryGProxy.h>
#include <cowListString.h>


class dgtGDisplayGrpClientsProxy : public qryGProxy
{
public:
	dgtGDisplayGrpClientsProxy(const QString& name);
	~dgtGDisplayGrpClientsProxy();

	void ResetQuery(const QString& name);

	cowListString Clients(const QString& name);

	static void ProxyCB(
		void*,
		bool val
	);

private:
	// Copy constructor and operators with no definitions:
	dgtGDisplayGrpClientsProxy(const dgtGDisplayGrpClientsProxy&);
	dgtGDisplayGrpClientsProxy& operator=(const dgtGDisplayGrpClientsProxy&);
	int operator==(const dgtGDisplayGrpClientsProxy&) const;
	int operator!=(const dgtGDisplayGrpClientsProxy&) const;
};

#endif // #ifdef dgtGDisplayGrpClientsProxy_h