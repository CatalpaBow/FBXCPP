# --- 1. FBX SDK (Imported Target) ---
set(FBX_SDK_PATH "$ENV{FBXSDK_ROOT}")

add_library(fbx_sdk_lib STATIC IMPORTED GLOBAL)
set_target_properties(fbx_sdk_lib PROPERTIES
    IMPORTED_LOCATION_DEBUG             "${FBX_SDK_PATH}/lib/x64/debug/libfbxsdk-md.lib"
    IMPORTED_LOCATION_RELEASE           "${FBX_SDK_PATH}/lib/x64/release/libfbxsdk-md.lib"
    IMPORTED_LOCATION_RELWITHDEBINFO    "${FBX_SDK_PATH}/lib/x64/release/libfbxsdk-md.lib"
    IMPORTED_LOCATION_MINSIZEREL        "${FBX_SDK_PATH}/lib/x64/release/libfbxsdk-md.lib"
    INTERFACE_INCLUDE_DIRECTORIES       "${FBX_SDK_PATH}/include"
)
target_link_libraries(fbx_sdk_lib INTERFACE 
    $<$<CONFIG:Debug>:${FBX_SDK_PATH}/lib/x64/debug/zlib-md.lib>
    $<$<CONFIG:Debug>:${FBX_SDK_PATH}/lib/x64/debug/libxml2-md.lib>
    $<$<CONFIG:Release>:${FBX_SDK_PATH}/lib/x64/release/zlib-md.lib>
    $<$<CONFIG:Release>:${FBX_SDK_PATH}/lib/x64/release/libxml2-md.lib>
)

# --- 2. fbx library ---
add_library(fbx STATIC 
    src/fbx.cpp
    include/fbx.h
)
target_include_directories(fbx PUBLIC 
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    $<INSTALL_INTERFACE:include>
)
target_link_libraries(fbx PRIVATE fbx_sdk_lib)

# --- 3. Python module (pybind11) ---
set(PYBIND11_FINDPYTHON ON) 
find_package(pybind11 CONFIG REQUIRED)

pybind11_add_module(${PROJECT_NAME} src/${PROJECT_NAME}.cpp)
target_link_libraries(${PROJECT_NAME} PRIVATE fbx)

# --- 4. Install ---
install(TARGETS ${PROJECT_NAME} DESTINATION .)
install(FILES src/fbxcpp.pyi DESTINATION .)
