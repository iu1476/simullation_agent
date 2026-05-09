#ifndef ddbPredefinedFieldFrame_h
#define ddbPredefinedFieldFrame_h

// Begin local includes
#include <resPredefinedFieldFrameSC.h>
#include <ddbElementClass.h>
#include <ddbPartInstance.h>
#include <ddbSet.h>

// Forward declarations
class ddbSDLoadFloat;
class ddbSDLoadDouble;
class ddbSDLoad;
typedef ddbSDLoad ddbSDBC;
typedef ddbSDLoadFloat ddbSDBCFloat;
typedef ddbSDLoadDouble ddbSDBCDouble;
class QString;
template <class A> class resHolder;
typedef resHolder<float> resFieldDataFloat;
typedef resHolder<double> resFieldDataDouble;
class ddbSDLoadContainer;
class ddbSDLoadDescription;

class ddbPredefinedFieldFrame
{
public:
     ddbPredefinedFieldFrame(const resPredefinedFieldFrameShortcut& shortcut);

     int numLoads() const;
     int numBCs() const;
     
     void allocateField(const ddbSDLoadDescription&, resFieldDataFloat&);
     void allocateField(const ddbSDLoadDescription&, resFieldDataDouble&);

     ddbSDLoad Load(const ddbSDLoadDescription&, resFieldDataFloat&);
     ddbSDLoad Load(const ddbSDLoadDescription&, resFieldDataDouble&);

     ddbSDBC BC(const ddbSDLoadDescription&, resFieldDataFloat&);
     ddbSDBC BC(const ddbSDLoadDescription&, resFieldDataDouble&);

     ddbSDLoadFloat load(int) const;
     ddbSDLoadDouble doubleLoad(int) const;

     ddbSDBCFloat bc(int) const;
     ddbSDBCDouble doubleBC(int) const;

     ddbSDLoadContainer load() const;
     ddbSDLoadContainer bc() const;

     resPredefinedFieldFrameShortcut Shortcut() const { return shortcut; }

private:
     resPredefinedFieldFrameShortcut shortcut;
};

#endif


