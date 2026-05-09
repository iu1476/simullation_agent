// -*- Mode: C++ -*-
#ifndef gdyBaseScene_h
#define gdyBaseScene_h

// Begin local includes
#include <smgScene.h>
#include <sesCDisplayOptions.h>

// Forward declarations

class gdyEditor;
class gdySelectionControl;
class omuArguments;

// Class definition

// This class represents a scene that has a gdyEditor.
class gdyBaseScene : public smgScene
{
public:
    gdyBaseScene(int vp);
    gdyBaseScene(int vp, const QString& layerName, const gdyBaseScene&);
    ~gdyBaseScene();

    // Type identification (not for messaging)
    virtual typTypeTag DynTypeId() const;
    static typTypeTag TypeId();

    virtual gdyEditor* Editor() = 0;

    virtual void DisplayOptionsUpdate();

    const sesCDisplayOptions& GetDisplayOptions() const { return _displayOptions; }
	virtual void SetDisplayOptions(const sesCDisplayOptions&);

    virtual void pickPointStepDone() { usingPickStep = false; }

    virtual modCPickStep* getPickPointStep(int seq);
    virtual modCPickStep* getPickStep(const sesCPickGC& args, int seq);

    virtual void unpackRotationCenter(const QString&, int ndLbl, g3dPoint& pt, omuPrimTuple&) const;
    virtual void ShowDisplayGroup(omuArguments& args) const;

    // Perform any common rendering operations before/after scene drawing
    virtual void FinishRendering(gdrRenderer&, bool bDrawMovie = false, int nStage = 0);
    // Stage: 0-All, 1-drawings and images, 2-annotations

    virtual smgSelectionControl* GetSelectionControl();

protected:

    void SetSelectionControl(gdySelectionControl* sc) { _selectionControl = sc; }

    sesCDisplayOptions  _displayOptions; // 368, 92
    gdySelectionControl* _selectionControl; // 1200, 150
    bool	         usingPickStep; // 1208, 1208
};

#endif