set(LOG_LIB_HEADERS
    include/Logger/BaseLogger.hpp
    include/Logger/Details.hpp
    include/Logger/MultiSinkLogger.hpp
    include/Logger/NonCopyable.hpp
    include/Logger/SingleSinkLogger.hpp

    include/Sink/BaseSink.hpp
    include/Sink/FileSink.hpp
    include/Sink/LogFormatter.hpp
    include/Sink/SocketSink.hpp

    include/Socket/UdpSocket.hpp
)

set(LOG_LIB_SOURCES
    src/Logger/MultiSinkLogger.cpp
    src/Logger/SingleSinkLogger.cpp

    src/Sink/FileSink.cpp
    src/Sink/LogFormatter.cpp
    src/Sink/SocketSink.cpp

    src/Socket/UdpSocket.cpp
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
        include/Logger
        include/Sink
        include/Socket
)

target_compile_features(${LIB_TARGET_NAME}
    PUBLIC
        cxx_std_17
)
target_compile_options(${LIB_TARGET_NAME}
    PRIVATE
        -Wall
        -Wextra
)

if(LOG_LIB_BUILD_TESTING)
    add_subdirectory(test)
endif()
