/* -*- mode: c++ -*- */
#ifndef cmdKCommandDeliveryPrv_h
#define cmdKCommandDeliveryPrv_h

#include <g3dCamera.h>
#include <omuPrimTuple.h>

#include <cmdKKerSrvrBase.h>

#include <pytSessionLog.h>
#include <pytSessionStateLog.h>

class cmdKCommandDeliveryPrv : public cmdKKerSrvrBase
{

public:
	~cmdKCommandDeliveryPrv();

public:
	void ProcessCommand(const QString&, int journal);
	void ProcessMultiLineCommand(const QString&, int journal);
	void SetPendingViewCommand(const QString& sCmd, const g3dCamera& cPrev, const g3dCamera& cCurr);

	void SetLastActivity(void);
	time_t GetLastActivity(void);

    bool IsRecordingMacro(void);

public:
    virtual int SendCommand(const  void*);

    virtual int EvalCommand(const  void*);

    virtual int SendCliCommand(const  void*);

    virtual int SendMultiLineCommand(const  void*);

    virtual int SetTrigger(const  void*);

    virtual int SoftInterrupt(const  void*);

    virtual int DeleteMacro(const  void*);

    virtual int StartRecordingMacro(const  void*);

    virtual int StopRecordingMacro(const  void*);

    virtual int RunMacro(const  void*);

    virtual int GetMacroList(const  void*);

    virtual int InputValue(const  void*);

    virtual int InputValues(const  void*);

    virtual int WarningReplyValue(const  void*);

    virtual int LicenseReplyValue(const  void*);

    virtual int GuiTestActive(const  void*);

    virtual int StopValue(const  void*);

private:
    void SaveCommand(const QString&);

private:
    friend class cmdKCommandDeliveryRole;
    cmdKCommandDeliveryPrv();

private:
    void JournalViewCommand();

private:
    time_t lastActivity; // 48, 6
    pytSessionLog sessionLog; // 56, 7
    pytSessionStateLog sessionStateLog; // 192, 24

	bool attached; // 308

    bool replayCapture; // 328

    omuPrimTuple values; // 360

    bool commandRunning; // 576

    QString marcoFile; // 600, 75; 608, 76

	QString macros; // 628, 78; 632, 79

    cowListString list1; // 640
    cowListString list2; // 672
    cowListString list3; // 704
    cowListString list4; // 736

    QString str1;  // 768, 96; 776, 97;
    QString str2;  // 784, 98; 792, 99;
    QString command;  // 800, 100; 808, 101;

    QString ps1; // 816, 102; 824, 103
    QString ps2; // 832, 104; 840, 105


    QString viewCommand; // 896, 112; 904, 113
    g3dCamera prev; // 912
    g3dCamera current; // 1132

    PyObject* pickleModule; // 1352, 169
    PyObject* pickleDict;// 1360, 170
    PyObject* dumpsFunc;// 1368, 171

};

#endif
