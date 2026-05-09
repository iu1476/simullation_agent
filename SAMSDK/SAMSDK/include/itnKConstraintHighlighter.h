/* -*- mode: c++ -*- */

#ifndef itnKConstraintHighlighter_h
#define itnKConstraintHighlighter_h

// Begin local includes

#include <mmgKHighlighter.h>
#include <omiSingleton.h>
#include <omuVarrayPtr.h>
#include <cowListInt.h>

class itnKConstraintHighlighter :
    public mmgKHighlighter,
    public omiSingleton<itnKConstraintHighlighter>
{
    friend class omiSingleton<itnKConstraintHighlighter>;

public:

    ~itnKConstraintHighlighter();

    // Implementation of the mmgKHighlighter interface

    void Highlight(const cowListString& path);
    void Unhighlight();

private:

    itnKConstraintHighlighter();

    void HighlightRegion(const QString& constraintName);
    void UnhighlightRegions();
    QString constraintNameFromPath(const cowListString& path);

    omuVarrayPtr hitRecords1;
    omuVarrayPtr hitRecords2;
    cowListInt instances;
};

#endif