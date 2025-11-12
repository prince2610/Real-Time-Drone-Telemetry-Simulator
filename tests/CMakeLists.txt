enable_testing()

add_executable(sim_tests
    test_simulation.cpp
    ../src/Strategies.cpp
    ../src/Logger.cpp
)

target_include_directories(sim_tests PRIVATE ../src)
target_link_libraries(sim_tests Qt6::Core Qt6::Test)

add_test(NAME sim_tests COMMAND sim_tests)
set_target_properties(sim_tests PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/tests"
)
