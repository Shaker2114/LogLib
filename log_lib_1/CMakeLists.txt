set(src_dir "${CMAKE_CURRENT_SOURCE_DIR}/src")
set(headers_dir "${CMAKE_CURRENT_SOURCE_DIR}/include")

set(LOG_LIB_HEADERS
    ${headers_dir}/BaseSink.hpp
    ${headers_dir}/FileSink.hpp
    ${headers_dir}/SocketSink.hpp
    ${headers_dir}/Logger.hpp
)

set(LOG_LIB_SOURCES
    ${src_dir}/Logger.cpp
)

add_library(${LIB_TARGET_NAME})  # Depend on BUILD_SHARED_LIBS

target_sources(${LIB_TARGET_NAME}
    PRIVATE
        ${LOG_LIB_SOURCES}

    PUBLIC
        ${LOG_LIB_HEADERS}
)

target_include_directories(${LIB_TARGET_NAME}
    PUBLIC
        ${headers_dir}
)

target_compile_features(${LIB_TARGET_NAME} PUBLIC cxx_std_17)
target_compile_options(${LIB_TARGET_NAME}  PRIVATE -Wall -Wextra)

if(LOG_LIB_BUILD_TESTING)
    enable_testing()
    add_subdirectory(test)
endif()
