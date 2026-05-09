#ifndef ddbFrame_h
#define ddbFrame_h

///////////////////////////////////////////////////////////////////////////////
//
// File Name: ddbFrame.h
//
// Description:  Root results object on ddb
//
// Includes

// Begin local includes

#include <ddbFieldFrame.h>
#include <resFrameShortcut.h>
#include <ddbPredefinedFieldFrame.h>
#include <ddbNormalFrame.h>
#include <cowCOW.h>

// Class definition

class ddbFrame
{
  public:
     ddbFrame(const resFrameShortcut&);
     ddbFrame();

     void setDefaultPrimaryVariable(int);
     void setDefaultDeformedVariable(int);
     int defaultPrimaryVariable() const;
     int defaultDeformedVariable() const;
     float time() const;
     int incrementNumber() const;
     QString frameLabel() const;
     QString loadCaseName() const;
     void setTime(float);
     void setTime(double);
     void setIncrementNumber(int);
     void setFrameLabel(QString&);
     void setFrameAssociation(int modeNumber,
			      ddbFrame& frame);
     void setModeNumber(int modeNumber);
     void setImaginary();
     void setLoadCaseName(const QString& loadCaseName);

     int getModeNumber() const;
     ddbFrame getAssociatedFrame() const;
     bool hasAssociation() const;
     bool hasModeNumber() const;
     bool hasField() const;
     bool hasPredefinedField() const;
     bool hasNormal() const;
     bool hasLoadCase() const;
     bool isImaginary() const;
     ddbFieldFrame FieldFrame();
     ddbPredefinedFieldFrame PredefinedFieldFrame();
     ddbFieldFrame fieldFrame() const;
     ddbPredefinedFieldFrame predefinedFieldFrame() const;
     ddbNormalFrame NormalFrame();
     ddbNormalFrame normalFrame() const;

     resFrameShortcut Shortcut() const { return shortcut; }

private:
    resFrameShortcut shortcut;
};

// Define class handler
COWCOW_DECL(ddbFrame);

#endif // ddbFrame_h
