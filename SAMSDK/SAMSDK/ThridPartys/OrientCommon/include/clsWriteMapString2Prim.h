#ifndef clsWriteMapString2Prim_h
#define clsWriteMapString2Prim_h

// Begin local includes
#include <clsWriteCollectionBase.h>

// End local includes

class QString;

template <class T>
class clsWriteMapString2Prim: public  clsWriteCollectionBase
{
public:
  virtual ~clsWriteMapString2Prim ();

  virtual void Write(const QString& key, const T& data) = 0;
};

#endif
