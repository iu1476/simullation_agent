/* -*- mode: c++ -*- */
#ifndef mmgKHighlighter_h
#define mmgKHighlighter_h

// Begin Local Includes
#include <cowBtree.h>
#include <cowListString.h>

// Forward declarations

class mmgKHighlighter;

typedef mmgKHighlighter* mmgKHighlighterP;
COWBTREE_DECL(cowListString, mmgKHighlighterP, mmgKHighlighterMap);

class mmgKHighlighter
{
public:
    virtual void Highlight(const cowListString& path) = 0;
    virtual void Unhighlight() = 0;
};

#endif  // #ifdef mmgKHighlighter_h