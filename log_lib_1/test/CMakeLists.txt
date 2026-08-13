set(LIB_TEST_TARGET_NAME "${LIB_TARGET_NAME}-testing")

# TODO: переделать file(GLOB_RECURSE)
set(test_src_dir "${CMAKE_CURRENT_SOURCE_DIR}")
file(GLOB_RECURSE test_src_list
    "${test_src_dir}/*.cpp"
    "${test_src_dir}/*.cc"
)

add_executable(${LIB_TEST_TARGET_NAME})

target_sources(${LIB_TEST_TARGET_NAME}
    PRIVATE
        ${test_src_list}
)

target_link_libraries(${LIB_TEST_TARGET_NAME}
    PRIVATE
        ${LIB_TARGET_NAME}
)

# TODO: add_custom_command(POST_BUILD) - запуск бинарника тестов сразу же после сборки.
