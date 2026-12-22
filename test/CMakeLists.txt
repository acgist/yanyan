project(yanyan-test VERSION 1.0.0)

list(APPEND YANYAN_TEST_INCS "${CMAKE_CURRENT_SOURCE_DIR}/inc")
list(APPEND YANYAN_TEST_LIBS yanyan-net)

set(
    YANYAN_TEST_SRCS
    src/tcp_client.cpp
    src/tcp_server.cpp
    src/udp_client.cpp
    src/udp_server.cpp
)

message(STATUS "YANYAN_TEST_INCS: ${YANYAN_TEST_INCS}")
message(STATUS "YANYAN_TEST_LIBS: ${YANYAN_TEST_LIBS}")

add_library(${PROJECT_NAME} STATIC ${YANYAN_TEST_SRCS})
target_link_libraries(${PROJECT_NAME} PRIVATE ${YANYAN_TEST_LIBS})
target_include_directories(${PROJECT_NAME} PRIVATE ${YANYAN_TEST_INCS})
set_target_properties(${PROJECT_NAME} PROPERTIES FOLDER "test")

if(CMAKE_HOST_UNIX)
    target_compile_options(${PROJECT_NAME} PRIVATE -Wall -Wextra)
elseif(CMAKE_HOST_WIN32)
    target_compile_options(${PROJECT_NAME} PRIVATE $<$<COMPILE_LANGUAGE:CXX>:/W2>)
else()
    # -
endif()

set(
    YANYAN_TEST_LIST
    test_tcp
    test_udp
)

foreach(TEST_NAME IN LISTS YANYAN_TEST_LIST)
    add_executable(${TEST_NAME} ${TEST_NAME}.cpp res/win.rc)
    target_link_libraries(${TEST_NAME} PRIVATE ${YANYAN_TEST_LIBS})
    target_include_directories(${TEST_NAME} PRIVATE ${YANYAN_TEST_INCS})
    set_target_properties(${TEST_NAME} PROPERTIES FOLDER "test")
    if(CMAKE_HOST_UNIX)
        target_compile_options(${TEST_NAME} PRIVATE -Wall -Wextra)
    elseif(CMAKE_HOST_WIN32)
        target_compile_options(${TEST_NAME} PRIVATE $<$<COMPILE_LANGUAGE:CXX>:/W2>)
    else()
        # -
    endif()
    add_test(NAME ${TEST_NAME} COMMAND ${TEST_NAME} WORKING_DIRECTORY "$<TARGET_FILE_DIR:${TEST_NAME}>")
endforeach()
