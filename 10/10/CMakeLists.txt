cmake_minimum_required(VERSION 3.30.1)

# disable in-source build
set(CMAKE_DISABLE_IN_SOURCE_BUILD ON)
set(CMAKE_WINDOWS_EXPORT_ALL_SYMBOLS ON)

project(Example)

get_filename_component(current_folder_absolute ${CMAKE_CURRENT_SOURCE_DIR} DIRECTORY)
get_filename_component(current_folder_absolute ${current_folder_absolute} DIRECTORY)
get_filename_component(current_folder_absolute ${current_folder_absolute} DIRECTORY)
get_filename_component(current_dir ${current_folder_absolute} DIRECTORY)

# set libs
set(LIBS_SAM_ROOT "D:/Program Files/SAM")
set(LIBS_SAMSDK_ROOT "D:/Samdevelopment/SAMSDK/SAMSDK")
set(LIBS_PYTHON_ROOT ${LIBS_SAM_ROOT}/Python27)
set(LIBS_QT5_ROOT ${LIBS_SAMSDK_ROOT}/ThridPartys/Qt-5.12.6-VC14-64)
set(LIBS_OCCT_ROOT ${LIBS_SAMSDK_ROOT}/ThridPartys/OCCT)
set(LIBS_TCMALLOC_ROOT ${LIBS_SAMSDK_ROOT}/ThridPartys/TCMalloc)
set(LIBS_LEVELDB_ROOT ${LIBS_SAMSDK_ROOT}/ThridPartys/libdb)
set(LIBS_HDF5_ROOT ${LIBS_SAMSDK_ROOT}/ThridPartys/HDF5-1.12)
set(LIBS_CM2MeshTool_Root ${LIBS_SAMSDK_ROOT}/ThridPartys/cm2)
set(LIBS_OC_ROOT ${LIBS_SAMSDK_ROOT}/ThridPartys/OrientCommon)
set(LIBS_QT_ROOT ${LIBS_SAMSDK_ROOT}/ThridPartys/Qtitan)


add_compile_definitions(NEW_GUI_FRAME)
add_compile_definitions(NEW_RENDER_FRAME)

set(CMAKE_PREFIX_PATH ${CMAKE_PREFIX_PATH} ${LIBS_QT5_ROOT}/lib/cmake/Qt5)
set(CMAKE_PREFIX_PATH ${CMAKE_PREFIX_PATH} ${LIBS_QT5_ROOT}/lib/cmake/Qt5Widgets)
set(CMAKE_PREFIX_PATH ${CMAKE_PREFIX_PATH} ${LIBS_QT5_ROOT}/lib/cmake/Qt5Core)
set(CMAKE_PREFIX_PATH ${CMAKE_PREFIX_PATH} ${LIBS_QT5_ROOT}/lib/cmake/Qt5Gui)

# check Qt library
find_package(Qt5Widgets REQUIRED) 
find_package(Qt5Core REQUIRED)
find_package(Qt5Gui REQUIRED)

# output paths
set(CMAKE_INSTALL_PREFIX ${CMAKE_CURRENT_SOURCE_DIR})
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_INSTALL_PREFIX}/bin)
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_INSTALL_PREFIX}/lib)
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_INSTALL_PREFIX}/lib)

add_subdirectory(src/CreatorToolset)

# 配置阶段执行：先清理pyc和__pycache__，再复制Python文件
message(STATUS "Cleaning up .pyc and __pycache__ before copying Python files during configuration...")
file(GLOB_RECURSE CREATORS_PYC_FILES
    ${CMAKE_CURRENT_SOURCE_DIR}/src/creators/*.pyc
    ${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/Debug/creators/*.pyc
)
foreach(pyc_file ${CREATORS_PYC_FILES})
    file(REMOVE ${pyc_file})
endforeach()
# 删除__pycache__目录
file(GLOB_RECURSE CREATORS_PY_CACHE_DIRS
    ${CMAKE_CURRENT_SOURCE_DIR}/src/creators/__pycache__
    ${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/Debug/creators/__pycache__
)
foreach(pycache_dir ${CREATORS_PY_CACHE_DIRS})
    file(REMOVE_RECURSE ${pycache_dir})
endforeach()
message(STATUS "Copying Python files during configuration...")
file(COPY ${CMAKE_CURRENT_SOURCE_DIR}/src/creators
     DESTINATION ${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/Debug
     FILES_MATCHING PATTERN "*.py")

# 构建阶段执行：确保每次构建都清理并复制Python文件
add_custom_target(copy_python_files ALL
    COMMAND "${CMAKE_COMMAND}" -E rm -f "${CMAKE_CURRENT_SOURCE_DIR}/src/creators/*.pyc"
    COMMAND "${CMAKE_COMMAND}" -E rm -f "${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/Debug/creators/*.pyc"
    COMMAND "${CMAKE_COMMAND}" -E rm -rf "${CMAKE_CURRENT_SOURCE_DIR}/src/creators/__pycache__"
    COMMAND "${CMAKE_COMMAND}" -E rm -rf "${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/Debug/creators/__pycache__"
    COMMAND "${CMAKE_COMMAND}" -E copy_directory
    "${CMAKE_CURRENT_SOURCE_DIR}/src/creators"
    "${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/Debug/creators"
    COMMENT "Cleaning and copying Python creator files during build..."
    VERBATIM
)

# 确保在CreatorToolset构建完成后复制文件
add_dependencies(copy_python_files CreatorToolset)

