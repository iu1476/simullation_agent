#ifndef clsWriteMapInt2Prim_h
#define clsWriteMapInt2Prim_h

// Begin local includes
#include <clsWriteCollectionBase.h>

// End local includes

template <class T>
class clsWriteMapInt2Prim: public  clsWriteCollectionBase
{
public:
  virtual ~clsWriteMapInt2Prim ();

  virtual void Write(const int& key, const T& data) = 0;
};

#endif
