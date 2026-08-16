set(LIB_TEST_TARGET_NAME "${LIB_TARGET_NAME}-testing")

add_executable(${LIB_TEST_TARGET_NAME})

target_sources(${LIB_TEST_TARGET_NAME}
    PRIVATE
        TestFramework.hpp
        TestHelpers.hpp

    PRIVATE
        main.cpp
        TestHelpers.cpp
        FormatterTests.cpp
        UdpSocketTests.cpp
        FileSinkTests.cpp
        SocketSinkTests.cpp
        SingleSinkLoggerTests.cpp
        MultiSinkLoggerTests.cpp
)

target_link_libraries(${LIB_TEST_TARGET_NAME}
    PRIVATE
        ${LIB_TARGET_NAME}
)

target_include_directories(${LIB_TEST_TARGET_NAME}
    PRIVATE
        .
)

target_compile_options(${LIB_TEST_TARGET_NAME}
    PRIVATE
        -Wall
        -Wextra
)

add_test(
    NAME ${LIB_TEST_TARGET_NAME}
    COMMAND ${LIB_TEST_TARGET_NAME}
)
