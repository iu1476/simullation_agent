#ifndef CreatorForm_h
#define CreatorForm_h

#include <QDialog>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QPushButton>
#include <QTextEdit>
#include <QLineEdit>
#include <QLabel>
#include <QMessageBox>
#include <QScrollBar>
#include <Python.h>

class CreatorForm : public QDialog
{
    Q_OBJECT

public:
    CreatorForm(QWidget* parent = NULL);
    ~CreatorForm();

public slots:
    void pullCAEParameters();
    void callSolver();
    void uploadSolverResult();
    void initPlatform();
    void createStep();
    void modifyStepParameters();

private:
    void setupUI();
    void logMessage(const QString& message);
    PyObject* getMdbObject();
    
    QTextEdit* m_logTextEdit;
    QLineEdit* m_modelIdLineEdit;
    QLineEdit* m_stepNameLineEdit;
    QTextEdit* m_stepParamsTextEdit;
    QPushButton* m_pullParamsButton;
    QPushButton* m_callSolverButton;
    QPushButton* m_uploadResultButton;
    QPushButton* m_initPlatformButton;
    QPushButton* m_createStepButton;
    QPushButton* m_modifyStepParamsButton;
    
    // Creator instance will be created dynamically
    void* m_creator;
};

#endif
