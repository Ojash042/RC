cmake_minimum_required(VERSION 3.31.6)
project(
    RC5
    VERSION 0.1
    LANGUAGES C)

set(C_STANDARD 23)
set(C_STANDARD_REQUIRED ON)

set(INCLUDE_DIR ${CMAKE_SOURCE_DIR}/include)
include_directories(${INCLUDE_DIR})

set(LIBRARY_DIR ${INCLUDE_DIR}/dotenv)
set(LIBRARY_NAME dotenv)

set(ENV_FILE "${CMAKE_SOURCE_DIR}/.env")
set(BUILD_DIR "${CMAKE_CURRENT_BINARY_DIR}/.env")

add_executable(RC5 main.c misc.h rc.h log.h)
add_custom_command(
    TARGET RC5 
    PRE_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy "${ENV_FILE}" "${BUILD_DIR}"
    COMMENT "Copying .env file to build directory"
)



find_library(RC5_SHARED_LIB ${LIBRARY_NAME} PATHS ${LIBRARY_DIR})

if(RC5_SHARED_LIB)
    target_link_libraries(RC5 ${RC5_SHARED_LIB} m)
else()
    message(STATUS "Cannot find Library: ${LIBRARY_NAME}")
endif()