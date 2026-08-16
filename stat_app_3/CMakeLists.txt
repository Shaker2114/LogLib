# Stat-App, которая принимает messages
add_executable(${STAT_APP_TARGET_NAME})

target_sources(${STAT_APP_TARGET_NAME}
    PRIVATE
        main.cpp
)

target_compile_features(${STAT_APP_TARGET_NAME}
    PRIVATE
        cxx_std_17
)

target_compile_options(${STAT_APP_TARGET_NAME}
    PRIVATE
        -Wall
        -Wextra
)

# UdpSender, который отправляет messages
add_executable(${STAT_APP_TARGET_NAME}-sender)

target_sources(${STAT_APP_TARGET_NAME}-sender
    PRIVATE
        Sender.cpp
)

target_link_libraries(${STAT_APP_TARGET_NAME}-sender
    PRIVATE
        ${LIB_TARGET_NAME}
)

target_compile_options(${STAT_APP_TARGET_NAME}-sender
    PRIVATE
        -Wall
        -Wextra
)
