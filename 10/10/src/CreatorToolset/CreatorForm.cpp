#include "CreatorForm.h"
#include <Python.h>
#include <QMessageBox>
#include "basBasis.h"
#include "basMdb.h"
#include "mdlRepository.h"
#include "kprCStepContainer.h"
#include "aifJob.h"
#include "aifModel.h"

CreatorForm::CreatorForm(QWidget* parent)
    : QDialog(parent),
      m_creator(NULL)
{
    setupUI();
}

CreatorForm::~CreatorForm()
{
    // Clean up Python resources
    if (m_creator)
    {
        Py_DECREF((PyObject*)m_creator);
        m_creator = NULL;
    }
}

void CreatorForm::setupUI()
{
    setWindowTitle("Creator Toolset");
    setMinimumSize(600, 400);
    
    QVBoxLayout* mainLayout = new QVBoxLayout(this);
    
    // Model ID input
    QHBoxLayout* modelIdLayout = new QHBoxLayout();
    QLabel* modelIdLabel = new QLabel("Model ID:", this);
    m_modelIdLineEdit = new QLineEdit(this);
    m_modelIdLineEdit->setText("1");
    modelIdLayout->addWidget(modelIdLabel);
    modelIdLayout->addWidget(m_modelIdLineEdit);
    mainLayout->addLayout(modelIdLayout);
    
    // Step name input
    QHBoxLayout* stepNameLayout = new QHBoxLayout();
    QLabel* stepNameLabel = new QLabel("Step Name:", this);
    m_stepNameLineEdit = new QLineEdit(this);
    m_stepNameLineEdit->setPlaceholderText("e.g., Step-1 (leave empty for auto-detect)");
    stepNameLayout->addWidget(stepNameLabel);
    stepNameLayout->addWidget(m_stepNameLineEdit);
    mainLayout->addLayout(stepNameLayout);
    
    // Step parameters input
    QLabel* stepParamsLabel = new QLabel("Step Parameters (Example - can copy and modify):", this);
    mainLayout->addWidget(stepParamsLabel);
    
    m_stepParamsTextEdit = new QTextEdit(this);
    QString exampleCode = "from sam import *\n"
                          "from samConstants import *\n"
                          "mdb.models['Job-1'].SpectrumAmplitude(name='Amp-1', specificationUnits=ACCELERATION, data=((20.0, 0.1, 0.0), (60.0, 0.2, 0.0), (320.0, 0.5, 0.0), (700.0, 1.0, 0.0), (2500.0, 5.0, 0.0), (1620.0, 10.0, 0.0), (980.0, 50.0, 0.0)))\n"
                          "mdb.models['Job-1'].ResponseSpectrumStep(name='Step-2', previous='Step-1', comp=SINGLE_DIRECTION, sum=CQC, components=(('Amp-1', 0.0, 0.0, 1.0, 1.0, 0.0),), directDamping=((1, 10, 1e-04),))";
    m_stepParamsTextEdit->setPlainText(exampleCode);
    m_stepParamsTextEdit->setMaximumHeight(120);
    mainLayout->addWidget(m_stepParamsTextEdit);
    
    // Button layout
    QHBoxLayout* buttonLayout = new QHBoxLayout();
    
    m_initPlatformButton = new QPushButton("Initialize Platform", this);
    connect(m_initPlatformButton, SIGNAL(clicked()), this, SLOT(initPlatform()));
    buttonLayout->addWidget(m_initPlatformButton);
    
    m_pullParamsButton = new QPushButton("Pull CAE Parameters", this);
    connect(m_pullParamsButton, SIGNAL(clicked()), this, SLOT(pullCAEParameters()));
    buttonLayout->addWidget(m_pullParamsButton);
    
    m_createStepButton = new QPushButton("Create Step", this);
    connect(m_createStepButton, SIGNAL(clicked()), this, SLOT(createStep()));
    buttonLayout->addWidget(m_createStepButton);
    
    m_modifyStepParamsButton = new QPushButton("Modify Step Parameters", this);
    connect(m_modifyStepParamsButton, SIGNAL(clicked()), this, SLOT(modifyStepParameters()));
    buttonLayout->addWidget(m_modifyStepParamsButton);
    
    m_callSolverButton = new QPushButton("Call Solver", this);
    connect(m_callSolverButton, SIGNAL(clicked()), this, SLOT(callSolver()));
    buttonLayout->addWidget(m_callSolverButton);
    
    m_uploadResultButton = new QPushButton("Upload Solver Result", this);
    connect(m_uploadResultButton, SIGNAL(clicked()), this, SLOT(uploadSolverResult()));
    buttonLayout->addWidget(m_uploadResultButton);
    
    mainLayout->addLayout(buttonLayout);
    
    // Log text edit
    QLabel* logLabel = new QLabel("Operation Log:", this);
    mainLayout->addWidget(logLabel);
    
    m_logTextEdit = new QTextEdit(this);
    m_logTextEdit->setReadOnly(true);
    mainLayout->addWidget(m_logTextEdit);
    
    // SAM software already initializes Python, no need to initialize again
}

void CreatorForm::logMessage(const QString& message)
{
    m_logTextEdit->append(message);
    m_logTextEdit->verticalScrollBar()->setValue(m_logTextEdit->verticalScrollBar()->maximum());
}

void CreatorForm::initPlatform()
{
    logMessage("Initializing platform integration...");
    
    try {
        // Add bin/Debug directory to Python path
        PyObject* sysModule = PyImport_ImportModule("sys");
        if (sysModule) {
            PyObject* pathList = PyObject_GetAttrString(sysModule, "path");
            PyObject* newPath = PyUnicode_FromString("D:\\Samdevelopment\\10\\10\\bin\\Debug");
            PyList_Append(pathList, newPath);
            Py_DECREF(newPath);
            
            // Print current Python path for debugging
            PyObject* pathStr = PyObject_Repr(pathList);
            if (pathStr) {
                char* pathChars = PyString_AsString(pathStr);
                if (pathChars) {
                    logMessage(QString("Python path: %1").arg(pathChars));
                }
                Py_DECREF(pathStr);
            }
            
            Py_DECREF(pathList);
            Py_DECREF(sysModule);
        } else {
            logMessage("Error: Failed to import sys module");
            PyErr_Print();
            return;
        }
        
        // Import creators module
        PyObject* pModule = PyImport_ImportModule("creators.creator");
        if (!pModule) {
            logMessage("Error: Failed to import creators.creator");
            
            // Print detailed error information
            PyObject* type = NULL;
            PyObject* value = NULL;
            PyObject* traceback = NULL;
            PyErr_Fetch(&type, &value, &traceback);
            
            if (type && value) {
                PyObject* str = PyObject_Str(value);
                if (str) {
                    char* errorMsg = PyString_AsString(str);
                    if (errorMsg) {
                        logMessage(QString("Error message: %1").arg(errorMsg));
                    }
                    Py_DECREF(str);
                }
            }
            
            PyErr_Clear();
            return;
        }
        
        // Get Creator class
        PyObject* pClass = PyObject_GetAttrString(pModule, "Creator");
        if (!pClass) {
            logMessage("Error: Failed to get Creator class");
            PyErr_Print();
            Py_DECREF(pModule);
            return;
        }
        
        // Create Creator instance
        m_creator = PyObject_CallObject(pClass, NULL);
        if (!m_creator) {
            logMessage("Error: Failed to create Creator instance");
            PyErr_Print();
            Py_DECREF(pClass);
            Py_DECREF(pModule);
            return;
        }
        
        // Initialize platform integration
        PyObject* pMethod = PyObject_GetAttrString((PyObject*)m_creator, "init_platform_integration");
        if (pMethod) {
            PyObject* pArgs = PyTuple_New(3);
            PyTuple_SetItem(pArgs, 0, PyUnicode_FromString("http://localhost:9999/api/v1"));
            PyTuple_SetItem(pArgs, 1, PyUnicode_FromString("admin"));
            PyTuple_SetItem(pArgs, 2, PyUnicode_FromString("123456"));
            
            PyObject* pResult = PyObject_CallObject(pMethod, pArgs);
            if (pResult) {
                logMessage("Platform integration initialized successfully");
                Py_DECREF(pResult);
            } else {
                logMessage("Error: Failed to initialize platform integration");
                PyErr_Print();
            }
            
            Py_DECREF(pArgs);
            Py_DECREF(pMethod);
        }
        
        Py_DECREF(pClass);
        Py_DECREF(pModule);
        
    } catch (...) {
        logMessage("Error: Exception occurred during platform initialization");
    }
}

PyObject* CreatorForm::getMdbObject()
{
    try {
        // Get real mdb object using SAM C++ API
        basBasis* basis = basBasis::Instance();
        if (basis) {
            const basMdb& mdb = basis->Fetch();
            
            // Try to get mdb from kernelAccess module first
            PyObject* kernelAccessModule = PyImport_ImportModule("kernelAccess");
            if (kernelAccessModule) {
                PyObject* mdbObject = PyObject_GetAttrString(kernelAccessModule, "mdb");
                if (mdbObject) {
                    Py_INCREF(mdbObject);
                    Py_DECREF(kernelAccessModule);
                    logMessage("Successfully obtained mdb object from kernelAccess module");
                    return mdbObject;
                }
                Py_DECREF(kernelAccessModule);
            }
            
            logMessage("Warning: Failed to get mdb object, returning None");
            
            // For now, return None - Python code will handle it
            Py_INCREF(Py_None);
            return Py_None;
        }
        logMessage("Error: Failed to get basBasis instance");
    } catch (...) {
        logMessage("Error: Exception occurred while getting mdb object");
    }
    
    Py_INCREF(Py_None);
    return Py_None;
}

void CreatorForm::pullCAEParameters()
{
    if (!m_creator) {
        logMessage("Error: Creator not initialized. Please click 'Initialize Platform' first.");
        return;
    }
    
    QString modelId = m_modelIdLineEdit->text().trimmed();
    if (modelId.isEmpty()) {
        logMessage("Error: Model ID cannot be empty");
        return;
    }
    
    logMessage("Pulling CAE parameters for model: " + modelId);
    
    try {
        // Get real mdb object
        PyObject* mdbObject = getMdbObject();
        
        // Call Python method with mdb object and model ID
        PyObject* pMethod = PyObject_GetAttrString((PyObject*)m_creator, "pull_cae_parameters");
        if (pMethod) {
            // Create tuple with mdb object and model ID
            PyObject* pArgs = PyTuple_New(2);
            PyTuple_SetItem(pArgs, 0, mdbObject);
            PyObject* pModelIdArg = PyUnicode_FromString(modelId.toUtf8().constData());
            PyTuple_SetItem(pArgs, 1, pModelIdArg);
            
            PyObject* pResult = PyObject_CallObject(pMethod, pArgs);
            if (pResult) {
                logMessage("CAE parameters pulled successfully");
                Py_DECREF(pResult);
            } else {
                logMessage("Error: Failed to pull CAE parameters");
                PyErr_Print();
            }
            
            Py_DECREF(pArgs);
            Py_DECREF(pMethod);
        } else {
            // If method is not found, still need to decref mdbObject
            Py_DECREF(mdbObject);
        }
        
    } catch (...) {
        logMessage("Error: Exception occurred during pulling CAE parameters");
    }
}

void CreatorForm::callSolver()
{
    if (!m_creator) {
        logMessage("Error: Creator not initialized. Please click 'Initialize Platform' first.");
        return;
    }
    
    QString modelId = m_modelIdLineEdit->text().trimmed();
    if (modelId.isEmpty()) {
        logMessage("Error: Model ID cannot be empty");
        return;
    }
    
    logMessage("Calling SAM solver for model: " + modelId);
    
    try {
        // Get real mdb object
        PyObject* mdbObject = getMdbObject();
        
        // Call Python method with mdb object and model ID
        PyObject* pMethod = PyObject_GetAttrString((PyObject*)m_creator, "call_solver");
        if (pMethod) {
            // Create tuple with mdb object and model ID
            PyObject* pArgs = PyTuple_New(2);
            PyTuple_SetItem(pArgs, 0, mdbObject);
            PyObject* pModelIdArg = PyUnicode_FromString(modelId.toUtf8().constData());
            PyTuple_SetItem(pArgs, 1, pModelIdArg);
            
            PyObject* pResult = PyObject_CallObject(pMethod, pArgs);
            if (pResult) {
                logMessage("Solver called successfully");
                Py_DECREF(pResult);
            } else {
                logMessage("Error: Failed to call solver");
                PyErr_Print();
            }
            
            Py_DECREF(pArgs);
            Py_DECREF(pMethod);
        } else {
            // If method is not found, still need to decref mdbObject
            Py_DECREF(mdbObject);
        }
        
    } catch (...) {
        logMessage("Error: Exception occurred during calling solver");
    }
}

void CreatorForm::createStep()
{
    if (!m_creator) {
        logMessage("Error: Creator not initialized. Please click 'Initialize Platform' first.");
        return;
    }
    
    QString modelId = m_modelIdLineEdit->text().trimmed();
    if (modelId.isEmpty()) {
        logMessage("Error: Model ID cannot be empty");
        return;
    }
    
    QString stepName = m_stepNameLineEdit->text().trimmed();
    QString stepParamsJson = m_stepParamsTextEdit->toPlainText().trimmed();
    
    if (stepParamsJson.isEmpty()) {
        logMessage("Error: Step parameters cannot be empty");
        return;
    }
    
    logMessage("Creating new step for model: " + modelId);
    if (!stepName.isEmpty()) {
        logMessage("Step name: " + stepName);
    } else {
        logMessage("Step name: Step-2 (default)");
    }
    logMessage("Parameters: " + stepParamsJson);
    
    try {
        // Get real mdb object
        PyObject* mdbObject = getMdbObject();
        
        // Call Python method with mdb object, model ID, step name, and parameters
        PyObject* pMethod = PyObject_GetAttrString((PyObject*)m_creator, "create_step");
        if (pMethod) {
            // Create tuple with 4 arguments: mdb, model_id, step_name, parameters
            PyObject* pArgs = PyTuple_New(4);
            PyTuple_SetItem(pArgs, 0, mdbObject);
            
            PyObject* pModelIdArg = PyUnicode_FromString(modelId.toUtf8().constData());
            PyTuple_SetItem(pArgs, 1, pModelIdArg);
            
            // Step name (can be None)
            PyObject* pStepNameArg;
            if (stepName.isEmpty()) {
                Py_INCREF(Py_None);
                pStepNameArg = Py_None;
            } else {
                pStepNameArg = PyUnicode_FromString(stepName.toUtf8().constData());
            }
            PyTuple_SetItem(pArgs, 2, pStepNameArg);
            
            // Parse JSON parameters
            PyObject* jsonModule = PyImport_ImportModule("json");
            if (!jsonModule) {
                logMessage("Error: Failed to import json module");
                Py_DECREF(pArgs);
                Py_DECREF(pMethod);
                return;
            }
            
            PyObject* loadsFunc = PyObject_GetAttrString(jsonModule, "loads");
            if (!loadsFunc) {
                logMessage("Error: Failed to get json.loads function");
                Py_DECREF(jsonModule);
                Py_DECREF(pArgs);
                Py_DECREF(pMethod);
                return;
            }
            
            PyObject* jsonStr = PyUnicode_FromString(stepParamsJson.toUtf8().constData());
            PyObject* pParamsArg = PyObject_CallObject(loadsFunc, PyTuple_Pack(1, jsonStr));
            Py_DECREF(jsonStr);
            Py_DECREF(loadsFunc);
            Py_DECREF(jsonModule);
            
            if (!pParamsArg) {
                logMessage("Error: Failed to parse JSON parameters");
                PyErr_Print();
                Py_DECREF(pArgs);
                Py_DECREF(pMethod);
                return;
            }
            
            PyTuple_SetItem(pArgs, 3, pParamsArg);
            
            PyObject* pResult = PyObject_CallObject(pMethod, pArgs);
            if (pResult) {
                // Check result
                PyObject* codeAttr = PyObject_GetAttrString(pResult, "get");
                if (codeAttr) {
                    PyObject* code = PyObject_CallObject(codeAttr, PyTuple_Pack(1, PyUnicode_FromString("code")));
                    if (code && PyInt_Check(code)) {
                        int codeValue = PyInt_AsLong(code);
                        if (codeValue == 200) {
                            logMessage("New step created successfully");
                        } else {
                            PyObject* msg = PyObject_CallObject(codeAttr, PyTuple_Pack(1, PyUnicode_FromString("msg")));
                            if (msg && PyUnicode_Check(msg)) {
                                char* msgStr = PyString_AsString(msg);
                                logMessage(QString("Error: %1").arg(msgStr));
                                Py_DECREF(msg);
                            }
                        }
                        Py_DECREF(code);
                    }
                    Py_DECREF(codeAttr);
                }
                Py_DECREF(pResult);
            } else {
                logMessage("Error: Failed to create new step");
                PyErr_Print();
            }
            
            Py_DECREF(pArgs);
            Py_DECREF(pMethod);
        } else {
            // If method is not found, still need to decref mdbObject
            Py_DECREF(mdbObject);
        }
        
    } catch (...) {
        logMessage("Error: Exception occurred during creating new step");
    }
}

void CreatorForm::modifyStepParameters()
{
    if (!m_creator) {
        logMessage("Error: Creator not initialized. Please click 'Initialize Platform' first.");
        return;
    }
    
    QString modelId = m_modelIdLineEdit->text().trimmed();
    if (modelId.isEmpty()) {
        logMessage("Error: Model ID cannot be empty");
        return;
    }
    
    QString stepName = m_stepNameLineEdit->text().trimmed();
    QString stepParamsJson = m_stepParamsTextEdit->toPlainText().trimmed();
    
    if (stepParamsJson.isEmpty()) {
        logMessage("Error: Step parameters cannot be empty");
        return;
    }
    
    logMessage("Modifying step parameters for model: " + modelId);
    if (!stepName.isEmpty()) {
        logMessage("Step name: " + stepName);
    }
    logMessage("Parameters: " + stepParamsJson);
    
    try {
        // Get real mdb object
        PyObject* mdbObject = getMdbObject();
        
        // Call Python method with mdb object, model ID, step name, and parameters
        PyObject* pMethod = PyObject_GetAttrString((PyObject*)m_creator, "modify_step_parameters");
        if (pMethod) {
            // Create tuple with 4 arguments: mdb, model_id, step_name, parameters
            PyObject* pArgs = PyTuple_New(4);
            PyTuple_SetItem(pArgs, 0, mdbObject);
            
            PyObject* pModelIdArg = PyUnicode_FromString(modelId.toUtf8().constData());
            PyTuple_SetItem(pArgs, 1, pModelIdArg);
            
            // Step name (can be None)
            PyObject* pStepNameArg;
            if (stepName.isEmpty()) {
                Py_INCREF(Py_None);
                pStepNameArg = Py_None;
            } else {
                pStepNameArg = PyUnicode_FromString(stepName.toUtf8().constData());
            }
            PyTuple_SetItem(pArgs, 2, pStepNameArg);
            
            // Parse JSON parameters
            PyObject* jsonModule = PyImport_ImportModule("json");
            if (!jsonModule) {
                logMessage("Error: Failed to import json module");
                Py_DECREF(pArgs);
                Py_DECREF(pMethod);
                return;
            }
            
            PyObject* loadsFunc = PyObject_GetAttrString(jsonModule, "loads");
            if (!loadsFunc) {
                logMessage("Error: Failed to get json.loads function");
                Py_DECREF(jsonModule);
                Py_DECREF(pArgs);
                Py_DECREF(pMethod);
                return;
            }
            
            PyObject* jsonStr = PyUnicode_FromString(stepParamsJson.toUtf8().constData());
            PyObject* pParamsArg = PyObject_CallObject(loadsFunc, PyTuple_Pack(1, jsonStr));
            Py_DECREF(jsonStr);
            Py_DECREF(loadsFunc);
            Py_DECREF(jsonModule);
            
            if (!pParamsArg) {
                logMessage("Error: Failed to parse JSON parameters");
                PyErr_Print();
                Py_DECREF(pArgs);
                Py_DECREF(pMethod);
                return;
            }
            
            PyTuple_SetItem(pArgs, 3, pParamsArg);
            
            PyObject* pResult = PyObject_CallObject(pMethod, pArgs);
            if (pResult) {
                // Check result
                PyObject* codeAttr = PyObject_GetAttrString(pResult, "get");
                if (codeAttr) {
                    PyObject* code = PyObject_CallObject(codeAttr, PyTuple_Pack(1, PyUnicode_FromString("code")));
                    if (code && PyInt_Check(code)) {
                        int codeValue = PyInt_AsLong(code);
                        if (codeValue == 200) {
                            logMessage("Step parameters modified successfully");
                        } else {
                            PyObject* msg = PyObject_CallObject(codeAttr, PyTuple_Pack(1, PyUnicode_FromString("msg")));
                            if (msg && PyUnicode_Check(msg)) {
                                char* msgStr = PyString_AsString(msg);
                                logMessage(QString("Error: %1").arg(msgStr));
                                Py_DECREF(msg);
                            }
                        }
                        Py_DECREF(code);
                    }
                    Py_DECREF(codeAttr);
                }
                Py_DECREF(pResult);
            } else {
                logMessage("Error: Failed to modify step parameters");
                PyErr_Print();
            }
            
            Py_DECREF(pArgs);
            Py_DECREF(pMethod);
        } else {
            // If method is not found, still need to decref mdbObject
            Py_DECREF(mdbObject);
        }
        
    } catch (...) {
        logMessage("Error: Exception occurred during modifying step parameters");
    }
}

void CreatorForm::uploadSolverResult()
{
    if (!m_creator) {
        logMessage("Error: Creator not initialized. Please click 'Initialize Platform' first.");
        return;
    }
    
    logMessage("Uploading solver result...");
    
    try {
        // Call upload_solver_result method
        PyObject* pMethod = PyObject_GetAttrString((PyObject*)m_creator, "upload_solver_result");
        if (pMethod) {
            PyObject* pArgs = PyTuple_New(0);
            
            PyObject* pResult = PyObject_CallObject(pMethod, pArgs);
            if (pResult) {
                logMessage("Solver result uploaded successfully");
                Py_DECREF(pResult);
            } else {
                logMessage("Error: Failed to upload solver result");
                PyErr_Print();
            }
            
            Py_DECREF(pArgs);
            Py_DECREF(pMethod);
        }
        
    } catch (...) {
        logMessage("Error: Exception occurred during uploading solver result");
    }
}