add_executable(${TEST_APP_TARGET_NAME})

target_sources(${TEST_APP_TARGET_NAME}
    PRIVATE
        main.cpp
)

find_package(Threads REQUIRED)
target_link_libraries(${TEST_APP_TARGET_NAME}
    PRIVATE
        ${LIB_TARGET_NAME}
        Threads::Threads
)

target_compile_options(${TEST_APP_TARGET_NAME}
    PRIVATE
        -Wall
        -Wextra
)
