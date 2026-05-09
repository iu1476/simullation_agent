#ifndef ddbNormalFrame_h
#define ddbNormalFrame_h

// Begin local includes
#include <resNormalFrameShortcut.h>
#include <ddbFieldDescription.h>
#include <ddbQuaternionFloat.h>
#include <ddbQuaternionDouble.h>
#include <ddbFieldContainer.h>

class ddbNormalFrame
{
public:
     ddbNormalFrame(const resNormalFrameShortcut& sc);
     ddbNormalFrame();

     int numNormal() const;
     
     void allocateNormal(const ddbFieldDescription&, resFieldDataFloat&);
     void allocateNormal(const ddbFieldDescription&, resFieldDataDouble&);
     
     ddbField Normal(const ddbFieldDescription&, resFieldDataFloat&);
     ddbField Normal(const ddbFieldDescription&, resFieldDataDouble&);
     
     ddbQuaternionFloat ConstNormal(resOutputPositionEnm, const ddbPartInstance&,
				     int, const ddbElementClass&) const;
     ddbQuaternionDouble ConstDoubleNormal(resOutputPositionEnm, const ddbPartInstance&,
					    int, const ddbElementClass&) const;
     
     ddbQuaternionFloat normal(int) const;
     ddbQuaternionDouble doubleNormal(int) const;
     
     ddbFieldContainer normal() const;
     
     resNormalFrameShortcut Shortcut() const { return shortcut; }
     
private:
     resNormalFrameShortcut shortcut;
};

#endif
