/* -*- mode: c++ -*- */
#ifndef gfwSketchReposProxy_h
#define gfwSketchReposProxy_h

// Begin Local Includes

#include <qryGDictProxy.h>
#include <qryGMemberProxy.h>


// Forward declarations

// Class definition

class gfwSketchQueryProxy : public qryGMemberProxy
{

public:
    gfwSketchQueryProxy();
    ~gfwSketchQueryProxy();
    bool IsSketcherActive();

private:
    void ResetQuery();

private:

    // Copy constructor and operators with no definitions:
    gfwSketchQueryProxy(const gfwSketchQueryProxy&);
    gfwSketchQueryProxy& operator=(const gfwSketchQueryProxy&);
    int operator==(const gfwSketchQueryProxy&) const;
    int operator!=(const gfwSketchQueryProxy&) const;

};



class gfwSketchReposProxy : public qryGDictProxy
{
public:

    gfwSketchReposProxy();
    gfwSketchReposProxy(const QString& modelName);
    ~gfwSketchReposProxy();

    cowListString Keys();
    cowListString tempKeys();
private:
    // Method to check if a given sketch is a temporary sketch
    bool IsNotTemporarySketch(const QString&);
    ///////////////////////////////////////////////////////
    // Temporary strings which will be masked in the GUI
    QString profileString;  // 704, 88; 712, 89 profile
    QString sweepString;    // 720, 90; 728, 91 sweep
    QString editString;     // 736, 92; 744, 93 edit

};

#endif  // #ifdef gfwSketchReposProxy_h