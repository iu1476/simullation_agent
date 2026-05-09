#ifndef ddbFrameContainer_h
#define ddbFrameContainer_h

// Begin local includes
#include <ddbFrame.h>
#include <resFrameContainerShortcut.h>
#include <resFrameContainer.h>

// Forward declarations

// Class definition

class ddbFrameContainer
{
public:

    ddbFrameContainer(resFrameContainerShortcut sc);

    ddbFrame get(int frameIndex) const;
    void append(const ddbFrame&);

    int size() const;
    void flush() const;
    void release(int frameIndex) const;
    void release() const;

    resFrameContainerShortcut Shortcut() const { return shortcut; }
private:
    resFrameContainerShortcut shortcut;
};

#endif