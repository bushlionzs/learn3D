cmake_minimum_required (VERSION 2.8)

project(SDFGI)


if (WIN32)
add_definitions(-DNOMINMAX)
add_definitions(-DNOMINMAX)
add_definitions(-D_CRT_SECURE_NO_WARNINGS)
add_definitions(-D__WINDOWS__)
add_definitions(-DCEGUI_STATIC)
add_definitions(-DTYPED_METHOD_BIND)
endif()

add_compile_options(/utf-8)
add_compile_options(/bigobj)


if(MSVC)
    # MSVC: 禁用 C4996 警告（过时函数警告）
    add_compile_options(/wd4828)
    add_compile_options(/wd4005)
	add_compile_options(/wd4819)
endif()

macro(add_subdir)
    set(SUBDIR_SRC_LIST)
    foreach(DIR ${ARGV})
        #list(APPEND SDFGI_INC ${CMAKE_CURRENT_SOURCE_DIR}/${DIR})

        list(APPEND SDFGI_INC_SUBDIR ${DIR})

        file(GLOB SRC_FILES 
            ${CMAKE_CURRENT_SOURCE_DIR}/${DIR}/*.cpp 
            ${CMAKE_CURRENT_SOURCE_DIR}/${DIR}/*.c 
            ${CMAKE_CURRENT_SOURCE_DIR}/${DIR}/*.cc
            ${CMAKE_CURRENT_SOURCE_DIR}/${DIR}/*.h
            ${CMAKE_CURRENT_SOURCE_DIR}/${DIR}/*.hpp
        )
   
        list(APPEND SUBDIR_SRC_LIST ${SRC_FILES})
    endforeach()

    source_group(${ARGV0} FILES ${SUBDIR_SRC_LIST})

    list(APPEND SDFGI_SRC_LIST ${SUBDIR_SRC_LIST})

    unset(SUBDIR_SRC_LIST)
    unset(SRC_FILES)
endmacro()


add_subdir(.)
add_subdir(../common)
add_subdir(./godot)
add_subdir(./godot/core)
add_subdir(./godot/thirdparty/misc)
add_subdir(./godot/thirdparty/mbedtls/library)
add_subdir(./godot/thirdparty/minizip)
add_subdir(./godot/thirdparty/zstd/common)
add_subdir(./godot/thirdparty/zstd/compress)
add_subdir(./godot/thirdparty/zstd/decompress)
add_subdir(./godot/thirdparty/clipper2/src)
add_subdir(./godot/thirdparty/spirv-cross)
add_subdir(./godot/thirdparty/spirv-reflect)
add_subdir(./godot/core/config)
add_subdir(./godot/core/crypto)
add_subdir(./godot/core/debugger)
add_subdir(./godot/core/error)
add_subdir(./godot/core/extension)
add_subdir(./godot/core/input)
add_subdir(./godot/core/io)
add_subdir(./godot/core/math)
add_subdir(./godot/core/object)
add_subdir(./godot/core/os)
add_subdir(./godot/core/string)
add_subdir(./godot/core/templates)
add_subdir(./godot/core/variant)






add_executable(${PROJECT_NAME} ${SDFGI_SRC_LIST})

SET(CMAKE_RUNTIME_OUTPUT_DIRECTORY_DEBUG  ${ROOT_INC}/bin)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY_RELEASE ${ROOT_INC}/bin)
SET(EXECUTABLE_OUTPUT_PATH ${CMAKE_RUNTIME_OUTPUT_DIRECTORY_DEBUG})
set_target_properties(${PROJECT_NAME} PROPERTIES VS_DEBUGGER_WORKING_DIRECTORY ${ROOT_INC}/bin)
target_include_directories(${PROJECT_NAME}
    PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
	${CMAKE_CURRENT_SOURCE_DIR}/../common
	${CMAKE_CURRENT_SOURCE_DIR}/godot
	${CMAKE_CURRENT_SOURCE_DIR}/godot/thirdparty/zstd
	${CMAKE_CURRENT_SOURCE_DIR}/godot/thirdparty/clipper2/include
	${CMAKE_CURRENT_SOURCE_DIR}/godot/thirdparty/mbedtls/include
    ${MINIOGRE_INC}
    ${ROOT_INC}/3rd/OIS/include
    ${ROOT_INC}/3rdSource/utils/include
)

target_link_directories(${PROJECT_NAME}  PRIVATE ${ROOT_INC}/3rd/lib)

target_link_libraries(${PROJECT_NAME}
GameUtil
miniOgre 
CEGUI 
imgui
expat  
stormlib 
OIS 
freetype 
dy_network 
tinyxmld
pcre
dxgi
dxguid
d3d12
d3d11
D3DCompiler
Shlwapi
winmm
dbghelp
Crypt32
Bcrypt
)
