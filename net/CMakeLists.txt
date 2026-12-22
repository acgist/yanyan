project(yanyan-net VERSION 1.0.0)

list(APPEND YANYAN_NET_INCS "${CMAKE_CURRENT_SOURCE_DIR}/inc")

set(
    YANYAN_NET_SRCS
    src/log.cpp
    src/thread.cpp
    src/net/transport.cpp
)

message(STATUS "YANYAN_NET_INCS: ${YANYAN_NET_INCS}")
message(STATUS "YANYAN_NET_LIBS: ${YANYAN_NET_LIBS}")

add_library(${PROJECT_NAME} STATIC ${YANYAN_NET_SRCS})
target_link_libraries(${PROJECT_NAME} PUBLIC ${YANYAN_NET_LIBS})
target_include_directories(${PROJECT_NAME} PUBLIC ${YANYAN_NET_INCS})

if(CMAKE_HOST_UNIX)
    target_compile_options(${PROJECT_NAME} PUBLIC -Wall -Wextra)
elseif(CMAKE_HOST_WIN32)
    target_compile_options(${PROJECT_NAME} PUBLIC $<$<COMPILE_LANGUAGE:CXX>:/W2>)
else()
    # -
endif()
