cmake_minimum_required(VERSION 3.16)
project(corescalar_quickstart LANGUAGES CXX)

set(CS_SDK_ROOT "${CMAKE_CURRENT_SOURCE_DIR}/../..")

add_executable(quickstart_cpp quickstart_cpp.cpp)
target_compile_features(quickstart_cpp PRIVATE cxx_std_17)
target_include_directories(quickstart_cpp PRIVATE "${CS_SDK_ROOT}/include")

if(WIN32)
    target_compile_definitions(quickstart_cpp PRIVATE CS_NAV_USE_DLL)
    target_link_libraries(quickstart_cpp PRIVATE "${CS_SDK_ROOT}/lib/win64/corescalar_nav.lib")
elseif(APPLE)
    target_link_libraries(quickstart_cpp PRIVATE "${CS_SDK_ROOT}/lib/macos/libcorescalar_nav.dylib")
else()
    target_link_libraries(quickstart_cpp PRIVATE "${CS_SDK_ROOT}/lib/linux_x86_64/libcorescalar_nav.so")
    set_target_properties(quickstart_cpp PROPERTIES
        BUILD_RPATH "${CS_SDK_ROOT}/lib/linux_x86_64"
    )
endif()
