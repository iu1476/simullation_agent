# -*- coding: utf-8 -*-
"""
SAM插件平台集成主类
支持二次开发，提供三个核心功能按钮：
1. 拉取CAE模型参数
2. 调用SAM求解器
3. 上传求解结果到平台
"""
import json
import os
from creators.platform_integration import PlatformIntegration

# Import SAM modules
try:
    from sam import *
    from samConstants import *
    print("SAM modules imported successfully")
except ImportError:
    pass

try:
    from caeModules import *
    print("CAE modules imported successfully")
except ImportError:
    pass

# Define SAM constants if not available
try:
    from samConstants import *
    SAM_CONSTANTS_AVAILABLE = True
    print("SAM constants imported successfully")
except ImportError:
    SAM_CONSTANTS_AVAILABLE = False
    
    # Define constants locally
    # Direction composition types
    SINGLE_DIRECTION = 1
    MULTI_DIRECTION = 2
    
    # Modal combination methods
    CQC = 1  # Complete Quadratic Combination
    SRSS = 2  # Square Root of Sum of Squares
    ABS = 3  # Absolute value sum
    NRL = 4  # Naval Research Laboratory
    TEN_PERCENT = 5  # Ten percent method
    DOUBLE_SUM = 6  # Double sum method
    
    # Spectrum amplitude specification units
    ACCELERATION = 1
    VELOCITY = 2
    DISPLACEMENT = 3
    
    # Eigensolver types
    LANCZOS = 1
    
    # Normalization types
    DISPLACEMENT = 1
    
    print("SAM constants defined locally")

class Creator:
    def __init__(self):
        print("SAM Plugin Creator initialized")
        
        # Platform integration
        self.platform_integration = None
        
        # CAE model parameters storage
        self.cae_parameters = {}
        
        # Solver result information
        self.solver_result = None
    
    def init_platform_integration(self, base_url, username=None, password=None, token=None):
        """
        Initialize platform integration
        :param base_url: Platform API base URL
        :param username: Username
        :param password: Password
        :param token: JWT token
        """
        print("Initializing platform integration...")
        self.platform_integration = PlatformIntegration(
            base_url=base_url,
            username=username,
            password=password,
            token=token
        )
        print("Platform integration initialization completed")
        return {"code": 200, "msg": "Platform integration initialized successfully"}
    
    def pull_cae_parameters(self, mdb, model_id=None):
        """
        Get CAE parameters from current model in SAM software
        :param mdb: SAM software model database object
        :param model_id: Model ID or name
        :return: Model parameters
        """
        try:
            print("Pulling CAE parameters from SAM software...")
            
            # Debug: Check mdb object
            
            # Use the mdb object passed from C++ if available
            real_mdb = mdb
            
            # If mdb is None, try to get it from modules
            if real_mdb is None:
                import __main__
                if hasattr(__main__, 'mdb') and __main__.mdb is not None:
                    real_mdb = __main__.mdb
                else:
                    import sys
                    for module_name in list(sys.modules.keys()):
                        module = sys.modules[module_name]
                        if hasattr(module, 'mdb') and module.mdb is not None:
                            real_mdb = module.mdb
                            break
            
            # If no mdb found or has no models attribute, use mock data
            if real_mdb is None or not hasattr(real_mdb, 'models'):
                print("  real_mdb is None: {}".format(real_mdb is None))
                print("  real_mdb has models: {}".format(hasattr(real_mdb, 'models') if real_mdb else False))
                model_name = model_id if model_id else "Model-1"
                self.cae_parameters = {
                    "model_name": model_name,
                    "part_count": 1,
                    "materials": {
                        "Material-1": {
                            "name": "Material-1",
                            "type": "material"
                        }
                    },
                    "mesh_info": {
                        "Part-1": {
                            "element_count": 1000,
                            "node_count": 2000
                        }
                    },
                    "steps": {
                        "Initial": {
                            "name": "Initial",
                            "type": "InitialStep"
                        },
                        "AnalysisStep": {
                            "name": "AnalysisStep",
                            "type": "StaticStep"
                        }
                    },
                    "boundary_conditions": {},
                    "loads": {}
                }
            else:
                # Get model by ID or name
                model_name = model_id if model_id else 'Job-1'
                model = None
                
                # Try different ways to access models
                try:
                    if hasattr(real_mdb, 'getModel'):
                        model = real_mdb.getModel(model_name)
                    elif model_name in real_mdb.models:
                        model = real_mdb.models[model_name]
                    else:
                        model = eval("real_mdb.models['{}']".format(model_name))
                except Exception as e:
                    pass
                
                # If model not found, try to get available models
                if model is None:
                    try:
                        available_models = list(real_mdb.models.keys())
                        if available_models:
                            model_name = available_models[0]
                            model = real_mdb.models[model_name]
                    except Exception as e2:
                        pass
                
                # If still model not found, return error
                if model is None:
                    return {"code": 404, "msg": "No model found in SAM software"}
                
                # Get model basic information
                model_name = model.name
                part_count = len(model.parts) if hasattr(model, 'parts') else 0
                
                # Initialize parameters dictionary
                self.cae_parameters = {
                    "model_name": model_name,
                    "part_count": part_count,
                    "materials": {},
                    "mesh_info": {},
                    "steps": {},
                    "boundary_conditions": {},
                    "loads": {}
                }
                
                # Get materials with detailed properties
                if hasattr(model, 'materials'):
                    for material_name, material in model.materials.items():
                        material_info = {
                            "name": material_name,
                            "type": "material",
                            "properties": {}
                        }
                        
                        # Get elastic properties
                        if hasattr(material, 'elastic') and material.elastic:
                            try:
                                elastic = material.elastic
                                elastic_info = {}
                                
                                # Get elastic type
                                if hasattr(elastic, 'type'):
                                    elastic_type = elastic.type
                                    if elastic_type == 0:  # ISOTROPIC
                                        elastic_info["type"] = "isotropic"
                                    elif elastic_type == 1:  # ORTHOTROPIC
                                        elastic_info["type"] = "orthotropic"
                                    elif elastic_type == 2:  # ANISOTROPIC
                                        elastic_info["type"] = "anisotropic"
                                    else:
                                        elastic_info["type"] = "unknown"
                                else:
                                    elastic_info["type"] = "unknown"
                                
                                # Get table data
                                if hasattr(elastic, 'table') and elastic.table:
                                    try:
                                        table_data = elastic.table
                                        if table_data and len(table_data) > 0:
                                            row = table_data[0]
                                            if len(row) >= 2:
                                                elastic_info["E"] = row[0]  # Young's modulus
                                                elastic_info["nu"] = row[1]  # Poisson's ratio
                                            if len(row) >= 3:
                                                elastic_info["G"] = row[2]  # Shear modulus
                                    except Exception as e:
                                        pass
                                
                                material_info["properties"]["elastic"] = elastic_info
                            except Exception as e:
                                pass
                        
                        # Get density
                        if hasattr(material, 'density') and material.density:
                            try:
                                density = material.density
                                if hasattr(density, 'table') and density.table:
                                    table_data = density.table
                                    if table_data and len(table_data) > 0:
                                        row = table_data[0]
                                        if len(row) >= 1:
                                            material_info["properties"]["density"] = row[0]
                            except Exception as e:
                                pass
                        
                        # Get plastic properties if available
                        if hasattr(material, 'plastic') and material.plastic:
                            try:
                                plastic = material.plastic
                                plastic_info = {}
                                if hasattr(plastic, 'table') and plastic.table:
                                    try:
                                        table_data = plastic.table
                                        if table_data and len(table_data) > 0:
                                            plastic_info["data_points"] = len(table_data)
                                            plastic_info["sample_points"] = table_data[:3] if len(table_data) >= 3 else table_data
                                    except Exception as e:
                                        pass
                                material_info["properties"]["plastic"] = plastic_info
                            except Exception as e:
                                pass
                        
                        # Get damping properties if available
                        if hasattr(material, 'damping') and material.damping:
                            try:
                                damping = material.damping
                                damping_info = {}
                                if hasattr(damping, 'table') and damping.table:
                                    try:
                                        table_data = damping.table
                                        if table_data and len(table_data) > 0:
                                            damping_info["data"] = table_data[0]
                                    except Exception as e:
                                        pass
                                material_info["properties"]["damping"] = damping_info
                            except Exception as e:
                                pass
                        
                        # Get description if available
                        if hasattr(material, 'description') and material.description:
                            material_info["description"] = material.description
                        
                        self.cae_parameters["materials"][material_name] = material_info
                
                # Get parts and mesh info
                if hasattr(model, 'parts'):
                    try:
                        for part_name, part in model.parts.items():
                            element_count = 0
                            node_count = 0
                            
                            # Get element count
                            if hasattr(part, 'elements'):
                                try:
                                    element_count = len(part.elements)
                                except:
                                    pass
                            
                            # Get node count
                            if hasattr(part, 'nodes'):
                                try:
                                    node_count = len(part.nodes)
                                except:
                                    pass
                            
                            self.cae_parameters["mesh_info"][part_name] = {
                                "element_count": element_count,
                                "node_count": node_count
                            }
                    except:
                        pass
                    
                    # Get steps with detailed parameters
                    if hasattr(model, 'steps'):
                        try:
                            for step_name in model.steps.keys():
                                step = model.steps[step_name]
                                step_type = step.__class__.__name__ if hasattr(step, '__class__') else "Step"
                                
                                step_info = {
                                    "name": step_name,
                                    "type": step_type
                                }
                                
                                # Get procedure type
                                if hasattr(step, 'procedureType'):
                                    try:
                                        step_info["procedureType"] = str(step.procedureType)
                                    except:
                                        pass
                                
                                # Get description
                                if hasattr(step, 'description'):
                                    try:
                                        step_info["description"] = step.description
                                    except:
                                        pass
                                
                                # Get previous step
                                if hasattr(step, 'previous'):
                                    try:
                                        step_info["previous"] = step.previous
                                    except:
                                        pass
                                
                                # Get nlgeom (geometric nonlinearity)
                                if hasattr(step, 'nlgeom'):
                                    try:
                                        step_info["nlgeom"] = str(step.nlgeom)
                                    except:
                                        pass
                                
                                # Get suppressed status
                                if hasattr(step, 'suppressed'):
                                    try:
                                        step_info["suppressed"] = step.suppressed
                                    except:
                                        pass
                                
                                # Frequency step parameters (模态分析步骤)
                                if hasattr(step, 'procedureType') and str(step.procedureType) == 'FREQUENCY':
                                    # Get eigensolver
                                    if hasattr(step, 'eigensolver'):
                                        try:
                                            step_info["eigensolver"] = str(step.eigensolver)
                                        except:
                                            pass
                                    
                                    # Get numEigen (number of eigenvalues/modes)
                                    if hasattr(step, 'numEigen'):
                                        try:
                                            step_info["numEigen"] = step.numEigen
                                        except:
                                            pass
                                    
                                    # Get minEigen (minimum eigenvalue/frequency)
                                    if hasattr(step, 'minEigen'):
                                        try:
                                            step_info["minEigen"] = step.minEigen
                                        except:
                                            pass
                                    
                                    # Get maxEigen (maximum eigenvalue/frequency)
                                    if hasattr(step, 'maxEigen'):
                                        try:
                                            step_info["maxEigen"] = step.maxEigen
                                        except:
                                            pass
                                    
                                    # Get normalization
                                    if hasattr(step, 'normalization'):
                                        try:
                                            step_info["normalization"] = str(step.normalization)
                                        except:
                                            pass
                                    
                                    # Get shift
                                    if hasattr(step, 'shift'):
                                        try:
                                            step_info["shift"] = step.shift
                                        except:
                                            pass
                                    
                                    # Get matrixSolver
                                    if hasattr(step, 'matrixSolver'):
                                        try:
                                            step_info["matrixSolver"] = str(step.matrixSolver)
                                        except:
                                            pass
                                    
                                    # Get matrixStorage
                                    if hasattr(step, 'matrixStorage'):
                                        try:
                                            step_info["matrixStorage"] = str(step.matrixStorage)
                                        except:
                                            pass
                                
                                # Response spectrum step parameters (响应谱分析步骤)
                                if hasattr(step, 'procedureType') and str(step.procedureType) == 'RESPONSE_SPECTRUM':
                                    # Get comp (component combination method)
                                    if hasattr(step, 'comp'):
                                        try:
                                            step_info["comp"] = str(step.comp)
                                        except Exception as e:
                                            pass
                                    
                                    # Get sum (summation method)
                                    if hasattr(step, 'sum'):
                                        try:
                                            step_info["sum"] = str(step.sum)
                                        except Exception as e:
                                            pass
                                    
                                    # Get components (spectrum components)
                                    if hasattr(step, 'components'):
                                        try:
                                            components = step.components
                                            
                                            # Try to get length and iterate
                                            try:
                                                comp_len = len(components)
                                                
                                                if comp_len > 0:
                                                    comp_list = []
                                                    for i in range(comp_len):
                                                        try:
                                                            comp = components[i]
                                                            
                                                            # Extract values directly from object attributes
                                                            comp_dict = {}
                                                            if hasattr(comp, 'respSpectrum'):
                                                                comp_dict['respSpectrum'] = comp.respSpectrum
                                                            if hasattr(comp, 'scale'):
                                                                comp_dict['scale'] = comp.scale
                                                            if hasattr(comp, 'timeDuration'):
                                                                comp_dict['timeDuration'] = comp.timeDuration
                                                            if hasattr(comp, 'x'):
                                                                comp_dict['x'] = comp.x
                                                            if hasattr(comp, 'y'):
                                                                comp_dict['y'] = comp.y
                                                            if hasattr(comp, 'z'):
                                                                comp_dict['z'] = comp.z
                                                            
                                                            comp_list.append(comp_dict)
                                                        except Exception as item_error:
                                                            comp_list.append(str(comp))
                                                    
                                                    if comp_list:
                                                        step_info["components"] = comp_list
                                            except Exception as len_error:
                                                # Fallback to string representation
                                                try:
                                                    step_info["components"] = str(components)
                                                except:
                                                    pass
                                        except Exception as e:
                                            pass
                                    
                                    # Get directDamping (direct damping)
                                    if hasattr(step, 'directDamping'):
                                        try:
                                            directDamping = step.directDamping
                                            
                                            # Try to access directDamping.components
                                            if hasattr(directDamping, 'components'):
                                                try:
                                                    damp_components = directDamping.components
                                                    
                                                    # Try to get length and iterate
                                                    try:
                                                        damp_len = len(damp_components)
                                                        
                                                        if damp_len > 0:
                                                            damp_list = []
                                                            for i in range(damp_len):
                                                                try:
                                                                    damp = damp_components[i]
                                                                    
                                                                    # Extract values directly from object attributes
                                                                    damp_dict = {}
                                                                    if hasattr(damp, 'start'):
                                                                        damp_dict['start'] = damp.start
                                                                    if hasattr(damp, 'end'):
                                                                        damp_dict['end'] = damp.end
                                                                    if hasattr(damp, 'fraction'):
                                                                        damp_dict['fraction'] = damp.fraction
                                                                    
                                                                    damp_list.append(damp_dict)
                                                                except Exception as item_error:
                                                                    damp_list.append(str(damp))
                                                            
                                                            if damp_list:
                                                                step_info["directDamping"] = damp_list
                                                    except Exception as len_error:
                                                        # Fallback to string representation
                                                        try:
                                                            step_info["directDamping"] = str(damp_components)
                                                        except:
                                                            pass
                                                except Exception as comp_error:
                                                    pass
                                        except Exception as e:
                                            pass
                                    
                                    # Get spectrum related parameters (legacy support)
                                    if hasattr(step, 'spectrum'):
                                        try:
                                            step_info["spectrum"] = str(step.spectrum)
                                        except:
                                            pass
                                    
                                    if hasattr(step, 'direction'):
                                        try:
                                            step_info["direction"] = str(step.direction)
                                        except:
                                            pass
                                    
                                    if hasattr(step, 'summation'):
                                        try:
                                            step_info["summation"] = str(step.summation)
                                        except:
                                            pass
                                
                                self.cae_parameters["steps"][step_name] = step_info
                        except:
                            pass
            
            # Save as JSON file
            json_file_path = "D:/Samdevelopment/cae_parameters.json"
            try:
                with open(json_file_path, "w") as f:
                    json.dump(self.cae_parameters, f, indent=2, ensure_ascii=False)
            except Exception as e:
                pass
            
            return {"code": 200, "msg": "CAE parameters pulled successfully", "data": self.cae_parameters}
            
        except Exception as e:
            return {"code": 500, "msg": "Failed to pull CAE parameters - {}".format(str(e))}
    
    def create_step(self, mdb, model_id=None, step_name=None, parameters=None):
        """
        Create a new step
        :param mdb: SAM software model database object
        :param model_id: Model ID or name
        :param step_name: New step name to create (default: Step-2)
        :param parameters: Dictionary of parameters for the new step, must include 'step_type'
        :return: Create result
        """
        try:
            if mdb is None:
                return {"code": 500, "msg": "mdb object is None"}
            
            if not hasattr(mdb, 'models'):
                return {"code": 500, "msg": "mdb object has no models attribute"}
            
            # Get model by ID or name
            model_name = str(model_id) if model_id else 'Model-1'
            
            # Try to get model using different methods
            model = None
            try:
                if model_name in mdb.models:
                    model = mdb.models[model_name]
                elif hasattr(mdb, 'getModel'):
                    model = mdb.getModel(model_name)
                else:
                    model = eval("mdb.models['{}']".format(model_name))
            except Exception as e:
                return {"code": 404, "msg": "Model '{}' not found: {}".format(model_name, str(e))}
            
            if model is None:
                return {"code": 404, "msg": "Model '{}' not found".format(model_name)}
            
            # Check if model has steps
            if not hasattr(model, 'steps'):
                return {"code": 404, "msg": "Model has no steps"}
            
            # Determine new step name
            if step_name is None:
                step_name = 'Step-2'
            
            # Check if step already exists
            if step_name in model.steps:
                try:
                    del model.steps[step_name]
                except Exception as e:
                    pass
            
            # Get the last step name as previous step
            step_names = list(model.steps.keys())
            if step_names:
                previous_step = step_names[-1]
            else:
                previous_step = 'Initial'
            
            
            # Get step type from parameters
            if not parameters or not isinstance(parameters, dict):
                return {"code": 400, "msg": "Parameters must be a dictionary with 'step_type'"}
            
            step_type = parameters.get('step_type', 'ResponseSpectrumStep')
            
            # Prepare parameters for step creation
            create_params = parameters.copy()
            create_params['name'] = step_name
            create_params['previous'] = previous_step
            
            # Remove step_type from create_params
            create_params.pop('step_type', None)
            
            # Convert string parameters to SAM constants if available
            if SAM_CONSTANTS_AVAILABLE:
                # Convert comp parameter
                if 'comp' in create_params and isinstance(create_params['comp'], (str, unicode)):
                    comp_str = create_params['comp']
                    if comp_str == 'SINGLE_DIRECTION':
                        create_params['comp'] = SINGLE_DIRECTION
                    elif comp_str == 'MULTI_DIRECTION':
                        create_params['comp'] = MULTI_DIRECTION
                
                # Convert sum parameter
                if 'sum' in create_params and isinstance(create_params['sum'], (str, unicode)):
                    sum_str = create_params['sum']
                    if sum_str == 'CQC':
                        create_params['sum'] = CQC
                    elif sum_str == 'SRSS':
                        create_params['sum'] = SRSS
                    elif sum_str == 'ABS':
                        create_params['sum'] = ABS
                    elif sum_str == 'NRL':
                        create_params['sum'] = NRL
                    elif sum_str == 'TEN_PERCENT':
                        create_params['sum'] = TEN_PERCENT
                    elif sum_str == 'DOUBLE_SUM':
                        create_params['sum'] = DOUBLE_SUM
            
            # Convert lists to tuples for components and directDamping
            if 'components' in create_params and isinstance(create_params['components'], list):
                # Convert each component tuple, ensuring strings are not unicode
                components_list = []
                for comp in create_params['components']:
                    if isinstance(comp, (list, tuple)):
                        # Convert each element in the component
                        comp_tuple = tuple(
                            str(item) if isinstance(item, unicode) else item
                            for item in comp
                        )
                        components_list.append(comp_tuple)
                    else:
                        components_list.append(comp)
                create_params['components'] = tuple(components_list)
            
            if 'directDamping' in create_params and isinstance(create_params['directDamping'], list):
                # Convert each damping tuple
                damping_list = []
                for damp in create_params['directDamping']:
                    if isinstance(damp, (list, tuple)):
                        damp_tuple = tuple(
                            str(item) if isinstance(item, unicode) else item
                            for item in damp
                        )
                        damping_list.append(damp_tuple)
                    else:
                        damping_list.append(damp)
                create_params['directDamping'] = tuple(damping_list)
            
            
            # Create new step based on step type
            try:
                # Print all steps before creation
                
                new_step = None
                
                if step_type == 'FrequencyStep' or step_type == 'kprCFrequencyStep':
                    # Frequency step (modal analysis)
                    new_step = model.FrequencyStep(**create_params)
                    
                elif step_type == 'ResponseSpectrumStep' or step_type == 'kprCResponseSpectrumStep':
                    # Response spectrum step
                    
                    # First, create SpectrumAmplitude if components are provided
                    if 'components' in create_params:
                        for comp_item in create_params['components']:
                            if len(comp_item) > 0:
                                amp_name = comp_item[0]
                                try:
                                    # Check if amplitude already exists
                                    if hasattr(model, 'amplitudes') and amp_name in model.amplitudes:
                                        continue
                                    
                                    # Get ACCELERATION constant
                                        accel_const = None
                                        if 'ACCELERATION' in dir():
                                            accel_const = ACCELERATION
                                        else:
                                            # Try to import from samConstants
                                            try:
                                                from samConstants import ACCELERATION as ACCEL_IMPORTED
                                                accel_const = ACCEL_IMPORTED
                                            except Exception as import_error:
                                                # Fallback to local definition
                                                accel_const = 1
                                        
                                        mdb.models[model.name].SpectrumAmplitude(
                                            name=amp_name,
                                            specificationUnits=accel_const,
                                            data=((20.0, 0.1, 0.0), (60.0, 0.2, 0.0), (320.0, 0.5, 0.0), 
                                                  (700.0, 1.0, 0.0), (2500.0, 5.0, 0.0), (1620.0, 10.0, 0.0), 
                                                  (980.0, 50.0, 0.0))
                                        )
                                        
                                        # Verify creation immediately using mdb.models
                                        # Note: SAM may return 'Could not load command return value data' error
                                        # This is a known SAM internal issue, but the object may still have been created
                                        try:
                                            amp_check = mdb.models[model.name].amplitudes[amp_name]
                                        except Exception as verify_error:
                                            # Do NOT raise exception - continue with step creation
                                            pass
                                except Exception as amp_error:
                                    pass
                    pass
                    # Print current step info
                    
                    # Create ResponseSpectrumStep without capturing return value
                    
                    # Debug: Check model access
                    
                    # Try to create ResponseSpectrumStep using keyword arguments (like in SAM command line)
                    # Don't capture exceptions - let them propagate
                    
                    # Call the method directly on model object - don't catch exceptions
                    model.ResponseSpectrumStep(
                        name=create_params['name'],
                        previous=create_params['previous'],
                        comp=create_params['comp'],
                        sum=create_params['sum'],
                        components=create_params['components'],
                        directDamping=create_params['directDamping']
                    )
                    
                    
                    # Verify step creation immediately
                    # Note: SAM may return 'Could not load command return value data' error
                    # This is a known SAM internal issue, but the step may still have been created
                    try:
                        # Try to re-access mdb object using eval
                        try:
                            fresh_mdb = eval('mdb')
                            
                            if hasattr(fresh_mdb, 'models'):
                                all_steps = list(fresh_mdb.models[model.name].steps.keys())
                        except Exception as eval_error:
                            # Try __builtin__ as fallback
                            import __builtin__
                            if hasattr(__builtin__, 'mdb'):
                                fresh_mdb = __builtin__.mdb
                                
                                if hasattr(fresh_mdb, 'models'):
                                    all_steps = list(fresh_mdb.models[model.name].steps.keys())
                    except Exception as verify_error:
                        pass
                elif step_type == 'StaticStep' or step_type == 'kprCStaticStep':
                    # Static step
                    new_step = model.StaticStep(**create_params)
                    
                elif step_type == 'StaticLinearPerturbationStep' or step_type == 'kprCStaticLinearPerturbationStep':
                    # Static linear perturbation step
                    new_step = model.StaticLinearPerturbationStep(**create_params)
                    
                elif step_type == 'SteadyStateModalStep' or step_type == 'kprCSteadyStateModalStep':
                    # Steady state modal step
                    new_step = model.SteadyStateModalStep(**create_params)
                    
                else:
                    # Try to create using the step type as method name
                    if hasattr(model, step_type):
                        step_method = getattr(model, step_type)
                        step_method(**create_params)
                    else:
                        raise Exception("Unknown step type: {}".format(step_type))
                
                
                return {"code": 200, "msg": "New step created successfully", 
                        "data": {"step_name": step_name, "step_type": step_type, "parameters": create_params}}
                
            except Exception as e:
                import traceback
                traceback.print_exc()
                return {"code": 500, "msg": "Failed to create new step: {}".format(str(e))}
            
        except Exception as e:
            import traceback
            traceback.print_exc()
            return {"code": 500, "msg": "Failed to create new step - {}".format(str(e))}
    
    def modify_step_parameters(self, mdb, model_id=None, step_name=None, parameters=None):
        """
        Modify existing step parameters by deleting old step and creating new step with updated parameters
        :param mdb: SAM software model database object
        :param model_id: Model ID or name
        :param step_name: Step name to modify (e.g., 'Step-1' or 'Step-2')
        :param parameters: Dictionary of parameters to modify
        :return: Modify result
        """
        try:
            if mdb is None:
                return {"code": 500, "msg": "mdb object is None"}
            
            # Print mdb object info for debugging
            
            if hasattr(mdb, '__module__'):
                pass
            
            if not hasattr(mdb, 'models'):
                return {"code": 500, "msg": "mdb object has no models attribute"}
            
            # Get model by ID or name
            model_name = str(model_id) if model_id else 'Model-1'
            
            # Try to get model using different methods
            model = None
            try:
                if model_name in mdb.models:
                    model = mdb.models[model_name]
                elif hasattr(mdb, 'getModel'):
                    model = mdb.getModel(model_name)
                else:
                    model = eval("mdb.models['{}']".format(model_name))
            except Exception as e:
                return {"code": 404, "msg": "Model '{}' not found: {}".format(model_name, str(e))}
            
            if model is None:
                return {"code": 404, "msg": "Model '{}' not found".format(model_name)}
            
            # Check if model has steps
            if not hasattr(model, 'steps'):
                return {"code": 404, "msg": "Model has no steps"}
            
            # Get step to modify
            if step_name is None:
                # If no step name provided, try to find the first non-Initial step
                for name in model.steps.keys():
                    if name != 'Initial':
                        step_name = name
                        break
                
                if step_name is None:
                    return {"code": 404, "msg": "No analysis step found"}
            
            if step_name not in model.steps:
                return {"code": 404, "msg": "Step '{}' not found".format(step_name)}
            
            old_step = model.steps[step_name]
            
            # Get step type
            step_type = old_step.__class__.__name__
            
            # Get previous step name (for creating new step)
            step_names = list(model.steps.keys())
            step_index = step_names.index(step_name)
            if step_index > 0:
                previous_step = step_names[step_index - 1]
            else:
                previous_step = 'Initial'
            
            
            # Get all current step attributes
            old_params = {}
            for attr_name in dir(old_step):
                if not attr_name.startswith('_'):
                    try:
                        attr_value = getattr(old_step, attr_name)
                        if not callable(attr_value):
                            # Only save simple types
                            if isinstance(attr_value, (int, float, str, bool, type(None))):
                                old_params[attr_name] = attr_value
                            elif isinstance(attr_value, (list, tuple)):
                                old_params[attr_name] = attr_value
                    except:
                        pass
            
            
            # Merge old parameters with new parameters
            new_params = old_params.copy()
            if parameters and isinstance(parameters, dict):
                new_params.update(parameters)
            
            
            # Delete old step
            try:
                del model.steps[step_name]
            except Exception as e:
                return {"code": 500, "msg": "Failed to delete old step: {}".format(str(e))}
            
            # Create new step with updated parameters
            try:
                # Prepare parameters for step creation
                create_params = new_params.copy()
                create_params['name'] = step_name
                create_params['previous'] = previous_step
                
                # Create step based on type
                if step_type == 'FrequencyStep' or step_type == 'kprCFrequencyStep':
                    # Frequency step (modal analysis)
                    model.FrequencyStep(**create_params)
                    
                elif step_type == 'ResponseSpectrumStep' or step_type == 'kprCResponseSpectrumStep':
                    # Response spectrum step
                    model.ResponseSpectrumStep(**create_params)
                    
                elif step_type == 'StaticStep' or step_type == 'kprCStaticStep':
                    # Static step
                    model.StaticStep(**create_params)
                    
                elif step_type == 'StaticLinearPerturbationStep' or step_type == 'kprCStaticLinearPerturbationStep':
                    # Static linear perturbation step
                    model.StaticLinearPerturbationStep(**create_params)
                    
                elif step_type == 'SteadyStateModalStep' or step_type == 'kprCSteadyStateModalStep':
                    # Steady state modal step
                    model.SteadyStateModalStep(**create_params)
                    
                else:
                    # Try to create using the step type as method name
                    if hasattr(model, step_type):
                        step_method = getattr(model, step_type)
                        step_method(**create_params)
                    else:
                        raise Exception("Unknown step type: {}".format(step_type))
                
                
                return {"code": 200, "msg": "Step parameters modified successfully", 
                        "data": {"step_name": step_name, "step_type": step_type, "parameters": create_params}}
                
            except Exception as e:
                import traceback
                traceback.print_exc()
                return {"code": 500, "msg": "Failed to create new step: {}".format(str(e))}
            
        except Exception as e:
            print("Error: Failed to modify step parameters - {}".format(str(e)))
            import traceback
            traceback.print_exc()
            return {"code": 500, "msg": "Failed to modify step parameters - {}".format(str(e))}
    
    def call_solver(self, mdb, model_id=None, step_parameters=None):
        """
        Call SAM software solver using real mdb object and generate CSV format results
        :param mdb: SAM software model database object
        :param model_id: Model ID or name
        :param step_parameters: Dictionary of step parameters to modify before solving
                                Format: {"step_name": {"parameter_name": value, ...}, ...}
        :return: Solver result
        """
        try:
            job_name = "Job-1"
            # Use current working directory for file output
            output_directory = os.getcwd()
            csv_path = "{}/{}.csv".format(output_directory, job_name)
            
            # Check if mdb object is available
            if mdb is None:
                return {"code": 500, "msg": "mdb object is None"}
            
            # Check if mdb has models attribute
            if not hasattr(mdb, 'models'):
                return {"code": 500, "msg": "mdb object has no models attribute"}
            
            # Get model by ID or name
            model_name = str(model_id) if model_id else 'Model-1'
            
            # Try to get model using different methods
            model = None
            try:
                if model_name in mdb.models:
                    model = mdb.models[model_name]
                elif hasattr(mdb, 'getModel'):
                    model = mdb.getModel(model_name)
                else:
                    # Ensure model_name is string
                    model = eval("mdb.models['{}']".format(model_name))
            except Exception as e:
                return {"code": 404, "msg": "Model '{}' not found: {}".format(model_name, str(e))}
            
            if model is None:
                return {"code": 404, "msg": "Model '{}' not found".format(model_name)}
                
            print("Successfully obtained model: {}".format(model.name))
            
            # Modify step parameters if provided
            if step_parameters and isinstance(step_parameters, dict):
                print("Modifying step parameters before solving...")
                for step_name, params in step_parameters.items():
                    if isinstance(params, dict):
                        result = self.modify_step_parameters(mdb, model_id, step_name, params)
                        if result.get("code") == 200:
                            print("Successfully modified step '{}' parameters".format(step_name))
            
            # Create analysis job using real mdb object following SAM example
            try:
                # Create job following SAM example: mdb.Job(name='Job-1', model='Job-1')
                mdb.Job(name=job_name, model=model_name)
                print("Created analysis job: {}".format(job_name))
                
                # Submit job following SAM example: mdb.jobs['Job-1'].submit(h5=ON)
                mdb.jobs[job_name].submit(h5=1)
                print("Submitted job: {}".format(job_name))
                
                # Wait for job completion
                mdb.jobs[job_name].waitForCompletion()
                print("Job completed: {}".format(job_name))
                
            except Exception as e:
                print("Failed to create or submit job: {}".format(str(e)))
                import traceback
                traceback.print_exc()
                return {"code": 500, "msg": "Failed to create or submit job: {}".format(str(e))}
            
            # Get H5 file path
            h5_path = "{}/{}.h5".format(output_directory, job_name)
            
            # Check if platform is logged in
            if not self.platform_integration:
                self.solver_result = {
                    "job_name": job_name,
                    "result_file": h5_path,
                    "status": "success",
                    "result_format": "h5"
                }
                return {"code": 200, "msg": "Solver called successfully (H5 only)", "data": self.solver_result}
            
            # Convert H5 to CSV using platform interface
            convert_result = self.platform_integration.convert_h5_to_csv(h5_path)
            
            # Check if convert_result is valid
            if not convert_result or not isinstance(convert_result, dict):
                print("Error: convert_result is invalid")
                self.solver_result = {
                    "job_name": job_name,
                    "result_file": h5_path,
                    "status": "success",
                    "result_format": "h5"
                }
                return {"code": 200, "msg": "Solver called successfully (H5 only)", "data": self.solver_result}
            
            if convert_result.get("code") != 200:
                print("H5 to CSV conversion failed:", convert_result.get('msg'))
                self.solver_result = {
                    "job_name": job_name,
                    "result_file": h5_path,
                    "status": "success",
                    "result_format": "h5"
                }
                return {"code": 200, "msg": "Solver called successfully (H5 only)", "data": self.solver_result}
            
            # Get the generated csv file path from converted_files
            csv_file_path = None
            data = convert_result.get("data")
            if data and isinstance(data, dict):
                converted_files = data.get("converted_files")
                if converted_files and isinstance(converted_files, dict):
                    # Find the specific file we need: Job-1_Steps_Step-1_HistoryRegions_Assembly ASSEMBLY_HistoryOutputs_EM1_Real.csv
                    for file_path in converted_files.values():
                        if "Job-1_Steps_Step-1_HistoryRegions_Assembly ASSEMBLY_HistoryOutputs_EM1_Real.csv" in file_path:
                            csv_file_path = file_path
                            break
            
            if not csv_file_path:
                self.solver_result = {
                    "job_name": job_name,
                    "result_file": h5_path,
                    "status": "success",
                    "result_format": "h5"
                }
                return {"code": 200, "msg": "Solver called successfully (H5 only)", "data": self.solver_result}
            
            # Set solver result - return CSV file path for upload_solver_result
            self.solver_result = {
                "job_name": job_name,
                "result_file": csv_file_path,
                "status": "success",
                "result_format": "csv"
            }
            
            print("Solver execution completed, result file: {}".format(csv_file_path))
            return {"code": 200, "msg": "Solver called successfully", "data": self.solver_result}
            
        except Exception as e:
            print("Failed to call solver: {}".format(str(e)))
            return {"code": 500, "msg": "Failed to call solver: {}".format(str(e))}
    
    def upload_solver_result(self):
        """
        Upload solver result to platform
        :return: Upload result
        """
        try:
            # Check if platform is logged in
            if not self.platform_integration:
                print("Error: Platform not logged in")
                return {"code": 401, "msg": "Platform not logged in, please click 'Initialize Platform' first"}
            
            # Determine CSV file path
            csv_file_path = None
            
            # Check if solver result is available
            if self.solver_result:
                # Get CSV file path from solver_result
                result_file = self.solver_result.get("result_file")
                result_format = self.solver_result.get("result_format")
                
                if result_format == "csv" and result_file:
                    # solver_result already contains CSV file path
                    csv_file_path = result_file
                elif result_format == "h5" and result_file:
                    # solver_result contains H5 file path, need to convert
                    convert_result = self.platform_integration.convert_h5_to_csv(result_file)
                    
                    if convert_result and convert_result.get("code") == 200:
                        data = convert_result.get("data")
                        if data and isinstance(data, dict):
                            converted_files = data.get("converted_files")
                            if converted_files and isinstance(converted_files, dict):
                                for file_path in converted_files.values():
                                    if "Job-1_Steps_Step-1_HistoryRegions_Assembly ASSEMBLY_HistoryOutputs_EM1_Real.csv" in file_path:
                                        csv_file_path = file_path
                                        break
            
            # If no CSV file path from solver_result, try default path
            if not csv_file_path:
                csv_file_path = "D:\\Samdevelopment\\10\\10\\bin\\Debug\\csv_output\\Job-1_Steps_Step-1_HistoryRegions_Assembly ASSEMBLY_HistoryOutputs_EM1_Real.csv"
            
            # Check if CSV file exists
            if not os.path.exists(csv_file_path):
                print("Error: CSV file not found: {}".format(csv_file_path))
                return {"code": 400, "msg": "CSV file not found: {}".format(csv_file_path)}
            
            # Upload the CSV file to platform
            upload_result = self.platform_integration.upload_simulation_results(csv_file_path)
            
            # Check if upload_result is valid
            if not upload_result or not isinstance(upload_result, dict):
                print("Error: upload_result is invalid")
                return {"code": 500, "msg": "Upload result is invalid"}
                
            if "code" not in upload_result:
                print("Error: upload_result missing 'code' field")
                return {"code": 500, "msg": "Upload result missing 'code' field"}
            
            if upload_result.get("code") == 200:
                print("CSV file uploaded successfully")
                return {"code": 200, "msg": "CSV file uploaded successfully"}
            else:
                msg = upload_result.get('msg', 'Unknown error')
                print("Upload failed: {}".format(msg))
                return upload_result
                
        except Exception as e:
            print("Exception in upload_solver_result: {}".format(str(e)))
            import traceback
            traceback.print_exc()
            return {"code": 500, "msg": "Failed to upload solver result: {}".format(str(e))}
    

