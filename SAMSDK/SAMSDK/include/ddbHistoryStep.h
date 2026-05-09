#ifndef ddbHistoryStep_h
#define ddbHistoryStep_h

// Begin local includes
#include <resHistoryStepShortcut.h>
#include <resFrame.h>
#include <ddbHistoryClock.h>
#include <cowListFloat.h>
#include <cowListDouble.h>
#include <ddbHistoryClockContainer.h>
#include <ddbHistoryContainer.h>
#include <cowCOW.h>
#include <ddrDdbContainer.h>

// Forward declarations
class ddbHistoryFloat;
class ddbHistoryDouble;
class ddbAssembly;
class ddbElementClass;
class ddbPartInstance;
class ddbSet;

class ddbHistoryStep
{
public:
     ddbHistoryStep(const resHistoryStepShortcut& shortcut);
     ddbHistoryStep(resHistoryStep* step, const ddrDdbContainer& ddbCont,
		     const resHistoryStepShortcut& shortcut);
     ddbHistoryStep();

     ~ddbHistoryStep();

     int numHistory() const;
     int timeStamp() const;
     int numClocks() const;
     bool hasPair() const;
     QString variableLabel(int index) const;

     ddbHistoryClock Clock();

     ddbHistoryClock clock( int clockIndex ) const;

     ddbHistoryClockContainer clock() const;

     ddbHistoryContainer history() const;
     ddbHistoryFloat floatHistory(int historyIndex) const;
     ddbHistoryDouble doubleHistory(int historyIndex) const;

     ddbHistoryFloat FloatHistory(ddbHistoryClock clock,
				   resOutputPositionEnm type,
				   int locationIndex,
				   const ddbPartInstance partInstance,
				   const ddbElementClass elemClass,
				   const QString &varLabel,
				   const QString &varDescription,
				   int elemNum,
				   const ddbSet set,
				   int integPtNum );

     ddbHistoryFloat FloatHistory(ddbHistoryClock clock,
				   resOutputPositionEnm type,
				   int locationIndex,
				   const ddbAssembly assembly,
				   const ddbElementClass elemClass,
				   const QString &varLabel,
				   const QString &varDescription,
				   int elemNum,
				   const ddbSet set,
				   int integPtNum );

     ddbHistoryFloat FloatHistory(ddbHistoryClock clock,
				   resOutputPositionEnm type,
				   int tracerNumber,
				   const ddbPartInstance partInstance,
				   const ddbElementClass aleClass,
				   const ddbElementClass tracerClass,
				   const QString& varLabel,
				   const QString& varDescription,
				   const ddbSet set,
				   int integPtNum );

     ddbHistoryFloat FloatHistory(ddbHistoryClock clock,
				   resOutputPositionEnm type,
				   const ddbPartInstance partInstance,
				   const QString& varLabel,
				   const QString& varDescription,
				   int nodeNum,
				   const ddbSet set );

     ddbHistoryFloat FloatHistory(ddbHistoryClock clock,
				   resOutputPositionEnm type,
				   const ddbAssembly assembly,
				   const QString& varLabel,
				   const QString& varDescription,
				   int nodeNum,
				   const ddbSet set );
     
     ddbHistoryFloat FloatHistory( ddbHistoryClock clock,
				    resOutputPositionEnm type,
				    const ddbPartInstance partInstance,
				    const ddbElementClass elemClass,
				    const QString& varLabel,
				    const QString& varDescription,
				    int elemNum,
				    int faceId,
				    const ddbSet set );

     ddbHistoryFloat FloatHistory( ddbHistoryClock clock,
				    resOutputPositionEnm type,
				    const ddbPartInstance partInstance,
				    const ddbElementClass elemClass,
				    const QString& varLabel,
				    const QString& varDescription,
				    int elemNum,
				    int faceId,
				    const ddbSet set,
				    int integPtNum );

     ddbHistoryFloat FloatHistory( ddbHistoryClock clock,
				    resOutputPositionEnm type,
				    const ddbPartInstance partInstance,
				    const ddbElementClass elemClass,
				    const QString& varLabel,
				    const QString& varDescription,
				    int elemNum,
				    const ddbSet set );

     ddbHistoryFloat FloatHistory( ddbHistoryClock clock,
				    resOutputPositionEnm type,
				    const ddbAssembly assembly,
				    const ddbElementClass elemClass,
				    const QString& varLabel,
				    const QString& varDescription,
				    int elemNum,
				    const ddbSet set );

     ddbHistoryFloat FloatHistory( ddbHistoryClock clock,
				    resOutputPositionEnm type,
				    const ddbPartInstance partInstance,
				    const QString& varLabel,
				    const QString& varDescription );

     ddbHistoryFloat FloatHistory( ddbHistoryClock clock,
				    resOutputPositionEnm type,
				    const ddbPartInstance partInstance,
				    const QString& varLabel,
				    const QString& varDescription,
				    const ddbSet set );

     ddbHistoryFloat FloatHistory( ddbHistoryClock clock,
				    resOutputPositionEnm type,
				    const ddbAssembly assembly,
				    const QString& varLabel,
				    const QString& varDescription,
				    const ddbSet set );

     ddbHistoryFloat FloatHistory( ddbHistoryClock clock,
				    resOutputPositionEnm type,
				    const QString& varLabel,
				    const QString& varDescription );    

     ddbHistoryDouble DoubleHistory(ddbHistoryClock clock,
				     resOutputPositionEnm type,
				     int locationIndex,
				     const ddbPartInstance partInstance,
				     const ddbElementClass elemClass,
				     const QString &varLabel,
				     const QString &varDescription,
				     int elemNum,
				     const ddbSet set,
				     int integPtNum );

     ddbHistoryDouble DoubleHistory(ddbHistoryClock clock,
				     resOutputPositionEnm type,
				     int locationIndex,
				     const ddbAssembly assembly,
				     const ddbElementClass elemClass,
				     const QString &varLabel,
				     const QString &varDescription,
				     int elemNum,
				     const ddbSet set,
				     int integPtNum );

     ddbHistoryDouble DoubleHistory(ddbHistoryClock clock,
				     resOutputPositionEnm type,
				     int tracerNumber,
				     const ddbPartInstance partInstance,
				     const ddbElementClass aleClass,
				     const ddbElementClass tracerClass,
				     const QString& varLabel,
				     const QString& varDescription,
				     const ddbSet set,
				     int integPtNum );

     ddbHistoryDouble DoubleHistory(ddbHistoryClock clock,
				     resOutputPositionEnm type,
				     const ddbPartInstance partInstance,
				     const QString& varLabel,
				     const QString& varDescription,
				     int nodeNum,
				     const ddbSet set );
     
     ddbHistoryDouble DoubleHistory(ddbHistoryClock clock,
				     resOutputPositionEnm type,
				     const ddbAssembly assembly,
				     const QString& varLabel,
				     const QString& varDescription,
				     int nodeNum,
				     const ddbSet set );
     
     ddbHistoryDouble DoubleHistory( ddbHistoryClock clock,
				      resOutputPositionEnm type,
				      const ddbPartInstance partInstance,
				      const ddbElementClass elemClass,
				      const QString& varLabel,
				      const QString& varDescription,
				      int elemNum,
				      int faceId,
				      const ddbSet set );

     ddbHistoryDouble DoubleHistory( ddbHistoryClock clock,
				      resOutputPositionEnm type,
				      const ddbPartInstance partInstance,
				      const ddbElementClass elemClass,
				      const QString& varLabel,
				      const QString& varDescription,
				      int elemNum,
				      int faceId,
				      const ddbSet set,
				      int integPtNum );

     ddbHistoryDouble DoubleHistory( ddbHistoryClock clock,
				      resOutputPositionEnm type,
				      const ddbPartInstance partInstance,
				      const ddbElementClass elemClass,
				      const QString& varLabel,
				      const QString& varDescription,
				      int elemNum,
				      const ddbSet set );

     ddbHistoryDouble DoubleHistory( ddbHistoryClock clock,
				      resOutputPositionEnm type,
				      const ddbAssembly assembly,
				      const ddbElementClass elemClass,
				      const QString& varLabel,
				      const QString& varDescription,
				      int elemNum,
				      const ddbSet set );

     ddbHistoryDouble DoubleHistory( ddbHistoryClock clock,
				      resOutputPositionEnm type,
				      const ddbPartInstance partInstance,
				      const QString& varLabel,
				      const QString& varDescription );

     ddbHistoryDouble DoubleHistory( ddbHistoryClock clock,
				      resOutputPositionEnm type,
				      const ddbPartInstance partInstance,
				      const QString& varLabel,
				      const QString& varDescription,
				      const ddbSet set );

     ddbHistoryDouble DoubleHistory( ddbHistoryClock clock,
				      resOutputPositionEnm type,
				      const ddbAssembly assembly,
				      const QString& varLabel,
				      const QString& varDescription,
				      const ddbSet set );
     
     ddbHistoryDouble DoubleHistory( ddbHistoryClock clock,
				      resOutputPositionEnm type,
				      const QString& varLabel,
				      const QString& varDescription );      
     
     void appendTimeData( int clockIndex, float time);
     void appendTimeData( int clockIndex, double time);

     void appendHistoryData( int histIndex, float data);
     void appendHistoryData( int histIndex, double data);

     void historyTimeAndData(int index, cowListFloat& data,
			     cowListFloat& time) const;

     void historyTimeAndData(int index, cowListDouble& data,
			     cowListFloat& time) const;

     void initializeBuffer(int presize, int maxBufferSize);
     void flushBuffer() const;
     ddbHistoryBuffer* historyBuffer() { return buffer; }
     void checkIn() const;
     void setPair(int,resPairEnm);
     void setFilterName(int,const QString& filter);

     void preSizeClockContainer(int ps);
     void preSizeHistoryContainer(int ps);

     void resetHistoryData(float lastStepTime, float stepTime);

     resHistoryStepShortcut Shortcut() const { return shortcut; }
     

private:
     resHistoryStepShortcut shortcut;
     ddbHistoryBuffer* buffer;
     resHistoryStep* histStep;
     ddrDdbContainer ddbContainer;
};
COWCOW_DECL(ddbHistoryStep)
#endif

