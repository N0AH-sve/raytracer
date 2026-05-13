add_executable(${NAME}
    ${CMAKE_CURRENT_SOURCE_DIR}/main.cpp
    ${COMMON_SOURCES}
)

target_link_libraries(${NAME} PRIVATE
    dl
    config++
    ${SFML_LIBRARIES}
)

target_include_directories(${NAME} PRIVATE
    ${CMAKE_SOURCE_DIR}/src
)

add_custom_command(
    TARGET ${NAME}
    POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy $<TARGET_FILE:${NAME}>
            ${CMAKE_SOURCE_DIR}/${NAME}
    COMMENT "Copying ${NAME} binary to root repository..."
)
